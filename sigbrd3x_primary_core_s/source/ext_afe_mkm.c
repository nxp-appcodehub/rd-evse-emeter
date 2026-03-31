/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "fsl_lpspi.h"
#include "fsl_lpspi_edma.h"
#include "fsl_edma.h"
#include "fsl_gpio.h"
#include "fsl_inputmux.h"
#include <stdbool.h>
#include "swisr.h"
#include "fsl_crc.h"
#include "ext_afe_mkm.h"
#include "metrology_app.h"
#include "math.h"
#include "app.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#ifdef DUMP_AFE_SAMPES_CH_ID
uint32_t dump_afe_ui_buff[2][95];
int dump_afe_ui_buff_index = 0;
int dump_afe_ui_buff_count = 0;
#endif

enum _afe_params_t
{
	AFE_U1_INDEX,	/*!< Raw U1 voltage sample index */
	AFE_U2_INDEX,	/*!< Raw U2 voltage sample index */
	AFE_U3_INDEX,	/*!< Raw U3 voltage sample index */
	AFE_I1_INDEX,	/*!< Raw I1 voltage sample index */
	AFE_I2_INDEX,	/*!< Raw I2 voltage sample index */
	AFE_I3_INDEX,	/*!< Raw I3 voltage sample index */
	AFE_PARAMETER_COUNT
};

enum _spi_dma_states_t
{
	kSPI_Idle = 0x0, /*!< SPI is idle state */
	kSPI_Busy        /*!< SPI is busy transferring data. */
};

/*! @brief CRC type of transpose of read write data */
typedef enum _crc_transpose_type
{
	kCrcTransposeNone         = 0U, /*! No transpose  */
	kCrcTransposeBits         = 1U, /*! Tranpose bits in bytes  */
	kCrcTransposeBitsAndBytes = 2U, /*! Transpose bytes and bits in bytes */
	kCrcTransposeBytes        = 3U, /*! Transpose bytes */
} afe_crc_transpose_type_t;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void AFE_SPIRxDMACallback(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds);
static void AFE_MasterInit(void);
static void AFE_MasterDMASetup(void);
static void AFE_MasterStartDMATransfer(void);
static void AFE_InitCrc16CcittFalse(CRC_Type *base, uint32_t seed);
static uint32_t AFE_GetCRC(uint8_t *data, uint8_t datasize, uint16_t *checksum16);
static void AFE_DeInterleaveDMABuffer(void);
static void AFE_SPIDMAInit(void);
static void CRC_ModuleInit();
static void AFE_DMA_Callback_trigger(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds);

/*******************************************************************************
 * Variables
 ******************************************************************************/

uint32_t spiTxData[32] = {0};
volatile bool isTransferCompleted = false;
AT_NONCACHEABLE_SECTION_ALIGN_INIT(uint16_t masterRxData[BUFFER_SIZE],32) = {0};
AT_NONCACHEABLE_SECTION_ALIGN_INIT(uint16_t masterTxData[BUFFER_SIZE],32) = {0};
AT_NONCACHEABLE_SECTION_INIT(lpspi_master_edma_handle_t g_m_edma_handle) = {0};

edma_handle_t lpspiEdmaMasterRxRegToRxDataHandle;
edma_handle_t lpspiEdmaMasterTxDataToTxRegHandle;
edma_handle_t drdy_dma_tx_trigger_handle;

edma_config_t userConfig = {0};
edma_transfer_config_t transferConfig_Tx;
edma_transfer_config_t transferConfig_Rx;
edma_transfer_config_t transferConfig_Trig_Tx;

uint16_t masterRxCommand[2] = {0};
uint16_t masterRxCRC[2] = {0};

uint32_t CRC_err_count = 0;
bool CRC_init_done = false;

int callback_count_trigger = 0 ;
bool g_Transfer_Done = false ;
uint32_t trigg_data = DMA_CH_CSR_ERQ(1);
int data_ready_count = 0 ;
uint32_t buf_samples = AFE_INP_SAMPLES;
int32_t AFE_data[AFE_PARAMETER_COUNT] = {};
uint16_t crc_val_calculated;
uint32_t crc_val_received;
/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief This function is a callback for DMA-Rx channel. It will call the AFE_DeInterleaveDMABuffer()
 *
 */
static void AFE_SPIRxDMACallback(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{
	if(transferDone)
	{
		isTransferCompleted = true;

		/* AFE_DeInterleaveDMABuffer here */

		/* 24 bytes = 12 packets of 2 bytes = 16 bit Higher Nibble then Lower nibble */
		/* store samples*/
		AFE_data[AFE_U1_INDEX] = (masterRxData[2]<<16)|(masterRxData[3]); /* U1 */
		AFE_data[AFE_U2_INDEX] = (masterRxData[4]<<16)|(masterRxData[5]); /* U2 */
		AFE_data[AFE_U3_INDEX] = (masterRxData[6]<<16)|(masterRxData[7]); /* U3 */
		AFE_data[AFE_I1_INDEX] = (masterRxData[8]<<16)|(masterRxData[9]); /* I1 */
		AFE_data[AFE_I2_INDEX] = (masterRxData[10]<<16)|(masterRxData[11]); /* I2 */
		AFE_data[AFE_I3_INDEX] = (masterRxData[12]<<16)|(masterRxData[13]); /* I3 */

		AFE_GetCRC((uint8_t *)AFE_data, sizeof(AFE_data), &crc_val_calculated);
		crc_val_received = masterRxData[14]<<16 | masterRxData[15];

		if(crc_val_calculated != crc_val_received)
		{
			CRC_err_count++;

			/* In case of CRC error in a packet, clear the buffer to drop the particular cycle */
			Metering_SampleReset();
		}
		else
		{
#ifdef DUMP_AFE_SAMPES_CH_ID
			dump_afe_ui_buff[dump_afe_ui_buff_index][dump_afe_ui_buff_count++] = AFE_data[DUMP_AFE_SAMPES_CH_ID];

			if(dump_afe_ui_buff_count == AFE_INP_SAMPLES)
			{
				dump_afe_ui_buff_count = 0;
				dump_afe_ui_buff_index ^= 1;
			}
#endif
			AFE_data[AFE_U1_INDEX] -= 0x8000; /* U1 */
			AFE_data[AFE_U2_INDEX] -= 0x8000; /* U2 */
			AFE_data[AFE_U3_INDEX] -= 0x8000; /* U3 */

			uint32_t current_sample = Metering_SampleAdd(AFE_data[AFE_U1_INDEX], AFE_data[AFE_U2_INDEX], AFE_data[AFE_U3_INDEX],
					AFE_data[AFE_I1_INDEX], AFE_data[AFE_I2_INDEX], AFE_data[AFE_I3_INDEX]);

			if(current_sample == buf_samples)
			{
				Metering_SampleFinish();
				/* Invoke metering process */
				NVIC_CallIsr(SWISR_VECTOR_1);
				//buf_samples = (double)SAMPLE_RATE / (frequency/10.0));
				/* round off to nearest integer */
				buf_samples = (double)(SAMPLE_RATE / (frequency/10.0)) + 0.5;
			}
		}
	}
}

static void AFE_DMA_Callback_trigger(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{
	callback_count_trigger++;
}

/*!
 * @brief This function will set up SPI module.
 *
 */
static void AFE_SPIMasterInit(void)
{
	lpspi_master_config_t masterConfig;
	uint32_t srcClock_Hz;

	/*Master config*/
	LPSPI_MasterGetDefaultConfig(&masterConfig);
	masterConfig.bitsPerFrame = 16;
	masterConfig.baudRate = SPI_TRANSFER_BAUDRATE;
	masterConfig.whichPcs = AFE_LPSPI_MASTER_PCS_FOR_INIT;
	masterConfig.enableInputDelay = true;
	masterConfig.pcsToSckDelayInNanoSec        = 300; //1000000000000000000000U / (masterConfig.baudRate * 2U);
	masterConfig.lastSckToPcsDelayInNanoSec    = 300; //1000000000000000000000U / (masterConfig.baudRate * 2U);
	masterConfig.betweenTransferDelayInNanoSec = 600; //1000000000000000000000U / (masterConfig.baudRate * 2U);

	srcClock_Hz = AFE_LPSPI_MASTER_CLK_FREQ;
	LPSPI_MasterInit(AFE_LPSPI_MASTER_BASEADDR, &masterConfig, srcClock_Hz);
}
/*!
 * @brief This function will set up DMA module.
 *
 */
static void AFE_SPIMasterDMASetup(void)
{
	/* EDMA init*/
	EDMA_GetDefaultConfig(&userConfig);
#if defined(BOARD_GetEDMAConfig)
	BOARD_GetEDMAConfig(userConfig);
#endif
	EDMA_Init(AFE_LPSPI_MASTER_DMA_BASE, &userConfig);

	EDMA_ResetChannel(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_RX_CHANNEL);
	EDMA_ResetChannel(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_TX_CHANNEL);

	/*Set up lpspi master*/
	memset(&(lpspiEdmaMasterRxRegToRxDataHandle), 0, sizeof(lpspiEdmaMasterRxRegToRxDataHandle));
	memset(&(lpspiEdmaMasterTxDataToTxRegHandle), 0, sizeof(lpspiEdmaMasterTxDataToTxRegHandle));

	EDMA_CreateHandle(&(lpspiEdmaMasterRxRegToRxDataHandle), AFE_LPSPI_MASTER_DMA_BASE,
			AFE_LPSPI_MASTER_DMA_RX_CHANNEL);
	EDMA_CreateHandle(&(lpspiEdmaMasterTxDataToTxRegHandle), AFE_LPSPI_MASTER_DMA_BASE,
			AFE_LPSPI_MASTER_DMA_TX_CHANNEL);
#if defined(FSL_FEATURE_EDMA_HAS_CHANNEL_MUX) && FSL_FEATURE_EDMA_HAS_CHANNEL_MUX
	EDMA_SetChannelMux(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_TX_CHANNEL,
			AFE_LPSPI_TRANSMIT_EDMA_CHANNEL);
	EDMA_SetChannelMux(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_RX_CHANNEL,
			AFE_LPSPI_RECEIVE_EDMA_CHANNEL);
#endif

	for( int i = 0 ; i < BUFFER_SIZE ; i++ )
	{
		masterTxData[i] = i+1 ;
		masterRxData[i] = -1 ;
	}

	EDMA_SetCallback(&lpspiEdmaMasterRxRegToRxDataHandle, AFE_SPIRxDMACallback, NULL);
}

/*!
 * @brief This function will create DMA handles and set callback for DMA Rx.
 *
 */
static void AFE_SPIMasterStartDMATransfer(void)
{
	/*!
	 * brief Prepares the eDMA transfer structure.
	 *
	 * This function prepares the transfer configuration structure according to the user input.
	 *
	 * param config The user configuration structure of type edma_transfer_t.
	 * param srcAddr eDMA transfer source address.
	 * param srcWidth eDMA transfer source address width(bytes).
	 * param destAddr eDMA transfer destination address.
	 * param destWidth eDMA transfer destination address width(bytes).
	 * param bytesEachRequest eDMA transfer bytes per channel request.
	 * param transferBytes eDMA transfer bytes to be transferred.
	 * param type eDMA transfer type.
	 * note The data address and the data width must be consistent. For example, if the SRC
	 *       is 4 bytes, the source address must be 4 bytes aligned, or it results in
	 *       source address error (SAE).
	 */
	EDMA_PrepareTransfer(&transferConfig_Tx, masterTxData, sizeof(masterTxData[0]), (void *)&(AFE_LPSPI_MASTER_BASEADDR->TDR), 2,//sizeof(LPSPI_MASTER_BASEADDR->TDR),
			2,//sizeof(masterTxData[0])*TRANSFER_SIZE ,
			TRANSFER_SIZE , kEDMA_MemoryToPeripheral);

	EDMA_PrepareTransfer(&transferConfig_Rx, (void *)&(AFE_LPSPI_MASTER_BASEADDR->RDR), 2 , masterRxData, sizeof(masterRxData[0]),
			2,//sizeof(masterRxData[0])*TRANSFER_SIZE,
			TRANSFER_SIZE , kEDMA_PeripheralToMemory);

	transferConfig_Rx.dstAddrModulo = kEDMA_Modulo32bytes ;
	transferConfig_Tx.srcAddrModulo = kEDMA_Modulo32bytes ;

	EDMA_SubmitTransfer(&lpspiEdmaMasterTxDataToTxRegHandle, &transferConfig_Tx);
	EDMA_SubmitTransfer(&lpspiEdmaMasterRxRegToRxDataHandle, &transferConfig_Rx);

	EDMA_EnableChannelRequest(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_RX_CHANNEL);
	lpspiEdmaMasterRxRegToRxDataHandle.tcdBase->TCD_REGS.edma4_tcd.CSR &= ~(DMA_TCD_CSR_DREQ_MASK);

	LPSPI_EnableDMA(AFE_LPSPI_MASTER_BASEADDR, (uint32_t)kLPSPI_RxDmaEnable | (uint32_t)kLPSPI_TxDmaEnable);

	/* dma_drdy_spi_trigger_config */
	EDMA_ResetChannel(AFE_LPSPI_MASTER_DMA_BASE, DRDY_EDMA_TRIGGER_Tx_CHANNEL);

	/*Set up lpspi master*/
	memset(&(drdy_dma_tx_trigger_handle), 0, sizeof(drdy_dma_tx_trigger_handle));

	EDMA_CreateHandle(&(drdy_dma_tx_trigger_handle), AFE_LPSPI_MASTER_DMA_BASE,
			DRDY_EDMA_TRIGGER_Tx_CHANNEL);

#if defined(FSL_FEATURE_EDMA_HAS_CHANNEL_MUX) && FSL_FEATURE_EDMA_HAS_CHANNEL_MUX
	EDMA_SetChannelMux(AFE_LPSPI_MASTER_DMA_BASE, DRDY_EDMA_TRIGGER_Tx_CHANNEL,
			DRDY_MUX_EDMA_CHANNEL);
#endif

	EDMA_PrepareTransfer(&transferConfig_Trig_Tx, &trigg_data, sizeof(trigg_data),
			(void *)(&(EDMA_CHANNEL_BASE(AFE_LPSPI_MASTER_DMA_BASE, AFE_LPSPI_MASTER_DMA_TX_CHANNEL)->CH_CSR))
			,sizeof(uint32_t), sizeof(uint32_t),
			/* bytes total */			32 ,
			kEDMA_MemoryToPeripheral);

	transferConfig_Trig_Tx.dstAddrModulo = kEDMA_Modulo4bytes ;
	transferConfig_Trig_Tx.srcAddrModulo = kEDMA_Modulo4bytes ;
	EDMA_SetTransferConfig(AFE_LPSPI_MASTER_DMA_BASE, DRDY_EDMA_TRIGGER_Tx_CHANNEL, &transferConfig_Trig_Tx, NULL);

	//	  Enable Hardware Req ( hardware requests aka peripheral requests )
	EDMA_EnableChannelRequest(AFE_LPSPI_MASTER_DMA_BASE, DRDY_EDMA_TRIGGER_Tx_CHANNEL);

	EDMA_SetCallback(&drdy_dma_tx_trigger_handle, AFE_DMA_Callback_trigger , NULL);

	drdy_dma_tx_trigger_handle.tcdBase->TCD_REGS.edma4_tcd.CSR &= ~(DMA_TCD_CSR_DREQ_MASK) ;
}

/*!
 * @brief This function calculates CRC of data payload using MCU internal peripheral.
 *
 */
static uint32_t AFE_GetCRC(uint8_t *data, uint8_t datasize, uint16_t *checksum16)
{
	/* ***************
	 * CRC-16/CCITT-FALSE *
	 *************** */
	static const crc_config_t config = {
			0x1021U,          0xFFFFU,
			false,          false,
			false, kCrcBits16,
			kCrcFinalChecksum,
	};

	/* pre-compute value for CRC control registger based on user configuraton without WAS field */
	int crcControl = 0U | CRC_CTRL_TOT((config.reflectIn) ? kCrcTransposeBitsAndBytes : kCrcTransposeBytes)
							| CRC_CTRL_TOTR((config.reflectOut) ? kCrcTransposeBitsAndBytes : kCrcTransposeNone) |
							CRC_CTRL_FXOR(config.complementChecksum) | CRC_CTRL_TCRC(config.crcBits);
	/* make sure the control register is clear - WAS is deasserted, and protocol is set */
	CRC0->CTRL = crcControl;
	/* write polynomial register ( for CRC-16/CCITT_FALSE, polynomial = 0x1021 ) */
	CRC0->GPOLY = config.polynomial;
	/* write pre-computed control register value along with WAS to start checksum computation */
	CRC0->CTRL = crcControl | CRC_CTRL_WAS(true);
	/* write seed (initial checksum for CRC-16/CCITT_FALSE is 0xFFFF ) */
	CRC0->DATA = config.seed;
	/* deassert WAS by writing pre-computed CRC control register value */
	CRC0->CTRL = crcControl;

	CRC_WriteData(CRC0, data, datasize);

	*checksum16 = CRC_Get16bitResult(CRC0);
}


/*!
 * @brief This function will help to separate out the mixed samples to
 * individual channel specific buffers.
 *
 */
static void AFE_DeInterleaveDMABuffer(void)
{
	/* 24 bytes = 12 packets of 2 bytes = 16 bit Higher Nibble then Lower nibble */

	/* store samples*/

	AFE_data[AFE_U1_INDEX] = (masterRxData[2]<<16)|(masterRxData[3]); /* U1 */
	AFE_data[AFE_U2_INDEX] = (masterRxData[4]<<16)|(masterRxData[5]); /* U2 */
	AFE_data[AFE_U3_INDEX] = (masterRxData[6]<<16)|(masterRxData[7]); /* U3 */
	AFE_data[AFE_I1_INDEX] = (masterRxData[8]<<16)|(masterRxData[9]); /* I1 */
	AFE_data[AFE_I2_INDEX] = (masterRxData[10]<<16)|(masterRxData[11]); /* I2 */
	AFE_data[AFE_I3_INDEX] = (masterRxData[12]<<16)|(masterRxData[13]); /* I3 */

	AFE_GetCRC((uint8_t *)AFE_data, sizeof(AFE_data), &crc_val_calculated);
	crc_val_received = masterRxData[14]<<16 | masterRxData[15];

	if(crc_val_calculated != crc_val_received)
	{
		CRC_err_count++;

		/* In case of CRC error in a packet, clear the buffer to drop the particular cycle */
		Metering_SampleReset();
	}
	else
	{
		AFE_data[AFE_U1_INDEX] -= 0x8000; /* U1 */
		AFE_data[AFE_U2_INDEX] -= 0x8000; /* U2 */
		AFE_data[AFE_U3_INDEX] -= 0x8000; /* U3 */

		uint32_t current_sample = Metering_SampleAdd(AFE_data[AFE_U1_INDEX], AFE_data[AFE_U2_INDEX], AFE_data[AFE_U3_INDEX],
				AFE_data[AFE_I1_INDEX], AFE_data[AFE_I2_INDEX], AFE_data[AFE_I3_INDEX]);

#ifdef DUMP_AFE_SAMPES_CH_ID
		dump_afe_ui_buff[dump_afe_ui_buff_index][dump_afe_ui_buff_count++] = AFE_data[AFE_I1_INDEX];

		if(dump_afe_ui_buff_count == AFE_INP_SAMPLES)
		{
			dump_afe_ui_buff_count = 0;
			dump_afe_ui_buff_index ^= 1;
		}
#endif

		if(current_sample == 64U/*buf_samples*/)
		{
			Metering_SampleFinish();
			/* Invoke metering process */
			NVIC_CallIsr(SWISR_VECTOR_1);
			buf_samples = SAMPLE_RATE / (frequency/10);
		}
	}
}

/*!
 * @brief This function will initialize DMA and SPI peripherals.
 *
 */
static void AFE_SPIDMAInit()
{
	/* Initialize SPI master with configuration. */
	AFE_SPIMasterInit();
	/* Set up DMA for SPI master TX and RX channel. */
	AFE_SPIMasterDMASetup();

	AFE_SPIMasterStartDMATransfer();
}

/*!
 * @brief Init for CRC-16-CCITT.
 * @details Init CRC peripheral module for CRC-16/CCITT-FALSE protocol:
 *          width=16 poly=0x1021 init=0xffff refin=false refout=false xorout=0x0000 check=0x29b1
 *          http://reveng.sourceforge.net/crc-catalogue/
 * name="CRC-16/CCITT-FALSE"
 * Beware the CRC algo must match the AFE CRC algo and the flash algo
 */
static void CRC_ModuleInit()
{
    crc_config_t config;
    CRC_GetDefaultConfig(&config);
    CRC_Init(CRC0, &config);
}

/*!
 * @brief Initialize SPI and DMA channels for external AFE interface.
 *
 * This function can be used to initialize the SPI master and DMA channels
 * to drive and get data from external AFE SPI slave.
 */
void AFE_Init()
{
	/* enable_clkout */
	SYSCON->PLL1CLK0DIV = SYSCON_PLL1CLK0DIV_HALT(0) | SYSCON_PLL1CLK0DIV_DIV(0);
	SYSCON->CLKOUTSEL = SYSCON_CLKOUTSEL_SEL(5);

	/*!< Set up clock selectors  */
	CLOCK_AttachClk(kPLL1_CLK0_to_CLKOUT);
	CLOCK_SetClkDiv(kCLOCK_DivClkOut, 1U);

	/* setup the crc module used by External AFE and Flash Saftey check */
	CRC_ModuleInit();

	AFE_SPIDMAInit();

	/* Set AFE_SPI_DATA_READY GPIO pin for DMA request signal */
	GPIO_SetPinInterruptConfig(AFE_SPI_DATA_READY_GPIO, AFE_SPI_DATA_READY_PIN, kGPIO_DMARisingEdge);

	while (!isTransferCompleted)
	{
	}
}

/*!
 * @brief Initialize SPI and DMA channels for external AFE interface.
 *
 * This function can be used to initialize the SPI master and DMA channels
 * to drive and get data from external AFE SPI slave.
 */
void AFE_DeInit(void)
{
	LPSPI_Deinit(AFE_LPSPI_MASTER_BASEADDR);
}



