/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "message_transport_uart.h"
#include "message_transport_pal.h"
#include "fsl_lpuart.h"
#if NON_SECURE
#include "veneer_table.h"
#endif
#if SDK_OS_BAREMETAL
#include "swisr.h"
#elif SDK_OS_FREE_RTOS
#endif
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define UARTInterface 		LPUART4
#define UARTHandlerHost     LP_FLEXCOMM4_IRQHandler
#define NUMBER_OF_MESSAGE_TO_PROCESS 2
/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint8_t  uartRxPortStatus[NUM_UART_CHANNEL];
volatile uint8_t  uartTxPortStatus[NUM_UART_CHANNEL];
uint16_t uartRxBufIndex[NUM_UART_CHANNEL];
uint16_t uartTxBufIndex[NUM_UART_CHANNEL];
uint16_t uartBytesToTx[NUM_UART_CHANNEL];
uint8_t *pUartTxBuffer[NUM_UART_CHANNEL];
LPUART_Type *uart[NUM_UART_CHANNEL] = {HOST_UART_BASE_PTR_CONTROL};

static serial_buffer_t msg_to_process[NUMBER_OF_MESSAGE_TO_PROCESS];
static uint8_t msg_read_idx, msg_write_idx;

/*******************************************************************************
 * Prototype
 ******************************************************************************/
/*!
 * @brief Handle the interrupts related to UART index.
 *
 * @param uint_index index of the UART port
 */
void UARTHandler(UART_INDEX uint_index);

/*******************************************************************************
 * Code
 ******************************************************************************/

void Comm_Process(void)
{
	e_meter_message_crc_t *s_msg_crc = NULL;
	
	while ((msg_to_process[msg_read_idx].buffer != NULL))
	{
		MessageTransport_RcvCallback(&msg_to_process[msg_read_idx], &s_msg_crc);

		uint32_t primask = DisableGlobalIRQ();
		msg_to_process[msg_read_idx].buffer = NULL;
		msg_to_process[msg_read_idx].size = 0;
		msg_read_idx = (msg_read_idx + 1) % NUMBER_OF_MESSAGE_TO_PROCESS;
		EnableGlobalIRQ(primask);

		if (s_msg_crc != NULL)
		{
			MessageTransport_RcvProcess(s_msg_crc);
		}

		s_msg_crc = NULL;
	}
}

message_transport_status_t UART_MessageTransportSend(const serial_buffer_t *buffer)
{

	while (uartTxPortStatus[UART_CONTROL_INDEX] == UART_TXING)
	{
	//	__asm__("BKPT");
	}

	UART_Transmit(UART_CONTROL_INDEX, buffer->buffer, buffer->size);
	return MessageTransport_NonBlocking;
}

message_transport_status_t UART_MessageTransportReceive(uint8_t *buffer, size_t *length)
{
	return MessageTransport_Ok;
}

/*!
 * brief Initializes the UART instances which are required for communication
 * with host clients.
 */
void Uart_ModuleInit(void)
{

	const serial_handler_message_handler_t serial_handler = {
			.send = UART_MessageTransportSend,
			.rcv = UART_MessageTransportReceive,
	};

	MessageTransport_Init(&serial_handler);
#if NON_SECURE
	NVIC_MakeIRQNS(SWISR_VECTOR_0);
	Init_LPUART_HOST_NS();
	NVIC_MakeIRQNS(BOARD_UART_IRQ);
#else
	lpuart_config_t uartConfig;

	/* Host UART  */
	/*
	 * uartConfig.baudRate_Bps = 115200;
	 * uartConfig.parityMode = kUART_ParityDisabled;
	 * uartConfig.stopBitCount = kUART_OneStopBit;
	 * uartConfig.txFifoWatermark = 0;
	 * uartConfig.rxFifoWatermark = 1;
	 * uartConfig.enableTx = false;
	 * uartConfig.enableRx = false;
	 */
	LPUART_GetDefaultConfig(&uartConfig);
	uartConfig.baudRate_Bps = 115200;
	uartConfig.enableTx     = true;
	uartConfig.enableRx     = true;

	LPUART_Init(HOST_UART_BASE_PTR_CONTROL, &uartConfig, HOST_UART_CONTROL_CLOCK);
	/* Enable RX interrupt. */
	LPUART_EnableInterrupts(HOST_UART_BASE_PTR_CONTROL, kLPUART_RxDataRegFullInterruptEnable);


	NVIC_SetPriority(LP_FLEXCOMM4_IRQn, HOST_UART_INTERRUPT_PRIORITY);
	EnableIRQ(LP_FLEXCOMM4_IRQn);
#endif /* NON_SECURE */
	uartRxPortStatus[UART_CONTROL_INDEX] = uartTxPortStatus[UART_CONTROL_INDEX] = UART_IDLE;
	uartRxBufIndex[UART_CONTROL_INDEX] = 0;
	uartTxBufIndex[UART_CONTROL_INDEX] = 0;

#if SDK_OS_BAREMETAL
    /* Initialize the Software interrupt for Comm_Process */
    ChangeIRQHandler (SWISR_VECTOR_0, PRI_LVL4, Comm_Process);
#endif
    //UART_Transmit(UART_CONTROL_INDEX, "TOSEND", 5);
}

/*!
 * @brief Callback function for any UART instances in MCU.
 */
void UARTHandlerHost(void)
{
	UARTHandler(UART_CONTROL_INDEX);
}

/*!
 * @brief Callback function being invoked from the ISR of the UART instances.
 * - Rx operation: copies data bytes from UART DATA/FIFO to system RAM buffer.
 * Indicates to application tasks about the current state of Rx process.
 * - Tx operation: writes UART DATA register from system RAM buffer.
 * Indicates to application tasks about the current state of Tx process.
 *
 * param uart_index Index of the UART Port.
 */
void UARTHandler(UART_INDEX uart_index)
{
	/* Variable to store the received byte */

	volatile uint32_t uart_status;

	uart_status = LPUART_GetStatusFlags(uart[uart_index]);

	if ((kLPUART_RxOverrunFlag) & LPUART_GetStatusFlags(uart[uart_index]))
	{
		/* clear OR */
		LPUART_ClearStatusFlags(uart[uart_index], kLPUART_RxOverrunFlag);
	}

	/* If new data arrived. */
	if (kLPUART_RxDataRegFullFlag & uart_status)
	{
		uint8_t rxByte;
		static serial_buffer_t *uartRxBuffer[NUM_UART_CHANNEL] = {NULL};

		/*restart the advertisement notification*/
		//g_SleepNotification = SLEEP_NOTIFICATION_DISABLED;

		rxByte = LPUART_ReadByte(uart[uart_index]);

		/* Check if its the 1st byte of a receive sequence */
		if (uartRxPortStatus[uart_index] == UART_IDLE)
		{
			if (uartRxBuffer[uart_index] == NULL)
			{
				uartRxBuffer[uart_index] = MessageTransport_AcquireRcvBuffer();
			}

			if (uartRxBuffer[uart_index] != NULL)
			{
				/* Move to RXING only when a free buffer is available. If we lost part of the message
				 * the CRC will signal us. Up for the user to ask for retransmission */
				uartRxPortStatus[uart_index] = UART_RXING;
			}
		}

		if ((uartRxPortStatus[uart_index] == UART_RXING) && uartRxBuffer[uart_index])
		{
			if (rxByte == EOL)
			{
				uartRxPortStatus[uart_index] = UART_PROCESSING;
				uartRxBuffer[uart_index]->size = uartRxBufIndex[uart_index];

			}
			else
			{
				uartRxBuffer[uart_index]->buffer[uartRxBufIndex[uart_index]++] = rxByte;
				uartRxBufIndex[uart_index] %= uartRxBuffer[uart_index]->size;
			}
		}

		if (uartRxPortStatus[uart_index] == UART_PROCESSING)
		{

			uint32_t primask = DisableGlobalIRQ();
			if (msg_to_process[msg_write_idx].buffer == NULL)
			{
				msg_to_process[msg_write_idx].buffer = uartRxBuffer[uart_index]->buffer;
				msg_to_process[msg_write_idx].size = uartRxBuffer[uart_index]->size;
				msg_write_idx = (msg_write_idx + 1) % NUMBER_OF_MESSAGE_TO_PROCESS;

#if SDK_OS_BAREMETAL
				NVIC_CallIsr(SWISR_VECTOR_0);
#elif defined(SDK_OS_FREE_RTOS)

#endif
			}
			EnableGlobalIRQ(primask);
			uartRxBuffer[uart_index] = NULL;
			uartRxPortStatus[uart_index] = UART_IDLE;
			uartRxBufIndex[uart_index] = 0;
		}
	}
	else if ((kLPUART_TransmissionCompleteFlag) & LPUART_GetStatusFlags(uart[uart_index]))
	{
		if (uartBytesToTx[uart_index] == 0)
		{
			MessageTransport_SendCallback(pUartTxBuffer[uart_index]);
			uartTxBufIndex[uart_index] = 0;
			uartTxPortStatus[uart_index] = UART_IDLE;
			/* Disable transmit */
			LPUART_DisableInterrupts(uart[uart_index], kLPUART_TransmissionCompleteInterruptEnable);
		}
		else
		{
			LPUART_WriteByte(uart[uart_index],*(pUartTxBuffer[uart_index] + uartTxBufIndex[uart_index]++));
			uartBytesToTx[uart_index]--;
		}
	}

	SDK_ISR_EXIT_BARRIER;
}

/*!
 * @brief Initiates a character buffer data transmission through UART port.
 * Only the 1st byte is written to UART DATA register while the rest of the buffer
 * data are sent from the ISR callback.
 *
 * @param uart_index index of the uart channel.
 * @param txBuff     pointer of the transmission buffer.
 * @param txLength   length of the packet to be transmitted.
 */
void UART_Transmit(UART_INDEX uart_index, uint8_t* txBuff, uint16_t txLength)
{
	pUartTxBuffer[uart_index] = txBuff;
	uartBytesToTx[uart_index] = txLength;
//	uartRxPortStatus[uart_index] = UART_IDLE;
	uartTxPortStatus[uart_index] = UART_TXING;
	uartTxBufIndex[uart_index] = 0;
	/* Enable transmit */
	LPUART_EnableInterrupts(uart[uart_index], kLPUART_TransmissionCompleteInterruptEnable);
}
