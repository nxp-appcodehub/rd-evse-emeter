/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if (__ARM_FEATURE_CMSE & 1) == 0
#error "Need ARMv8-M security extensions"
#elif (__ARM_FEATURE_CMSE & 2) == 0
#error "Compile with --cmse"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "veneer_table.h"
#include "tzm_config.h"
#include "board.h"
#include "fsl_debug_console.h"
#include "app.h"
#include "tzm_api.h"


#include "swisr.h"
#include "fsl_lptmr.h"
#include "fsl_pint.h"
#include "fsl_lpi2c.h"
#include "fsl_irtc.h"
#include "fsl_inputmux_connections.h"

#include "meterconfig.h"
#include "metrology_app.h"
#include "multicore_comm.h"
#include "i2ceepromdriver.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define I2C_BAUDRATE               100000U

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
irtc_datetime_t boot_time;

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Initialize a time base timer for the secure application
 *
 */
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
	/* FRO_12M */
	//lptmrConfig.prescalerClockSource = kLPTMR_PrescalerClock_0;
	/* Note: the input clock source for prescaler clock must be enabled and attached in advance with configuration in SYSCON or SCG */
	LPTMR_GetDefaultConfig(&lptmrConfig);

	/* Initialize the LPTMR */
	LPTMR_Init(APP_LPTMR_BASE, &lptmrConfig);

	/*
	 * Set timer period.
	 * Note : the parameter "ticks" of LPTMR_SetTimerPeriod should be equal or greater than 1.
	 */
	LPTMR_SetTimerPeriod(APP_LPTMR_BASE, USEC_TO_COUNT(LPTMR_USEC_COUNT, LPTMR_SOURCE_CLOCK));

	/* Enable timer interrupt */
	LPTMR_EnableInterrupts(APP_LPTMR_BASE, kLPTMR_TimerInterruptEnable);

	/* Enable at the NVIC */
	EnableIRQWithPriority(APP_LPTMR_IRQn, PRI_LVL4);

	/* Start counting */
	LPTMR_StartTimer(APP_LPTMR_BASE);
}

/*!
 * @brief Application timer callback, Called @1000 Hz
 *
 */
void LPTMR_APP_HANDLER(void)
{
	volatile static float heartbeat_count = 0U;
	volatile static float temperature_read_count = 0U;
	LPTMR_ClearStatusFlags(APP_LPTMR_BASE, kLPTMR_TimerCompareFlag);

	MulticoreCommunication_Process();

    if (heartbeat_count > LPTMR_FREQ)
    {
    	Async_SendMulticoreMessage(COMMAND_ID_SET_HEARTBEAT, 0);
    	heartbeat_count = 0;
    }

    if (temperature_read_count > LPTMR_FREQ)
    {
    	uint8_t ui8TempBuff[2];
    	uint16_t ui16ExtTemp = 0xFFFF;

    	if (BOARD_I2C_Read(TEMPERATURE_I2C_BASE, TEMPERATURE_DEVICE_ADDR, 0x00U, &ui8TempBuff[0], 2)
    			== kStatus_Success)
    	{
    		ui16ExtTemp = (((uint16_t)ui8TempBuff[0] << 8U) | (uint16_t)ui8TempBuff[1]);
    	}
    	Async_SendMulticoreMessage(COMMAND_ID_GET_TEMPERATURE, (uint32_t)ui16ExtTemp);
    	temperature_read_count = 0;
    }

    heartbeat_count += HEARTBEAT_FREQ_HZ;
    temperature_read_count += TEMPERATURE_FREQ_HZ;
}

/*!
 * @brief Initialize the kWh and kVARh LED for metrology accuracy pulsing
 *
 */
void APP_LED_Init(void)
{
	/***************************************************************************/
	/**** CTIMER1 setting, kWh pulse generator                              ****/
	/***************************************************************************/
	/* Match Mode, MAT3 reload, MAT0 Reset */
	CTIMER1->MCR                    =  ( CTIMER_MCR_MR0R(1) | CTIMER_MCR_MR3RL(1) );
	/* Match output Mode, MAT3 clear on Match */
	CTIMER1->EMR                    =  CTIMER_EMR_EMC3(1);
	/* PWM output Mode, MAT3 PWM mode */
	CTIMER1->PWMC                   =  CTIMER_PWMC_PWMEN3(1);
	/* MAT3 value, pulse rising Edge */
	CTIMER1->MR[3]                  =  CTIMER_MR_MATCH(0x4650);
	/* MAT0 value, pulse falling Edge */
	CTIMER1->MR[0]                  =  CTIMER_MR_MATCH(0x4660);
	/* MAT3 reload value, match "never" no more pulse */
	CTIMER1->MSR[3]                 =  CTIMER_MR_MATCH(0xFFFF);
	/* CTIMER 1 enable */
	CTIMER1->TCR                    =  CTIMER_TCR_CEN(1);

	/***************************************************************************/
	/**** CTIMER2 setting, kVARh pulse generator                            ****/
	/***************************************************************************/
	/* Match Mode, MAT2 reload, MAT0 Reset */
	CTIMER2->MCR                    =  ( CTIMER_MCR_MR0R(1) | CTIMER_MCR_MR2RL(1) );
	/* Match output Mode, MAT2 clear on Match */
	CTIMER2->EMR                    =  CTIMER_EMR_EMC2(1);
	/* PWM output Mode, MAT2 PWM mode */
	CTIMER2->PWMC                   =  CTIMER_PWMC_PWMEN2(1);
	/* MAT2 value, pulse rising Edge */
	CTIMER2->MR[2]                  =  CTIMER_MR_MATCH(0x4650);
	/* MAT3 value, pulse falling Edge */
	CTIMER2->MR[0]                  =  CTIMER_MR_MATCH(0x4660);
	/* MAT2 reload value, match "never" no more pulse */
	CTIMER2->MSR[2]                 =  CTIMER_MR_MATCH(0xFFFF);
	/* CTIMER 2 enable */
	CTIMER2->TCR                    =  CTIMER_TCR_CEN(1);
}

/*!
 * @brief Interrupt service function AC_MAINS_ON GPIO.
 *
 */
void AC_MAINS_ON_IRQ_HANDLER(void)
{
	uint32_t pinInterruptSetFlag;

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
	pinInterruptSetFlag = GPIO_GpioGetInterruptFlags(AC_MAINS_ON_GPIO);
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(AC_MAINS_ON_GPIO, pinInterruptSetFlag);
#else
    pinInterruptSetFlag = GPIO_PortGetInterruptFlags(AC_MAINS_ON_GPIO);
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(AC_MAINS_ON_GPIO, pinInterruptSetFlag);
#endif
    if (0U != pinInterruptSetFlag)
    {
        if (pinInterruptSetFlag & (1 << AC_MAINS_ON_PIN))
        {
        	g_ac_mains_on_detected = false;
        	/* Save latest energy to NVM */
        	SaveEnergyToNVM();
        }
    }
    SDK_ISR_EXIT_BARRIER;
}


/*!
 * @brief Initialize secure application specific GPIOs
 *
 */
void App_GPIOs_Init(void)
{
	/* Define the init structure for the input switch pin */
	gpio_pin_config_t gpio_in_config = {
			kGPIO_DigitalInput,
			0,
	};

	/* Init AC_MAINSON GPIO. */
	GPIO_PinInit(AC_MAINS_ON_GPIO, AC_MAINS_ON_PIN, &gpio_in_config);

	/* Read AC_MAINS_ON pin state */
	g_ac_mains_on_detected = (bool)GPIO_PinRead(AC_MAINS_ON_GPIO, AC_MAINS_ON_PIN);
	g_relayClosedState = true;

#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
		(!defined(FSL_FEATURE_SOC_PORT_COUNT))
	GPIO_SetPinInterruptConfig(AC_MAINS_ON_GPIO, AC_MAINS_ON_PIN, kGPIO_InterruptFallingEdge);
#else
	PORT_SetPinInterruptConfig(BOARD_SW_PORT, PB_UP_WUU_SW_PIN, kPORT_InterruptFallingEdge);
#endif

	EnableIRQ(AC_MAINS_ON_IRQ);
}

/*!
 * @brief Intializes I2C-device function driver.
 */
status_t I2CModuleInit(uint8_t i2c_instance)
{
	lpi2c_master_config_t masterConfig;
	LPI2C_Type *const kLpi2cBases[] = LPI2C_BASE_PTRS;
	LPI2C_Type *base = kLpi2cBases[i2c_instance];

	/*
	 * masterConfig.debugEnable = false;
	 * masterConfig.ignoreAck = false;
	 * masterConfig.pinConfig = kLPI2C_2PinOpenDrain;
	 * masterConfig.baudRate_Hz = 100000U;
	 * masterConfig.busIdleTimeout_ns = 0;
	 * masterConfig.pinLowTimeout_ns = 0;
	 * masterConfig.sdaGlitchFilterWidth_ns = 0;
	 * masterConfig.sclGlitchFilterWidth_ns = 0;
	 */
	LPI2C_MasterGetDefaultConfig(&masterConfig);

	/* Change the default baudrate configuration */
	masterConfig.baudRate_Hz = I2C_BAUDRATE;

	/* Initialize the LPI2C master peripheral */
	LPI2C_MasterInit(base, &masterConfig, CLOCK_GetLPFlexCommClkFreq(i2c_instance));
}

/*!
 * @brief Main function
 */
int main(void)
{

    volatile uint32_t cmc_srs;
    irtc_config_t irtcConfig;

    /* Initialize standard SDK demo application pins */
    BOARD_InitHardware();

    GPIO_EnablePinControlNonSecure(AC_MAINS_ON_GPIO, 1 << AC_MAINS_ON_PIN);
    GPIO_EnablePinControlNonPrivilege(AC_MAINS_ON_GPIO, 1 << AC_MAINS_ON_PIN);
    GPIO_EnableInterruptControlNonSecure(AC_MAINS_ON_GPIO, 0x1);



#ifdef CORE1_IMAGE_COPY_TO_RAM
    /* This section ensures the secondary core image is copied from flash location to the target RAM memory.
       It consists of several steps: image size calculation and image copying.
       These steps are not required on MCUXpresso IDE which copies the secondary core image to the target memory during
       startup automatically. */
    uint32_t core1_image_size;
    core1_image_size = get_core1_image_size();
    (void)PRINTF("Copy CORE1 image to address: 0x%x, size: %d\r\n", (void *)(char *)CORE1_BOOT_ADDRESS,
                 core1_image_size);

    /* Copy application from FLASH to RAM */
    (void)memcpy((void *)(char *)CORE1_BOOT_ADDRESS, (void *)CORE1_IMAGE_START, core1_image_size);

#ifdef APP_INVALIDATE_CACHE_FOR_SECONDARY_CORE_IMAGE_MEMORY
    invalidate_cache_for_core1_image_memory(CORE1_BOOT_ADDRESS, core1_image_size);
#endif /* APP_INVALIDATE_CACHE_FOR_SECONDARY_CORE_IMAGE_MEMORY*/

#endif /* CORE1_IMAGE_COPY_TO_RAM */

    /* Init the IRTC module */
    IRTC_GetDefaultConfig(&irtcConfig);
    if (IRTC_Init(RTC, &irtcConfig) == kStatus_Fail)
    {
    	return 1;
    }
    else
    {
        irtc_datetime_t datetime;
        BUILD_DATE_TIME (datetime);
        IRTC_SetDatetime(RTC, &datetime);
        IRTC_SetWriteProtection(RTC, true);
    }

    Init_MulticoreCommunication();

    /* Initialize the Software interrupt for Metering_Process */
    ChangeIRQHandler (SWISR_VECTOR_1, PRI_LVL2, Metering_Process);
    /* Initialize the Software interrupt for Metering_PostProcess */
    ChangeIRQHandler (SWISR_VECTOR_2, PRI_LVL3, Metering_PostProcess);
    /* Initialize the Software interrupt for Metering_PostProcess */
    ChangeIRQHandler (SWISR_VECTOR_3, PRI_LVL4, SaveEnergyToNVM);


    /* Initialize LPI2C7 driver */
    I2CModuleInit(BOARD_I2C_MASTER_INSTANCE);

    /* Initialize MCNXxx Flash driver */
    PFlash_Init();

    ReadEnergyFromNVM((void*)&ramcnt, sizeof(tCONFIG_NOINIT_DATA));
    if (ramcnt.flag != 0x5555)
    {
    	ramcnt = nvmcnt;
    	EEPROMWrite(BOARD_I2C_MASTER_INSTANCE, I2C_MASTER_SLAVE_ADDR_7BIT, EEPROM_ENERGY_SAVE_OFFSET, (void*)&ramcnt, sizeof(tCONFIG_NOINIT_DATA));
    }

    /* read application setting from flash; if called for the first time        */
    /* flag=0xffff then initialize clock and update flag                        */
    CONFIG_ReadFromNV ((tCONFIG_FLASH_DATA*)&ramcfg);
    if (ramcfg.flag == 0xffff)
    {
    	ramcfg = nvmcfg;
    	CONFIG_SaveToNV ((tCONFIG_FLASH_DATA*)&ramcfg, 0xfff5);
    }

    App_GPIOs_Init();

	/*Initialize the metering APIs with external AFE interface */
    Metering_Init(kMetAFEMode);

    /* Initialize AFE metering modules */
    Metering_MetrologyHWInit(kMetAFEMode);

    App_Timer_Init();
    APP_LED_Init();

    /* jump to the non-secure domain */
    TZM_JumpToNormalWorld(NON_SECURE_START);
    for (;;)
    {
        /* This point should never be reached */
    }
}
