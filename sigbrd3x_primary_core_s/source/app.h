/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _APP_H_
#define _APP_H_

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Multicore Defines */
#define REMOTE_EPT_ADDR               (30U)
#define LOCAL_EPT_ADDR                (40U)
#define SH_MEM_TOTAL_SIZE (0x1800U)


/*${macro:start}*/
#define RPMSG_LITE_LINK_ID (RL_PLATFORM_MCXNX4X_M33_M33_LINK_ID)

extern unsigned int __base_FLASH_NS;
extern unsigned int __base_BOOT_SECONDARY_CODE;

#define NON_SECURE_START ((unsigned int)&__base_FLASH_NS & 0xEFFFFFFF)

/* Address of RAM, where the image for core1 should be copied */
#define CORE1_BOOT_ADDRESS ((unsigned int)&__base_BOOT_SECONDARY_CODE)

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
extern uint32_t Image$$CORE1_REGION$$Base;
extern uint32_t Image$$CORE1_REGION$$Length;
#define CORE1_IMAGE_START &Image$$CORE1_REGION$$Base
#elif defined(__ICCARM__)
extern unsigned char core1_image_start[];
#define CORE1_IMAGE_START core1_image_start
#elif (defined(__GNUC__)) && (!defined(__MCUXPRESSO))
extern const char core1_image_start[];
extern const char *core1_image_end;
extern uint32_t core1_image_size;
#define CORE1_IMAGE_START ((void *)core1_image_start)
#define CORE1_IMAGE_SIZE  ((void *)core1_image_size)
#endif

#define DEMO_SPC_BASE               SPC0

#define AFE_LPSPI_MASTER_CLK_FREQ                 CLOCK_GetLPFlexCommClkFreq(5u)
#define AFE_LPSPI_MASTER_BASEADDR         		  (LPSPI5)
#define AFE_LPSPI_MASTER_PCS_FOR_INIT     (kLPSPI_Pcs0)
#define AFE_LPSPI_MASTER_PCS_FOR_TRANSFER (kLPSPI_MasterPcs0)
#define AFE_LPSPI_MASTER_DMA_BASE         DMA0
#define AFE_LPSPI_MASTER_DMA_RX_CHANNEL   0U
#define AFE_LPSPI_MASTER_DMA_TX_CHANNEL   1U
#define AFE_LPSPI_TRANSMIT_EDMA_CHANNEL      kDma0RequestMuxLpFlexcomm5Tx
#define AFE_LPSPI_RECEIVE_EDMA_CHANNEL       kDma0RequestMuxLpFlexcomm5Rx

#define DEMO_LPSPI_TRANSMIT_EDMA_CHANNEL      kDma0RequestMuxLpFlexcomm5Tx
#define DEMO_LPSPI_RECEIVE_EDMA_CHANNEL       kDma0RequestMuxLpFlexcomm5Rx ////
#define TRANSFER_SIZE     32U     /* Transfer dataSize */
#define BUFFER_SIZE 	  TRANSFER_SIZE/sizeof(uint16_t)
#define TRANSFER_BAUDRATE 3000000U /* Transfer baudrate - 500k */

#define DRDY_EDMA_TRIGGER_Tx_CHANNEL      2U
#define DRDY_MUX_EDMA_CHANNEL      kDma0RequestMuxGpio1PinEventRequest0

#define DEMO_LPCMP_BASE             CMP0
#define DEMO_LPCMP_USER_CHANNEL_L1  1U
#define DEMO_LPCMP_USER_CHANNEL_L2  0U
#define DEMO_LPCMP_USER_CHANNEL_L3  5U	// N side
#define DEMO_LPCMP_DAC_CHANNEL      7U
#define DEMO_LPCMP_IRQ_ID           HSCMP0_IRQn
#define DEMO_LPCMP_IRQ_HANDLER_FUNC HSCMP0_IRQHandler

#define DEMO_VREF_BASE VREF0

#define PB_UP_WUU_SW_GPIO        GPIO0
#define PB_UP_WUU_SW_PIN   	     4U
#define PB_UP_WUU_SW_IRQ         GPIO00_IRQn
#define PB_UP_WUU_SW_IRQ_HANDLER GPIO00_IRQHandler
#define PB_UP_WUU_SW_NAME        "SW4"

#define MAG_TAMPER_GPIO       	GPIO3
#define MAG_TAMPER_GPIO_PIN   	9U
#define MAG_TAMPER_IRQ         GPIO30_IRQn
#define MAG_TAMPER_IRQ_HANDLER GPIO30_IRQHandler

#define AC_MAINS_ON_GPIO        GPIO4
#define AC_MAINS_ON_PIN   	    0U
#define AC_MAINS_ON_IRQ         GPIO40_IRQn
#define AC_MAINS_ON_IRQ_HANDLER GPIO40_IRQHandler

#define BOARD_I2C_MASTER_INSTANCE (7U)

#define AFE_SPI_DATA_READY_GPIO 	GPIO1
#define AFE_SPI_DATA_READY_PIN   	14U

#define APP_LPTMR_BASE     LPTMR1
#define LPTMR_USEC_COUNT   1000
#define APP_LPTMR_IRQn     LPTMR1_IRQn
#define LPTMR_APP_HANDLER  LPTMR1_IRQHandler
#define LPTMR_SOURCE_CLOCK 16000//(CLOCK_GetFreq(kCLOCK_Fro12M))
#define LPTMR_FREQ		   (1000000/LPTMR_USEC_COUNT)

#define HEARTBEAT_FREQ_HZ 1.0f /* 1HZ */
#define HEARTBEAT_PERIOD (float)(1/HEARTBEAT_FREQ_HZ)

#define TEMPERATURE_FREQ_HZ 1.0f
#define TEMPERATURE_PERIOD (float)(1/TEMPERATURE_FREQ_HZ)
#define TEMPERATURE_I2C_BASE LPI2C7
#define TEMPERATURE_DEVICE_ADDR 0x48U



/*${macro:end}*/
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*${prototype:start}*/
void BOARD_InitHardware(void);
void BOARD_InitUARTComm(void);
#ifdef CORE1_IMAGE_COPY_TO_RAM
uint32_t get_core1_image_size(void);
#endif
/*${prototype:end}*/

#endif /* _APP_H_ */
