/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veneer_table.h"
#include "veneer_table_evse.h"
#include "board.h"
#include "fsl_debug_console.h"
#include "app.h"
#include "fsl_irtc.h"
#include "fsl_lptmr.h"
#include "fsl_ctimer.h"
#include "fsl_wwdt.h"
#include "swisr.h"

#include "comm_command_proc_emeter.h"
#include "command_to_event.h"
#include "pca85176.h"
#include "lcdglass_fpt12597.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define PB_MODE_TIMEOUT					 4U /* 4 * 0.5 = 2 seconds */


/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t g_command_id_event = 0;
irtc_datetime_t g_datetimeGet;
volatile bool g_ac_mains_on_detected = true;
uint8_t g_push_button_mode_timeout = 0;
uint8_t g_evseemeterHWVer = 3;	/* 3X */
volatile bool g_MagTamper = false;
uint16_t g_wdog_refresh_timeout = 0;

uint8_t heartbeat_period = DEFAULT_HEARTBEAT_PERIOD;

/*******************************************************************************
 * Code
 ******************************************************************************/


/*!
 * @brief Interrupt service function of switch.
 *
 */
void PB_UP_WUU_SW_IRQ_HANDLER(void)
{
	uint32_t pinInterruptSetFlag;

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
	pinInterruptSetFlag = GPIO_GpioGetInterruptFlags(PB_UP_WUU_SW_GPIO);
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(PB_UP_WUU_SW_GPIO, pinInterruptSetFlag);
#else
    pinInterruptSetFlag = GPIO_PortGetInterruptFlags(GPIO0);
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(GPIO0, pinInterruptSetFlag);
#endif
    if (0U != pinInterruptSetFlag)
    {
        if (pinInterruptSetFlag & (1 << PB_UP_WUU_SW_PIN))
        {
        	LCD_NextDisplay();
        	g_push_button_mode_timeout = PB_MODE_TIMEOUT;
        }
    }
    SDK_ISR_EXIT_BARRIER;
}

void MAG_TAMPER_IRQ_HANDLER(void)
{
	uint32_t pinInterruptSetFlag;

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
	pinInterruptSetFlag = GPIO_GpioGetInterruptFlags(MAG_TAMPER_GPIO);
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(MAG_TAMPER_GPIO, 1U << MAG_TAMPER_GPIO_PIN);
#else
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(MAG_TAMPER_GPIO, 1U << MAG_TAMPER_GPIO_PIN);
#endif
    if (0U != pinInterruptSetFlag)
    {
    	if (pinInterruptSetFlag & (1 << MAG_TAMPER_GPIO_PIN))
    	{
    		if (!GPIO_PinRead(MAG_TAMPER_GPIO, MAG_TAMPER_GPIO_PIN))
    		{
    			/* Change state of button. */
    			g_MagTamper = true;
    		}
    		else
    		{
    			/* Change state of button. */
    			g_MagTamper = false;
    		}
    	}
    }

    SDK_ISR_EXIT_BARRIER;
}

void EVSE_Set_EventsAsync(command_id_t event_id)
{
	g_command_id_event |= command_to_event(event_id);
}

void App_GPIOs_Init(void)
{
	/* Define the init structure for the input switch pin */
	gpio_pin_config_t gpio_in_config = {
			kGPIO_DigitalInput,
			0,
	};

	/* Init input MAG_TAMPER GPIO */
	GPIO_PinInitNS(MAG_TAMPER_GPIO, MAG_TAMPER_GPIO_PIN, &gpio_in_config);

	EnablePinsInterruptNS(MAG_TAMPER_GPIO, MAG_TAMPER_GPIO_PIN);

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
		(!defined(FSL_FEATURE_SOC_PORT_COUNT))
	GPIO_SetPinInterruptConfig(MAG_TAMPER_GPIO, MAG_TAMPER_GPIO_PIN, kGPIO_InterruptEitherEdge);
#else
	PORT_SetPinInterruptConfig(MAG_TAMPER_GPIO, MAG_TAMPER_GPIO_PIN, kPORT_InterruptFallingEdge);
#endif
	NVIC_MakeIRQNS(MAG_TAMPER_IRQ);
	EnableIRQWithPriority(MAG_TAMPER_IRQ, PRI_LVL4);

	EnablePinsInterruptNS(PB_UP_WUU_SW_GPIO, PB_UP_WUU_SW_PIN);

	/* Init input switch PB_UP GPIO. */
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
		(!defined(FSL_FEATURE_SOC_PORT_COUNT))
	GPIO_SetPinInterruptConfig(PB_UP_WUU_SW_GPIO, PB_UP_WUU_SW_PIN, kGPIO_InterruptFallingEdge);
#else
	PORT_SetPinInterruptConfig(BOARD_SW_PORT, PB_UP_WUU_SW_PIN, kPORT_InterruptFallingEdge);
#endif
	NVIC_MakeIRQNS(PB_UP_WUU_SW_IRQ);
	EnableIRQWithPriority(PB_UP_WUU_SW_IRQ, PRI_LVL4);

	GPIO_PinInitNS(PB_UP_WUU_SW_GPIO, PB_UP_WUU_SW_PIN, &gpio_in_config);

	/* Init input HW_ID0 GPIO */
	GPIO_PinInitNS(HW_ID0_GPIO, HW_ID0_GPIO_PIN, &gpio_in_config);

	/* Read HW_ID0 pin state */
	if (GPIO_PinRead(HW_ID0_GPIO, HW_ID0_GPIO_PIN) == 0)
	{
		g_evseemeterHWVer = 3U; /* 3X */
	}
	else
	{
		g_evseemeterHWVer = -1;	/* Invalid */
	}
}

/* Called @2 Hz */
void LPTMR_APP_HANDLER(void)
{
	const static uint8_t lptmr_freq = LPTMR_FREQ;
	static uint8_t lcd_refresh_period = DEFAULT_LCD_REFRESH_PERIOD * lptmr_freq;
	static uint8_t heartbeat_static_count = 0U;
    LPTMR_ClearStatusFlags(DEMO_LPTMR_BASE, kLPTMR_TimerCompareFlag);

	if(!g_push_button_mode_timeout)
	{
		if(lcd_refresh_period == DEFAULT_LCD_REFRESH_PERIOD * lptmr_freq)
		{
			/* update menu index                                                    */
			LCD_NextDisplay();
			lcd_refresh_period = 0U;
		}
		else
		{
			lcd_refresh_period++;
		}
	}

    if(g_push_button_mode_timeout)
    {
    	g_push_button_mode_timeout--;
    }

    if (heartbeat_period != 0)
    {
    	if (heartbeat_period * lptmr_freq  == heartbeat_static_count)
    	{
    		heartbeat_static_count = 0;
    		g_command_id_event |= command_to_event(COMMAND_ID_SET_HEARTBEAT);
    	}
    	heartbeat_static_count++;
    }
    else
    {
    	heartbeat_static_count = 0;
    }



    /*
     * Workaround for TWR-KV58: because write buffer is enabled, adding
     * memory barrier instructions to make sure clearing interrupt flag completed
     * before go out ISR
     */
    __DSB();
    __ISB();
}

void App_Timer_Init(void)
{
	lptmr_config_t lptmrConfig;

	/* Configure LPTMR */
	/*
	 * lptmrConfig.timerMode = kLPTMR_TimerModeTimeCounter;
	 * lptmrConfig.pinSelect = kLPTMR_PinSelectInput_0;
	 * lptmrConfig.pinPolarity = kLPTMR_PinPolarityActiveHigh;
	 * lptmrConfig.enableFreeRunning = false;
	 * lptmrConfig.bypassPrescaler = true;
	 * lptmrConfig.prescalerClockSource = kLPTMR_PrescalerClock_1;
	 * lptmrConfig.value = kLPTMR_Prescale_Glitch_0;
	 */
	/* Note: the input clock source for prescaler clock must be enabled and attached in advance with configuration in SYSCON or SCG */
	LPTMR_GetDefaultConfig(&lptmrConfig);

	/* Initialize the LPTMR */
	LPTMR_Init(DEMO_LPTMR_BASE, &lptmrConfig);

	/*
	 * Set timer period.
	 * Note : the parameter "ticks" of LPTMR_SetTimerPeriod should be equal or greater than 1.
	 */
	LPTMR_SetTimerPeriod(DEMO_LPTMR_BASE, USEC_TO_COUNT(LPTMR_USEC_COUNT, LPTMR_SOURCE_CLOCK));

	/* Enable timer interrupt */
	LPTMR_EnableInterrupts(DEMO_LPTMR_BASE, kLPTMR_TimerInterruptEnable);

	NVIC_MakeIRQNS(DEMO_LPTMR_IRQn);
	/* Enable at the NVIC */
	EnableIRQWithPriority(DEMO_LPTMR_IRQn, PRI_LVL4);

	/* Start counting */
	LPTMR_StartTimer(DEMO_LPTMR_BASE);
}

uint8_t GetHeartBeat_Period()
{
	return heartbeat_period;
}

void SetHeartBeat_Period(uint8_t new_period)
{
	heartbeat_period = new_period;
}

/*!
 * @brief Initialization function to feed external WDOG h/w using CTIMER Match1 output.
 *
 */
void Init_ExtWdog(void)
{
	ctimer_config_t config;
	ctimer_match_config_t matchConfig1;

	CTIMER_GetDefaultConfig(&config);

	CTIMER_InitNS(EXT_WDOG_FEEDER_CTIMER, &config);

	/* Configuration 1 */
	matchConfig1.enableCounterReset = true;
	matchConfig1.enableCounterStop  = false;
	matchConfig1.matchValue         = CLOCK_GetCTimerClkFreqNS(0U) / 2;	/* match every 500 msec */
	matchConfig1.outControl         = kCTIMER_Output_Toggle;
	matchConfig1.outPinInitState    = false;
	matchConfig1.enableInterrupt    = false;

	/* Setup the match value */
	CTIMER_SetupMatch(EXT_WDOG_FEEDER_CTIMER, EXT_WDOG_FEEDER_CTIMER_MAT1_OUT, &matchConfig1);

	/* Start once for ever */
	CTIMER_StartTimer(EXT_WDOG_FEEDER_CTIMER);
}

#if (MCU_WWDT_NSAPP_ENABLE == 1)
/*!
 * @brief Initialization function to feed external WDOG h/w using CTIMER Match1 output.
 *
 */
void Init_MCUWWDT1(void)
{
	wwdt_config_t config;
	uint32_t wdtFreq;

	wdtFreq = CLOCK_GetWdtClkFreqNS(1U);

	WWDT_GetDefaultConfig(&config);

	/*
	 * Set watchdog feed time constant to approximately 6s
	 * Set watchdog warning time to 512 ticks after feed time constant
	 * Set watchdog window time to 1s
	 */
	/* The WDT divides the input frequency into it by 4 */
	config.timeoutValue = (wdtFreq/4) * MCU_WWDT_NSAPP_TIMEOUT_SEC;
	config.windowValue  = (wdtFreq/4) * 1;
	/* Configure WWDT to reset on timeout */
	config.enableWatchdogReset = true;
	/* Setup watchdog clock frequency(Hz). */
	config.clockFreq_Hz = wdtFreq;
	WWDT_InitNS(MCU_WWDT_NSAPP, &config);
}
#endif

/*!
 * @brief Main function
 */
int main(void)
{
    /* Initialize and start Ctimer0 output feeder to external WDOG HW. Jumper short J10 can be put. */
    Init_ExtWdog();
	
#if (MCU_WWDT_NSAPP_ENABLE == 1)
    /* Initialize and start MCU internal WWDT1. */
    Init_MCUWWDT1();
#endif

    EVSE_Set_EventAsync_CbNS(EVSE_Set_EventsAsync);

    Communication_Init();

    /* Initialize PCA85176(I2C) LCD */
    LCD_Init();

    /* Initialize board GPIOs port pins */
    App_GPIOs_Init();

    App_Timer_Init();

    Emeter_AsyncSend(COMMAND_ID_SET_BOOT_COMPLET);

    for(;;)
    {
    	uint32_t event = 0x1;
    	uint32_t copy_for_async = 0;
    	if (g_command_id_event)
    	{
        	uint32_t primask = DisableGlobalIRQ();
        	copy_for_async = g_command_id_event;
        	g_command_id_event = 0;
        	EnableGlobalIRQ(primask);
    	}

    	while (copy_for_async != 0)
    	{
    		if(copy_for_async & event)
    		{
    			Emeter_AsyncSend(event_to_command(event));
				/* Remove the event if found */
    			copy_for_async = copy_for_async & (~event);
    		}
    		event = event << 1;
    	}
#if (MCU_WWDT_NSAPP_ENABLE == 1)
    	/* User need feed watch dog
    	 * in the time period after entering refresh window.
    	 */
    	if ((g_wdog_refresh_timeout == 0) && (MCU_WWDT_NSAPP->TV < MCU_WWDT_NSAPP->WINDOW))
    	{
    		WWDT_Refresh(MCU_WWDT_NSAPP);
    		g_wdog_refresh_timeout = MCU_WWDT_NSAPP_REFRESH_TIMEOUT;
    	}
    	else if (g_wdog_refresh_timeout > 0)
    	{
    		g_wdog_refresh_timeout--;
    	}
#endif
    }
}
