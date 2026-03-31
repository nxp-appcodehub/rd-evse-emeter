/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FUSA_CONTROL_H_
#define FUSA_CONTROL_H_

#include <stdint.h>
#include "freemaster.h"
#include "app.h"


typedef void (*tPointerFcn)(void); /* pointer to function */

#define FS_LOAD_SW_ON				GPIO3->PSOR = GPIO_PSOR_PTSO10_MASK
#define FS_LOAD_SW_OFF				GPIO3->PCOR = GPIO_PCOR_PTCO10_MASK
#define FS_LOAD_SW_GET				GPIO3->PDIR&GPIO_PDIR_PDI10_MASK

#define FS_GET_MIRROR_STATE			GPIO1->PDIR&GPIO_PDIR_PDI1_MASK

#define FS_I2C_TEMP_ADDR			0x48U

/* Enable PWM outputs */
#define PWM_EN(x)        (x->OUTEN |= (PWM_OUTEN_PWMA_EN(0xF) | PWM_OUTEN_PWMB_EN(0xF)))
/* Disable PWM outputs */
#define PWM_DIS(x)       (x->OUTEN &= ~(PWM_OUTEN_PWMA_EN(0xF) | PWM_OUTEN_PWMB_EN(0xF)))

#define PWM_SET_DUTY(x, y)        \
    x->SM[3].VAL5 = y;            \
    x->MCTRL |= PWM_MCTRL_LDOK(15);

#define PWM_SET_INJ_FAULT(x)  		x->FTST = PWM_FTST_FTEST_MASK
#define PWM_CLR_INJ_FAULT(x)  		x->FTST = 0U

#define FS_FREQME_REF_SCALE		    10U
#define FS_FREQME_TIMEOUT 		    400U

#define FS_ADC0_FIFOA_EXP 			13U

#define FS_ADC1_FIFOA_EXP 			7U

#define FS_SLOW_LOOP_FREQ_HZ 		100U
#define FS_FAST_LOOP_FREQ_HZ        1000U

#define FS_CPUCLK_HZ 				150000000U
#define FS_PWM_FREQ_HZ 				25000U
#define FS_PWM_MODULO				FS_CPUCLK_HZ/FS_PWM_FREQ_HZ

#define DELAY_12V_OFF				400U
#define DUTY_LIM_TIME_MS			1000U
#define DUTY_LIM_TIME_HZ			(1000/DUTY_LIM_TIME_MS)
#define DUTY_LIM_TIME_ISR_CNT		FS_FAST_LOOP_FREQ_HZ/DUTY_LIM_TIME_HZ
#define RELAY_FULL_DUTY				FS_PWM_MODULO
#define RELAY_REDUCED_DUTY			FS_PWM_MODULO*0.5

#define FS_ADC_ISR_HZ				1000U
#define MIRROR_OFF_TIME_MS			100U
#define MIRROR_OFF_TIME_HZ			(1000/MIRROR_OFF_TIME_MS)
#define MIRROR_OFF_TIME_ISR_CNT		FS_FAST_LOOP_FREQ_HZ/MIRROR_OFF_TIME_HZ

#define FS_V_BANDGAP_HI				1.1
#define FS_V_BANDGAP_LO				0.9
#define FS_V_ADC_SCALE 				3.3

#define FS_F16_BANDGAP_HI			FRAC16(FS_V_BANDGAP_HI/FS_V_ADC_SCALE)
#define FS_F16_BANDGAP_LO			FRAC16(FS_V_BANDGAP_LO/FS_V_ADC_SCALE)

#define FS_V_12V_OFF				3.0
#define FS_V_12V_SCALE				18.3
#define FS_V_12V_ON_HI				14.0
#define FS_V_12V_ON_LO				10.0

#define FS_F16_12V_OFF_HI			FRAC16(FS_V_12V_OFF/FS_V_12V_SCALE)
#define FS_F16_12V_ON_HI			FRAC16(FS_V_12V_ON_HI/FS_V_12V_SCALE)
#define FS_F16_12V_ON_LO			FRAC16(FS_V_12V_ON_LO/FS_V_12V_SCALE)

#define FS_V_VPH_HI					450.0
#define FS_V_VPH_LO					380.0

#define FS_V_VPH_SCALE				663.0
#define FS_F16_VPH_HI				FRAC16(FS_V_VPH_HI/FS_V_VPH_SCALE)
#define FS_F16_VPH_LO				FRAC16(FS_V_VPH_LO/FS_V_VPH_SCALE)

#define FS_A_IPH_SCALE				100.0
#define FS_A_IPH_HI					45.0
#define FS_F16_IPH_HI				FRAC16(FS_A_IPH_HI/FS_A_IPH_SCALE)

#define FS_F16_THD_HI				FRAC16(0.5)


#define FS_C_EXT_TEMP_SCALE			128.0
#define FS_C_EXT_TEMP_HI			80.0
#define FS_F16_EXT_TEMP_HI			FRAC16(FS_C_EXT_TEMP_HI/FS_C_EXT_TEMP_SCALE)

#define ENABLE_SIMULATION			1
#define ENABLE_RELAY_TEST 			1
#define FS_FAULT_OVERCURRENT_PH1	0x00000001
#define FS_FAULT_OVERCURRENT_PH2	0x00000002
#define FS_FAULT_OVERCURRENT_PH3	0x00000004
#define FS_FAULT_THD				0x00000008
#define FS_FAULT_OVERVOLTAGE_PH1	0x00000010
#define FS_FAULT_OVERVOLTAGE_PH2	0x00000020
#define FS_FAULT_OVERVOLTAGE_PH3	0x00000040
#define FS_FAULT_CMP				0x00000080
#define FS_FAULT_UNDERVOLTAGE_PH1	0x00000100
#define FS_FAULT_UNDERVOLTAGE_PH2	0x00000200
#define FS_FAULT_UNDERVOLTAGE_PH3	0x00000400
#define FS_FAULT_EMSTOP				0x00000800
#define FS_FAULT_TEMP				0x00001000
#define FS_FAULT_MIRROR				0x00002000
#define FS_FAULT_12V				0x00004000
#define FS_FAULT_CLASS_B			0x00008000
#define FS_FAULT_GFCI				0x00010000
#define FS_FAULT_TEMP_COM			0x00020000

#define FS_GLOBAL_FAULT				0xAAAAAAAA
#define FS_GLOBAL_NOFAULT			0x55555555


/* ADC0 DEFINES */
#define FS_ADC0_CH_B_12V_SE				0U
#define FS_ADC0_CH_A_IPH1_SE			5U
#define FS_ADC0_CH_A_IPH2_SE			6U
#define FS_ADC0_CH_A_IPH3_SE			4U
#define FS_ADC0_CH_A_IPH1_OPAMP_SE		1U
#define FS_ADC0_CH_B_IPH2_OPAMP_SE		1U
#define FS_ADC0_CH_A_IPH3_OPAMP_SE		2U
#define FS_ADC0_CH_B_IPH3_OPAMP_SE		2U
#define FS_ADC0_CH_A_VPH2_SE			16U
#define FS_ADC0_CH_A_VPH1_RLY_SE		17U
#define FS_ADC0_CH_A_VPH1_SE			19U
#define FS_ADC0_CH_B_VPH3_SE			4U
#define FS_ADC0_CH_A_PMCBG_SE			27U

/* ADC1 DEFINES */
#define FS_ADC1_CH_B_VPH3_SE			4U
#define FS_ADC1_CH_A_CP_SE				3U
#define FS_ADC1_CH_B_PP_SE				11U
#define FS_ADC1_CH_A_IPH1_SE			5U
#define FS_ADC1_CH_A_IPH2_SE			0U
#define FS_ADC1_CH_A_IPH3_SE			4U
#define FS_ADC1_CH_A_PMCBG_SE			27U

#define OPAMP_GAIN_BUF	0U
#define OPAMP_GAIN_1X	1U
#define OPAMP_GAIN_2X	2U
#define OPAMP_GAIN_4X	3U
#define OPAMP_GAIN_8X	4U
#define OPAMP_GAIN_16X	5U
#define OPAMP_GAIN_32X	6U
#define OPAMP_GAIN_64X	7U

#define  CMDL_CTYPE_SINGLE_ENDED_A		0b00	/* Single-Ended mode. Only A-side channel is converted.*/
#define  CMDL_CTYPE_SINGLE_ENDED_B 		0b01	/* Single-Ended mode. Only B-side channel is converted.*/
#define  CMDL_CTYPE_DIFFERENTIAL_AB  	0b10	/* Differential mode. A-B.*/
#define  CMDL_CTYPE_DUAL_SINGLE_AB 		0b11	/* Dual-Single-Ended mode. Both A-side and B-side channels are converted independently.*/

#define  CMDL_MODE_STANDARD				0b0		/* Standard resolution. Single-ended 12-bit conversion; differential 13-bit conversion with 2's complement output.*/
#define  CMDL_MODE_HIRES				0b1     /* High resolution. Single-ended 16-bit conversion; differential 16-bit conversion with 2's complement output.*/
#define  CMDL_MODE						CMDL_MODE_STANDARD

#define  CMDH_SAMPLETIME_3_5				0U
#define  CMDH_SAMPLETIME_5_5				1U
#define  CMDH_SAMPLETIME_7_5				2U
#define  CMDH_SAMPLETIME_11_5				3U
#define  CMDH_SAMPLETIME_19_5				4U
#define  CMDH_SAMPLETIME_35_5				5U
#define  CMDH_SAMPLETIME_67_5				6U
#define  CMDH_SAMPLETIME_131_5				7U

#define  CMDH_AVERAGE_1						0U
#define  CMDH_AVERAGE_2						1U
#define  CMDH_AVERAGE_4						2U
#define  CMDH_AVERAGE_8						3U
#define  CMDH_AVERAGE_16					4U
#define  CMDH_AVERAGE_32					5U
#define  CMDH_AVERAGE_64					6U
#define  CMDH_AVERAGE_128					7U

#define  ADC_FIFO_RESULTS				4U		/* Set expected number of results in FIFO */

#define  ACT_CMD1 		0U
#define  ACT_CMD2 		1U
#define  ACT_CMD3 		2U
#define  ACT_CMD4 		3U
#define  ACT_CMD5 		4U
#define  ACT_CMD6 		5U
#define  ACT_CMD7 		6U
#define  ACT_CMD8 		7U
#define  ACT_CMD9 		8U
#define  ACT_CMD10 		9U
#define  ACT_CMD11 		10U
#define  ACT_CMD12 		11U
#define  ACT_CMD13 		12U
#define  ACT_CMD14 		13U
#define  ACT_CMD15 		14U

#define  NEXT_CMD0 		0U
#define  NEXT_CMD1 		1U
#define  NEXT_CMD2 		2U
#define  NEXT_CMD3 		3U
#define  NEXT_CMD4 		4U
#define  NEXT_CMD5 		5U
#define  NEXT_CMD6 		6U
#define  NEXT_CMD7 		7U
#define  NEXT_CMD8 		8U
#define  NEXT_CMD9 		9U
#define  NEXT_CMD10 	10U
#define  NEXT_CMD11 	11U
#define  NEXT_CMD12 	12U
#define  NEXT_CMD13 	13U
#define  NEXT_CMD14 	14U
#define  NEXT_CMD15 	15U

#define	FS_START_SLOW_LOOP		CTIMER4->TCR |= CTIMER_TCR_CEN_MASK;

typedef enum
{
	APP_INIT =	0,
	APP_STOP,
	APP_CHARGE,
	APP_ERROR
} eFsAppState;

typedef struct
{
	uint32_t ui32V12Sense;
	uint32_t ui32Iph1SenseA;
	uint32_t ui32Iph2SenseA;
	uint32_t ui32Iph3SenseA;
	uint32_t ui32Iph1SenseB;
	uint32_t ui32Iph2SenseB;
	uint32_t ui32Iph3SenseB;
	uint32_t ui32Iph3SenseC;
	uint32_t ui32Vph2Sense;
	uint32_t ui32Vph1SenseRelay;
	uint32_t ui32Vph1Sense;
	uint32_t ui32Vph3Sense;
	uint32_t ui32Vbandgap;
} sAdc0RawResult;

typedef struct
{
	int16_t i16V12Sense;
	int16_t i16Iph1SenseA;
	int16_t i16Iph2SenseA;
	int16_t i16Iph3SenseA;
	int16_t i16Iph1SenseB;
	int16_t i16Iph2SenseB;
	int16_t i16Iph3SenseB;
	int16_t i16Iph3SenseC;
	int16_t i16Vph2Sense;
	int16_t i16Vph1SenseRelay;
	int16_t i16Vph1Sense;
	int16_t i16Vph3Sense;
	int16_t i16Vbandgap;
} sAdc0Result;


typedef struct
{
	uint32_t ui32Vph3SenseA;
	uint32_t ui32CpSense;
	uint32_t ui32PpSense;
	uint32_t ui32Iph1SenseA;
	uint32_t ui32Iph2SenseA;
	uint32_t ui32Iph3SenseA;
	uint32_t ui32Vbandgap;
} sAdc1RawResult;

typedef struct
{
	int16_t i16Vph3SenseA;
	uint16_t ui16CpSense;
	uint16_t ui16PpSense;
	int16_t i16Iph1SenseA;
	int16_t i16Iph2SenseA;
	int16_t i16Iph3SenseA;
	int16_t i16Vbandgap;
} sAdc1Result;


/**
 * @brief Initializes peripheral modules required for system operation.
 *
 * This function performs the initialization of various hardware peripherals
 * including PWM, ADCs, operational amplifiers, comparators, and frequency measurement.
 * It also updates the main flow state before and after the initialization sequence.
 *
 */
void FsPeriphInit(void);

/**
 * @brief Initializes the remaining peripheral modules required for system operation.
 *
 * This function completes the initialization of peripherals that were not initialized
 * during the earlier startup phase. Some peripherals, such as ITRC, may detect fault
 * injections from previous self-tests. In the case of ITRC, these faults can be
 * cleared by a power-on reset only.
 *
 */
void FsPeriphInitArt(void);


/**
 * @brief Executes uninterruptible core tests in the background.
 *
 * These tests run continuously in the background and are designed to be
 * uninterruptible to ensure the integrity of core system functions
 *
 */
void FsBackground(void);

/**
 * @brief Puts the system into a safe state in case of a fault.
 *
 * This function is called when a safety relevant fault is detected. It performs the following actions:
 * - Sets the global fault flag.
 * - Increments the fault counter.
 * - Turns off the load switch to prevent further damage.
 * - Turns off PWM if PWM clocked
 * - Disables all interrupts
 * - Optionally enters an infinite loop to halt the system if SAFE_STATE_LOOP_ENABLE is defined
 *
 * The function assumes that external pull-down resistors will ensure safe states for the relevant pins.
 *
 */
void FsSafeState(void);

/**
 * @brief Checks the global fault status and triggers safe state if a fault is detected.
 *
 * This function compares the global fault variable `ui32FsGlobalFault` against
 * the no-fault constant `FS_GLOBAL_NOFAULT`. If a fault is present (i.e., the value
 * differs from `FS_GLOBAL_NOFAULT`), it calls `FsSafeState()` to transition the system
 * into a safe state.
 */
void FsCheckGlobalFault(void);
/**
 * @brief Clearing of global fault
 */
void FsClearGlobalFault(void);
/**
 * @brief After reset init of main variables
 */
void FsVarInit(void);

int16_t GetTempCmd(void);
int16_t GetAppStateCmd(void);
int16_t GetFaultsCmd(void);
int16_t SetTemperature(uint16_t ui16ExtTemp);
int16_t SetChargeCmd(uint16_t chargeVal);
int16_t SetCurHiLimCmd(void);
int16_t SetVoltLoLimCmd(void);
int16_t SetVoltHiLimCmd(void);
int16_t SetCpPwmCmd(void);
void AppCP_StartPWM(void);
void AppCP_SetDutyCycle(uint16_t dutyCyclePercentMilli);
void AppCP_UpdateDutyCycle(uint16_t dutyCyclePercentMilli);
uint32_t AppPP_GetGPIOState(void);
uint16_t AppPP_GetADCVal(void);
void FsCPInit(void);

const uint32_t App_GetAppState();
void App_SetChargeBlocker(uint8_t charge_blocker);
void App_SetCharge(uint32_t isCharging);

/* This function cleans the existing error. if the error persist check that everything is ok */
void App_ClearFaults();

extern uint32_t ui32FsGlobalFault;
extern uint32_t ui32AppState;
extern uint32_t ui32MainFlowFi;

#endif /* FUSA_CONTROL_H_ */
