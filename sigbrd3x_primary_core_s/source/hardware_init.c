/*
 * Copyright 2022-2023, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/*${header:start}*/
#include "pin_mux.h"
#include "board.h"
#include "app.h"
#include "mcmgr.h"
#include "tzm_config.h"
#include "fsl_lpuart.h"

#include "fsl_spc.h"
#include "fsl_vref.h"
/*${header:end}*/

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*${function:start}*/
void BOARD_InitHardware(void)
{
    /* attach FRO 12M to FLEXCOMM4 (debug console) */
    CLOCK_SetClkDiv(kCLOCK_DivFlexcom4Clk, 1u);
    CLOCK_AttachClk(BOARD_DEBUG_UART_CLK_ATTACH);
    RESET_ClearPeripheralReset(BOARD_DEBUG_UART_RST);

    /* attach FRO 12M to FLEXCOMM7 */
    CLOCK_SetClkDiv(kCLOCK_DivFlexcom7Clk, 1u);
    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM7);

    /* attach FRO 12M to FLEXCOMM5 */
    CLOCK_SetClkDiv(kCLOCK_DivFlexcom5Clk, 1u);
    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM5);

    /* Use PLLO clock for Ctimer3 */
    CLOCK_SetClkDiv(kCLOCK_DivCtimer3Clk, 64u);
    CLOCK_AttachClk(kPLL0_to_CTIMER3);

    /* Use FRO HF clock for Ctimer0 */
    CLOCK_SetClkDiv(kCLOCK_DivCtimer0Clk, 1u);
    CLOCK_AttachClk(kFRO_HF_to_CTIMER0);

	CLOCK_EnableClock(kCLOCK_Dma0);
	
	/* enable CMP0, CMP0_DAC  and VREF. */
    SPC_EnableActiveModeAnalogModules(DEMO_SPC_BASE, (kSPC_controlCmp0 | kSPC_controlCmp0Dac | kSPC_controlVref));

    /* enable analog module - OPAMP0, OPAMP1, and OPAMP2*/
    SPC_EnableActiveModeAnalogModules(DEMO_SPC_BASE, kSPC_controlOpamp0);
    SPC_EnableActiveModeAnalogModules(DEMO_SPC_BASE, kSPC_controlOpamp1);
    SPC_EnableActiveModeAnalogModules(DEMO_SPC_BASE, kSPC_controlOpamp2);

	vref_config_t vrefConfig;
	VREF_GetDefaultConfig(&vrefConfig);

	vrefConfig.enableHCBandgap = true;
	/* Initialize VREF module, the VREF module is only used to supply the bias current for LPADC. */
	VREF_Init(DEMO_VREF_BASE, &vrefConfig);
	/* Set VREFO to 1.2V */
	VREF_SetTrim21Val(DEMO_VREF_BASE, 2U);

	/* Enables the clk_16k[1] */
	CLOCK_SetupClk16KClocking(kCLOCK_Clk16KToVsys);

    /* enable clock for GPIO*/
	CLOCK_EnableClock(kCLOCK_Gpio0);
	CLOCK_EnableClock(kCLOCK_Gpio1);
    CLOCK_EnableClock(kCLOCK_Port1);
	BOARD_InitBootPins();
    BOARD_InitBootClocks();

    /*!< Set up clock selectors  */
    CLOCK_AttachClk(kPLL0_to_MAIN_CLK);
    CLOCK_AttachClk(kFRO_HF_to_ADC0);                  /*!< Switch ADC0 to FRO_HF */
    CLOCK_AttachClk(kFRO_HF_to_ADC1);                  /*!< Switch ADC1 to FRO_HF */
    CLOCK_AttachClk(kFRO12M_to_CTIMER4);               /*!< Switch CTIMER4 to FRO12M */
    CLOCK_AttachClk(kCLK_1M_to_WDT1);                  /*!< Switch WDT1 to CLK_1M */
    CLOCK_AttachClk(kFRO_HF_to_CMP0F);                 /*!< Switch CMP0F to FRO_HF */
    CLOCK_AttachClk(kFRO_HF_to_CMP1F);                 /*!< Switch CMP1F to FRO_HF */
    CLOCK_AttachClk(kFRO_HF_to_CMP2F);                 /*!< Switch CMP2F to FRO_HF */

    /*!< Set up dividers */
    CLOCK_SetClkDiv(kCLOCK_DivAhbClk, 1U);             /*!< Set AHBCLKDIV divider to value 1 */
    CLOCK_SetClkDiv(kCLOCK_DivAdc0Clk, 1U);            /*!< Set ADC0CLKDIV divider to value 1 */
    CLOCK_SetClkDiv(kCLOCK_DivAdc1Clk, 1U);            /*!< Set ADC1CLKDIV divider to value 1 */
    CLOCK_SetClkDiv(kCLOCK_DivCtimer4Clk, 1U);         /*!< Set CTIMER4CLKDIV divider to value 1 */
    CLOCK_SetClkDiv(kCLOCK_DivCmp0FClk, 2U);           /*!< Set CMP0FCLKDIV divider to value 2 */
    CLOCK_SetClkDiv(kCLOCK_DivCmp1FClk, 2U);           /*!< Set CMP1FCLKDIV divider to value 2 */
    CLOCK_SetClkDiv(kCLOCK_DivCmp2FClk, 2U);           /*!< Set CMP2FCLKDIV divider to value 2 */

    /* CTIMER 1 clock divider enable, 150MHz / 64  */
	CLOCK_SetClkDiv(kCLOCK_DivCtimer1Clk, 64u);
	CLOCK_AttachClk(kPLL0_to_CTIMER1);
	CLOCK_EnableClock(kCLOCK_Timer1);

	/* CTIMER 2 clock divider enable, 150MHz / 64  */
	CLOCK_SetClkDiv(kCLOCK_DivCtimer2Clk, 64u);
	CLOCK_AttachClk(kPLL0_to_CTIMER2);
	CLOCK_EnableClock(kCLOCK_Timer2);

    /* Enable PWM0 SUB Clockn */
    SYSCON->PWM0SUBCTL |=
    		(SYSCON_PWM0SUBCTL_CLK0_EN_MASK | SYSCON_PWM0SUBCTL_CLK1_EN_MASK | SYSCON_PWM0SUBCTL_CLK2_EN_MASK);

    /* Enable PWM1 SUB Clockn */
    SYSCON->PWM1SUBCTL |=
    		(SYSCON_PWM1SUBCTL_CLK0_EN_MASK | SYSCON_PWM1SUBCTL_CLK1_EN_MASK | SYSCON_PWM1SUBCTL_CLK2_EN_MASK | SYSCON_PWM1SUBCTL_CLK3_EN_MASK);

    /* Enable fro16k[0] to domain Vbat and Main */
    CLOCK_SetupClk16KClocking(kCLOCK_Clk16KToVbat | kCLOCK_Clk16KToMain);

    /* Enable FRO 1M clock for WWDT module. */
    SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_FRO1MHZ_CLK_ENA_MASK;
}

void BOARD_InitUARTComm(void)
{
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

	LPUART_Init(LPUART4, &uartConfig, BOARD_DEBUG_UART_CLK_FREQ);
	/* Enable RX interrupt. */
	LPUART_EnableInterrupts(HOST_UART_BASE_PTR_CONTROL, kLPUART_RxDataRegFullInterruptEnable);

	NVIC_SetPriority(LP_FLEXCOMM4_IRQn, HOST_UART_INTERRUPT_PRIORITY);
	EnableIRQ(LP_FLEXCOMM4_IRQn);
}


#ifdef CORE1_IMAGE_COPY_TO_RAM
uint32_t get_core1_image_size(void)
{
    uint32_t image_size;
#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
    image_size = (uint32_t)&Image$$CORE1_REGION$$Length;
#elif defined(__ICCARM__)
#pragma section = "__core1_image"
    image_size = (uint32_t)__section_end("__core1_image") - (uint32_t)&core1_image_start;
#elif defined(__GNUC__)
    image_size = (uint32_t)core1_image_size;
#endif
    return image_size;
}
#endif

/*!
 * @brief Application-specific implementation of the SystemInitHook() weak function.
 */
void SystemInitHook(void)
{
    /* The TrustZone should be configured as early as possible after RESET.
       Therefore it is called from SystemInit() during startup. The SystemInitHook()
       weak function overloading is used for this purpose. */
    BOARD_InitBootTEE();

    /* Initialize MCMGR - low level multicore management library. Call this
       function as close to the reset entry as possible to allow CoreUp event
       triggering. The SystemInitHook() weak function overloading is used in this
       application. */
    (void)MCMGR_EarlyInit();
}
/*${function:end}*/
