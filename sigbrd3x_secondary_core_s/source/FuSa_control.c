/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "FuSa_control.h"
#include "fsl_common.h"
#include "fsl_freqme.h"
#include "fsl_inputmux.h"
#include "fsl_lpadc.h"
#include "fsl_vref.h"
#include "fsl_spc.h"
#include "fsl_lpadc.h"
#include "fsl_itrc.h"
#include "fsl_erm.h"
#include "fsl_eim.h"
#include "fsl_gpio.h"
#include "fsl_lpi2c.h"
#include "fsl_pwm.h"
#include "ClassB_config.h"
#include "ClassB_selftests.h"
#include "mlib.h"
#include "cmsis_gcc.h"
#include "FuSa_program_flow.h"
#include "FuSa_primary.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void AppInit(void);
static void AppTransInitToStop(void);
static void AppStop(void);
static void AppTransStopToCharge(void);
static void AppTransStopToError(void);
static void AppCharge(void);
static void AppTransChargeToInit(void);
static void AppTransChargeToError(void);
static void AppError(void);
static void AppCP_PWMInit(uint8_t dutyCyclePercent);

static tPointerFcn AppStateMachine[] = {AppInit,AppStop,AppCharge,AppError};

static void FsAdc0Init(void);
static void FsAdc1Init(void);
static void FsOpampInit(void);
static void FsCmpInit(void);
static void FsPwmInit(void);
static void FsCrcInit(void);
static void FsFreqmeInit(void);
static void FsIntmInit(void);
static void FsCtim4Init(void);
static void FsItrcInit(void);
static void FsErmInit(void);
static void FsEftInit(void);
static void FsInputmuxInit(void);

//static void FsCPInit(void);
static void FsPPInit(void);

/*******************************************************************************
 * Variables
 ******************************************************************************/
/* FuSa variables */
uint32_t ui32FsGlobalFault		VAR_BSS_LOC;
uint32_t ui32FsFailCnt			VAR_BSS_LOC;
uint32_t ui32CurrPhaseA			VAR_BSS_LOC;
uint32_t ui32AppState			VAR_BSS_LOC;
sAdc0RawResult sAdc0raw			VAR_BSS_LOC;
sAdc0Result	sAdc0res			VAR_BSS_LOC;
sAdc1RawResult sAdc1raw			VAR_BSS_LOC;
sAdc1Result	sAdc1res			VAR_BSS_LOC;
uint32_t ui32FsPortEft			VAR_BSS_LOC;
uint32_t ui32FastLoopNodeCnt	VAR_BSS_LOC;
uint32_t ui32FastLoopFlowFault	VAR_BSS_LOC;
uint32_t ui32FastLoopFlowG		VAR_BSS_LOC;
uint32_t ui32SlowLoopNodeCnt	VAR_BSS_LOC;
uint32_t ui32SlowLoopFlowFault	VAR_BSS_LOC;
uint32_t ui32SlowLoopFlowG		VAR_BSS_LOC;
uint32_t ui32SlFlowFi			VAR_BSS_LOC;
uint32_t ui32FlFlowFi			VAR_BSS_LOC;
uint16_t ui16RelayDuty			VAR_BSS_LOC;
uint32_t ui32EmstopStateLatch	VAR_BSS_LOC;
uint32_t ui32GfciStateLatch		VAR_BSS_LOC;
uint32_t ui32RlyMirrorState		VAR_BSS_LOC;
uint32_t ui32Delay12VCnt		VAR_BSS_LOC;
uint32_t ui32SetCharge			VAR_BSS_LOC;
uint8_t ui8SetChargeBlocker     VAR_BSS_LOC;
uint8_t ui8AppClearFaults       VAR_BSS_LOC;
uint32_t ui32FsAppFaults    	VAR_BSS_LOC;
int16_t i16CurrThd				VAR_BSS_LOC;
int16_t i16ExtTemp			    VAR_BSS_LOC;
uint32_t ppValRead			    VAR_BSS_LOC;
uint32_t ui32LoadSwLoopback     VAR_BSS_LOC;
/* For debug only variables */

uint32_t ui32RelayOnDelay;
uint32_t ui32MirrorOffDelay;
uint32_t ui32DutyLimCnt;
uint32_t ui32SystickCnt;
uint32_t ui32Ctimer4Cnt;
uint32_t ui32AdcCnt;
uint32_t ui32ItrcStat0;
uint32_t ui32ItrcStat1;

uint32_t ui32ItrcEvent;
uint32_t ui32Fcount0;
uint32_t ui32Fcount1;
uint32_t ui32VrefUtrim;
uint32_t ui32Utrim;
uint32_t ui32SysResetReq;
uint32_t ui32InitDone;
/* Functional variables */
uint32_t ui32RefFreq;
uint32_t ui32EmstopState;
uint32_t ui32GfciState;

uint32_t ui32PwmFault0State;
uint32_t ui32PwmFault1State;
uint32_t ui32PwmFaultTest;
uint32_t ui32PwmOutState;
uint32_t ui32SetLoad;
uint32_t ui32PwmMask;
uint32_t ui32PwmDuty;

/*******************************************************************************
 * Code
 ******************************************************************************/
void FsCheckGlobalFault(void)
{
	/* If any value except FALSE */
	if(FS_GLOBAL_NOFAULT != ui32FsGlobalFault)
	{
		FsSafeState();
	}
}

void FsClearGlobalFault(void)
{
	ui32FsGlobalFault = FS_GLOBAL_NOFAULT;
}

void FsVarInit(void)
{
    /* Set default state */
    ui32AppState = APP_INIT;
    /* Set fault injection mode */
    ui32MainFlowFi = 1U;
    ui32FlFlowFi = 1U;
    ui32SlFlowFi = 1U;
}

void FsSafeState(void)
{
	ui32FsGlobalFault = FS_GLOBAL_FAULT;
	ui32FsFailCnt++;

	/* Shutdown load switch or set to input mode and let the safe state on external pull down */
	FS_LOAD_SW_OFF;
	/* Set PWM pin to input and let the safe state on external pull down */

	/* Safe state endless loop */
#if SAFE_STATE_LOOP_ENABLE
    uint32_t ui32PrimaskReg;
    ui32PrimaskReg = DisableGlobalIRQ();
	while(1)
	{

	}
#endif

}

void FsPeriphInit(void)
{
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_4);
	FsEftInit();
	FsPwmInit();
	FsAdc0Init();
	FsAdc1Init();
	FsOpampInit();
	FsCmpInit();
    FsCPInit();
    FsFreqmeInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_5);
}

/*!
 * @brief   Peripheral initialization after reset tests
 *
 * @param   None
 *
 * @return  None
 */
void FsPeriphInitArt(void)
{
	FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_31);
    FsCtim4Init();
    FsItrcInit();
    FsIntmInit();
    FsErmInit();
    FsFlowMainUpdate(&ui32MainFlowG, NODE_MAIN_32);
}

/*!
 * @brief   ADC0 initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsAdc0Init(void)
{
	ADC_Type *ADCBase = (ADC_Type *)ADC0;

	vref_config_t vrefConfig;

    /* enable VREF */
    SPC_EnableActiveModeAnalogModules(SPC0, kSPC_controlAllModules);
    SPC0->ACTIVE_CFG &= ~SPC_ACTIVE_CFG_BGMODE_MASK;
    SPC0->ACTIVE_CFG |= SPC_ACTIVE_CFG_BGMODE(2U);
    // Enable VREF clock
    CLOCK_EnableClock(kCLOCK_Vref);

#if 0
    // Trim 1.0 V to 1.625 V
    VREF0->UTRIM = 0x06U;  			// Coarse tune to 1.6 V
    VREF0->UTRIM |= (0x3FU << 8U) ; //Fine tune to 1.625 V

    VREF0->CSR = VREF_CSR_BUF21EN_MASK      |
                 VREF_CSR_LPBG_BUF_EN_MASK  |
                 VREF_CSR_CHOPEN_MASK       |
                 VREF_CSR_ICOMPEN_MASK      |
                 VREF_CSR_HI_PWR_LV_MASK    |
                 VREF_CSR_REGEN_MASK        |
                 VREF_CSR_LPBGEN_MASK       |
                 VREF_CSR_HCBGEN_MASK;
#endif

    lpadc_config_t lpadcConfig;

    // Init the lpadcConfig struct
    LPADC_GetDefaultConfig(&lpadcConfig);
    lpadcConfig.enableAnalogPreliminary = true;
    lpadcConfig.referenceVoltageSource = kLPADC_ReferenceVoltageAlt3;
    lpadcConfig.conversionAverageMode = kLPADC_ConversionAverage1;

    LPADC_Init(ADC0, &lpadcConfig);

    LPADC_DoOffsetCalibration(ADC0);
    LPADC_DoAutoCalibration(ADC0);


    ADCBase->CMD[ACT_CMD1].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_B_12V_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD1].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD2);

    ADCBase->CMD[ACT_CMD2].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_IPH1_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD2].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD3);

    ADCBase->CMD[ACT_CMD3].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_IPH2_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD3].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD4);

    ADCBase->CMD[ACT_CMD4].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_IPH3_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD4].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD5);

    ADCBase->CMD[ACT_CMD5].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_IPH1_OPAMP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD5].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD6);


    ADCBase->CMD[ACT_CMD6].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_B_IPH2_OPAMP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD6].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD7);

    ADCBase->CMD[ACT_CMD7].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_IPH3_OPAMP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD7].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD8);

    ADCBase->CMD[ACT_CMD8].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_B_IPH3_OPAMP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD8].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD9);

    ADCBase->CMD[ACT_CMD9].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_VPH2_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD9].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD10);

    ADCBase->CMD[ACT_CMD10].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_VPH1_RLY_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD10].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD11);

    ADCBase->CMD[ACT_CMD11].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_VPH1_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD11].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD12);

    ADCBase->CMD[ACT_CMD12].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_B_VPH3_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD12].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD13);

    ADCBase->CMD[ACT_CMD13].CMDL = ADC_CMDL_ADCH(FS_ADC0_CH_A_PMCBG_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD13].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD0);

	/* TCTRL - Trigger Control Register */
	ADCBase->TCTRL[0] = ADC_TCTRL_TCMD(1U)      |  		/*! TCMD - Trigger Command Select
			                                           	 *  0b0000..Not a valid selection from the command buffer. Trigger event is ignored.
			                                             *  0b0001..CMD1
			                                             *  0b0010-0b1110..Corresponding CMD is executed
			                                             *  0b1111..CMD15
			                                             */
						ADC_TCTRL_TDLY(0U)      |     	/*! TDLY - Trigger Delay Select */
						ADC_TCTRL_RSYNC(0U)		|		/*! RSYNC - Trigger Resync
						                                 *  0b0..Disable
						                                 *  0b1..Enable
						                                 */
						ADC_TCTRL_TPRI(0U)		|		/*! TPRI - Trigger Priority Setting
						                                 *  0b00..Highest priority, Level 1
						                                 *  0b01-0b10..Set to corresponding priority level.
						                                 *  0b11..Lowest priority, Level 4
						                                 */
						ADC_TCTRL_FIFO_SEL_B(1U)|		/*! FIFO_SEL_B - SAR Result Destination for Channel B
														 *  0b0..FIFO 0
														 *  0b1..FIFO 1
						 							     */
						ADC_TCTRL_FIFO_SEL_A(0U)|		/*! FIFO_SEL_A - SAR Result Destination for Channel A
						                                 *  0b0..FIFO 0
						                                 *  0b1..FIFO 1
						                                 */
						ADC_TCTRL_HTEN(1U);    			/*! HTEN - Trigger Enable
													     *  0b0..Disabled
													     *  0b1..Enabled
													     */

	/* Set watermark for FIFO0 */
	ADCBase->FCTRL[0] |= ADC_FCTRL_FWMARK(FS_ADC0_FIFOA_EXP-1);
	/* Enable FIFO0 watermark interrupt */
	ADCBase->IE |= ADC_IE_FWMIE0(1);
	NVIC_SetPriority(ADC0_IRQn, 1U);
	NVIC_EnableIRQ(ADC0_IRQn);

}

/*!
 * @brief   ADC1 initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsAdc1Init(void)
{
	ADC_Type *ADCBase = (ADC_Type *)ADC1;
	vref_config_t vrefConfig;


    lpadc_config_t lpadcConfig;

    // Init the lpadcConfig struct
    LPADC_GetDefaultConfig(&lpadcConfig);
    lpadcConfig.enableAnalogPreliminary = true;
    lpadcConfig.referenceVoltageSource = kLPADC_ReferenceVoltageAlt3;
    lpadcConfig.conversionAverageMode = kLPADC_ConversionAverage1;

    LPADC_Init(ADC1, &lpadcConfig);

    LPADC_DoOffsetCalibration(ADC1);
    LPADC_DoAutoCalibration(ADC1);

    ADCBase->CMD[ACT_CMD1].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_B_VPH3_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD1].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD2);

    ADCBase->CMD[ACT_CMD2].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_A_CP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_HIRES)
    							| ADC_CMDL_ALTB_ADCH(0)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD2].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD3);

    ADCBase->CMD[ACT_CMD3].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_B_PP_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_B)
    							| ADC_CMDL_MODE(CMDL_MODE_HIRES)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD3].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD4);

    ADCBase->CMD[ACT_CMD4].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_A_IPH1_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD4].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD5);

    ADCBase->CMD[ACT_CMD5].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_A_IPH2_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD5].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD6);

    ADCBase->CMD[ACT_CMD6].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_A_IPH3_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD6].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD7);

    ADCBase->CMD[ACT_CMD7].CMDL = ADC_CMDL_ADCH(FS_ADC1_CH_A_PMCBG_SE)
    	                        | ADC_CMDL_CTYPE(CMDL_CTYPE_SINGLE_ENDED_A)
    							| ADC_CMDL_MODE(CMDL_MODE_STANDARD)
    							| ADC_CMDL_ALTB_ADCH(0U)
    							| ADC_CMDL_ALTBEN(0);
    ADCBase->CMD[ACT_CMD7].CMDH = ADC_CMDH_CMPEN(0)
    			        		| ADC_CMDH_WAIT_TRIG(0)
								| ADC_CMDH_LWI(0)
								| ADC_CMDH_STS(CMDH_SAMPLETIME_7_5)
								| ADC_CMDH_AVGS(CMDH_AVERAGE_1)
								| ADC_CMDH_LOOP(0)
								| ADC_CMDH_NEXT(NEXT_CMD0);

	/* TCTRL - Trigger Control Register */
	ADCBase->TCTRL[0] = ADC_TCTRL_TCMD(1U)      |  		/*! TCMD - Trigger Command Select
			                                           	 *  0b0000..Not a valid selection from the command buffer. Trigger event is ignored.
			                                             *  0b0001..CMD1
			                                             *  0b0010-0b1110..Corresponding CMD is executed
			                                             *  0b1111..CMD15
			                                             */
						ADC_TCTRL_TDLY(0U)      |     	/*! TDLY - Trigger Delay Select */
						ADC_TCTRL_RSYNC(0U)		|		/*! RSYNC - Trigger Resync
						                                 *  0b0..Disable
						                                 *  0b1..Enable
						                                 */
						ADC_TCTRL_TPRI(0U)		|		/*! TPRI - Trigger Priority Setting
						                                 *  0b00..Highest priority, Level 1
						                                 *  0b01-0b10..Set to corresponding priority level.
						                                 *  0b11..Lowest priority, Level 4
						                                 */
						ADC_TCTRL_FIFO_SEL_B(1U)|		/*! FIFO_SEL_B - SAR Result Destination for Channel B
														 *  0b0..FIFO 0
														 *  0b1..FIFO 1
						 							     */
						ADC_TCTRL_FIFO_SEL_A(0U)|		/*! FIFO_SEL_A - SAR Result Destination for Channel A
						                                 *  0b0..FIFO 0
						                                 *  0b1..FIFO 1
						                                 */
						ADC_TCTRL_HTEN(1U);    			/*! HTEN - Trigger Enable
													     *  0b0..Disabled
													     *  0b1..Enabled
													     */

}

/*!
 * @brief   Opamps initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsOpampInit(void)
{
	// Turn on the OPAMP clock
	CLOCK_EnableClock(kCLOCK_Opamp0);
	CLOCK_EnableClock(kCLOCK_Opamp1);
	CLOCK_EnableClock(kCLOCK_Opamp2);

	// Configure and turn on the OPAMP
	OPAMP0->OPAMP_CTR =
			OPAMP_OPAMP_CTR_NGAIN(OPAMP_GAIN_1X)  |   /* Set gain */
			OPAMP_OPAMP_CTR_PGAIN(OPAMP_GAIN_1X)  |   /* Set gain */
			OPAMP_OPAMP_CTR_ADCSW1(1U)    |   /* Connect OPAMP output to ADC */
			OPAMP_OPAMP_CTR_ADCSW2(1U)    |   /* Connect OPAMP offset voltage to ADC */
			OPAMP_OPAMP_CTR_OUTSW(1U)     |   /* Enable the output switch */
			OPAMP_OPAMP_CTR_BUFEN(1U)     |   /* Enable reference buffer */
			OPAMP_OPAMP_CTR_PREF(3U)      |   /* Vref */
			OPAMP_OPAMP_CTR_EN(1U);           /* Enable the opamp */;

	// Configure and turn on the OPAMP
	OPAMP1->OPAMP_CTR =
			OPAMP_OPAMP_CTR_NGAIN(OPAMP_GAIN_1X)  |	  /* Set gain */
			OPAMP_OPAMP_CTR_PGAIN(OPAMP_GAIN_1X)  |   /* Set 16x gain */
			OPAMP_OPAMP_CTR_ADCSW1(1U)    |   /* Connect OPAMP output to ADC */
			OPAMP_OPAMP_CTR_ADCSW2(1U)    |   /* Connect OPAMP offset voltage to ADC */
			OPAMP_OPAMP_CTR_OUTSW(1U)     |   /* Enable the output switch */
			OPAMP_OPAMP_CTR_BUFEN(1U)     |   /* Enable reference buffer */
			OPAMP_OPAMP_CTR_PREF(3U)      |   /* Vref */
			OPAMP_OPAMP_CTR_EN(1U);           /* Enable the opamp */;

	// Configure and turn on the OPAMP
	OPAMP2->OPAMP_CTR =
			OPAMP_OPAMP_CTR_NGAIN(OPAMP_GAIN_1X)  |	  /* Set gain */
			OPAMP_OPAMP_CTR_PGAIN(OPAMP_GAIN_1X)  |   /* Set gain */
			OPAMP_OPAMP_CTR_ADCSW1(1U)    |   /* Connect OPAMP output to ADC */
			OPAMP_OPAMP_CTR_ADCSW2(1U)    |   /* Connect OPAMP offset voltage to ADC */
			OPAMP_OPAMP_CTR_OUTSW(1U)     |   /* Enable the output switch */
			OPAMP_OPAMP_CTR_BUFEN(1U)     |   /* Enable reference buffer */
			OPAMP_OPAMP_CTR_PREF(3U)      |   /* Vref */
			OPAMP_OPAMP_CTR_EN(1U);           /* Enable the opamp */;
}

/*!
 * @brief   Comparators initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsCmpInit(void)
{
	/* CMP1 is enabled by default */
	CLOCK_EnableClock(kCLOCK_Cmp2);

	CMP1->CCR0 = LPCMP_CCR0_CMP_EN(0);       /*! CMP_EN - Comparator Enable
				                              *  0b0..Disable (The analog logic remains off and consumes no power.)
					                             *  0b1..Enable
					                             */

	CMP1->CCR1 = LPCMP_CCR1_FILT_PER(0U) |	/*! FILT_PER - Filter Sample Period */
				 LPCMP_CCR1_FILT_CNT(0U) |	/*! FILT_CNT - Filter Sample Count
				                             *  0b000..Filter is bypassed: COUT = COUTA
				                             *  0b001..1 consecutive sample (Comparator output is simply sampled.)
				                             *  0b010..2 consecutive samples
				                             *  0b011..3 consecutive samples
				                             *  0b100..4 consecutive samples
				                             *  0b101..5 consecutive samples
				                             *  0b110..6 consecutive samples
				                             *  0b111..7 consecutive samples
				                             */
				 LPCMP_CCR1_EVT_SEL(0U)  |	/*! EVT_SEL - COUT Event Select
				                              *  0b00..Rising edge
				                              *  0b01..Falling edge
				                              *  0b1x..Both edges
				                              */
				 LPCMP_CCR1_WINDOW_CLS(0U) | /*! WINDOW_CLS - COUT Event Window Close
				                              *  0b0..COUT event cannot close the window
				                              *  0b1..COUT event can close the window
				                              */
				 LPCMP_CCR1_WINDOW_INV(0U) | /*! WINDOW_INV - WINDOW/SAMPLE Signal Invert
				                              *  0b0..Do not invert
				                              *  0b1..Invert
				                              */
				 LPCMP_CCR1_COUTA_OW(0U) |   /*! COUTA_OW - COUTA Output Level for Closed Window
				                              *  0b0..COUTA is 0
				                              *  0b1..COUTA is 1
				                              */
				 LPCMP_CCR1_COUTA_OWEN(0U) | /*! COUTA_OWEN - COUTA_OW Enable
				                              *  0b0..COUTA holds the last sampled value
				                              *  0b1..COUTA is defined by the COUTA_OW bit
				                              */
				 LPCMP_CCR1_COUT_PEN(0U) |   /*! COUT_PEN - Comparator Output Pin Enable
				                              *  0b0..Not available
				                              *  0b1..Available
				                              */
				 LPCMP_CCR1_COUT_SEL(0U) |   /*! COUT_SEL - Comparator Output Select
				                              *  0b0..Use COUT (filtered)
				                              *  0b1..Use COUTA (unfiltered)
				                              */
				 LPCMP_CCR1_COUT_INV(0U) |   /*! COUT_INV - Comparator Invert
				                              *  0b0..Do not invert
				                              *  0b1..Invert
				                              */
				 LPCMP_CCR1_DMA_EN(0U)   |   /*! DMA_EN - DMA Enable
				                              *  0b0..Disable
				                              *  0b1..Enable
				                              */
				 LPCMP_CCR1_SAMPLE_EN(0U)|   /*! SAMPLE_EN - Sampling Enable
				                              *  0b0..Disable
				                              *  0b1..Enable
				                              */
				 LPCMP_CCR1_WINDOW_EN(0U);   /*! WINDOW_EN - Windowing Enable
				                             *  0b0..Disable
				                             *  0b1..Enable
				                             */

	CMP1->CCR2  = LPCMP_CCR2_MSEL(7U)    |	/*! MSEL - Minus Input MUX Select
				                              *  0b000..Input 0m
				                              *  0b001..Input 1m
				                              *  0b010..Input 2m
				                              *  0b011..Input 3m
				                              *  0b100..Input 4m
				                              *  0b101..Input 5m
				                              *  0b110..Reserved
				                              *  0b111..Internal DAC output
				                              */
				  LPCMP_CCR2_PSEL(3U)    |	/*! PSEL - Plus Input MUX Select
				                              *  0b000..Input 0p
				                              *  0b001..Input 1p
				                              *  0b010..Input 2p
				                              *  0b011..Input 3p
				                              *  0b100..Input 4p
				                              *  0b101..Input 5p
				                              *  0b110..Reserved
				                              *  0b111..Internal DAC output
				                              */
				  LPCMP_CCR2_HYSTCTR(0U) |	/*! HYSTCTR - Comparator Hysteresis Control
				                              *  0b00..Level 0
				                              *  0b01..Level 1
				                              *  0b10..Level 2
				                              *  0b11..Level 3
				                              */

				  LPCMP_CCR2_CMP_NPMD(0U)| /*! CMP_NPMD - CMP Nano Power Mode Select
				                              *  0b0..Disable (Mode is determined by CMP_HPMD.)
				                              *  0b1..Enable
				                              */
				  LPCMP_CCR2_CMP_HPMD(1U);	/*! CMP_HPMD - CMP High Power Mode Select
				                              *  0b0..Low power(speed) comparison mode
				 	                          *  0b1..High power(speed) comparison mode
				 	                          */


	CMP1->DCR = LPCMP_DCR_DAC_DATA(0) |   /* CMP current threshold 7.5A. */

				LPCMP_DCR_VRSEL(0U)	  |   /*! VRSEL - DAC Reference High Voltage Source Select
				                           *  0b0..vrefh0
				                           *  0b1..vrefh1
				                           */
			    LPCMP_DCR_DAC_HPMD(1) |   /*! DAC_HPMD - DAC High Power Mode Select
			                               *  0b0..Disable
			                               *  0b1..Enable
			                               */
			    LPCMP_DCR_DAC_EN(1);      /*! DAC_EN - DAC Enable
			                               *  0b0..Disable
			                               *  0b1..Enable
										   */

	CMP2->CCR0 = LPCMP_CCR0_CMP_EN(0);    /*! CMP_EN - Comparator Enable
				                           *  0b0..Disable (The analog logic remains off and consumes no power.)
					                       *  0b1..Enable
					                       */

	CMP2->CCR1 = LPCMP_CCR1_FILT_PER(0U) |	/*! FILT_PER - Filter Sample Period */
				 LPCMP_CCR1_FILT_CNT(0U) |	/*! FILT_CNT - Filter Sample Count
				                             *  0b000..Filter is bypassed: COUT = COUTA
				                             *  0b001..1 consecutive sample (Comparator output is simply sampled.)
				                             *  0b010..2 consecutive samples
				                             *  0b011..3 consecutive samples
				                             *  0b100..4 consecutive samples
				                             *  0b101..5 consecutive samples
				                             *  0b110..6 consecutive samples
				                             *  0b111..7 consecutive samples
				                             */
				 LPCMP_CCR1_EVT_SEL(0U)  |	/*! EVT_SEL - COUT Event Select
				                              *  0b00..Rising edge
				                              *  0b01..Falling edge
				                              *  0b1x..Both edges
				                              */
				 LPCMP_CCR1_WINDOW_CLS(0U) | /*! WINDOW_CLS - COUT Event Window Close
				                              *  0b0..COUT event cannot close the window
				                              *  0b1..COUT event can close the window
				                              */
				 LPCMP_CCR1_WINDOW_INV(0U) | /*! WINDOW_INV - WINDOW/SAMPLE Signal Invert
				                              *  0b0..Do not invert
				                              *  0b1..Invert
				                              */
				 LPCMP_CCR1_COUTA_OW(0U) |   /*! COUTA_OW - COUTA Output Level for Closed Window
				                              *  0b0..COUTA is 0
				                              *  0b1..COUTA is 1
				                              */
				 LPCMP_CCR1_COUTA_OWEN(0U) | /*! COUTA_OWEN - COUTA_OW Enable
				                              *  0b0..COUTA holds the last sampled value
				                              *  0b1..COUTA is defined by the COUTA_OW bit
				                              */
				 LPCMP_CCR1_COUT_PEN(0U) |   /*! COUT_PEN - Comparator Output Pin Enable
				                              *  0b0..Not available
				                              *  0b1..Available
				                              */
				 LPCMP_CCR1_COUT_SEL(0U) |   /*! COUT_SEL - Comparator Output Select
				                              *  0b0..Use COUT (filtered)
				                              *  0b1..Use COUTA (unfiltered)
				                              */
				 LPCMP_CCR1_COUT_INV(0U) |   /*! COUT_INV - Comparator Invert
				                              *  0b0..Do not invert
				                              *  0b1..Invert
				                              */
				 LPCMP_CCR1_DMA_EN(0U)   |   /*! DMA_EN - DMA Enable
				                              *  0b0..Disable
				                              *  0b1..Enable
				                              */
				 LPCMP_CCR1_SAMPLE_EN(0U)|   /*! SAMPLE_EN - Sampling Enable
				                              *  0b0..Disable
				                              *  0b1..Enable
				                              */
				 LPCMP_CCR1_WINDOW_EN(0U);   /*! WINDOW_EN - Windowing Enable
				                             *  0b0..Disable
				                             *  0b1..Enable
				                             */

	CMP2->CCR2  = LPCMP_CCR2_MSEL(7U)    |	/*! MSEL - Minus Input MUX Select
				                              *  0b000..Input 0m
				                              *  0b001..Input 1m
				                              *  0b010..Input 2m
				                              *  0b011..Input 3m
				                              *  0b100..Input 4m
				                              *  0b101..Input 5m
				                              *  0b110..Reserved
				                              *  0b111..Internal DAC output
				                              */
				  LPCMP_CCR2_PSEL(3U)    |	/*! PSEL - Plus Input MUX Select
				                              *  0b000..Input 0p
				                              *  0b001..Input 1p
				                              *  0b010..Input 2p
				                              *  0b011..Input 3p
				                              *  0b100..Input 4p
				                              *  0b101..Input 5p
				                              *  0b110..Reserved
				                              *  0b111..Internal DAC output
				                              */
				  LPCMP_CCR2_HYSTCTR(0U) |	/*! HYSTCTR - Comparator Hysteresis Control
				                              *  0b00..Level 0
				                              *  0b01..Level 1
				                              *  0b10..Level 2
				                              *  0b11..Level 3
				                              */

				  LPCMP_CCR2_CMP_NPMD(0U)| /*! CMP_NPMD - CMP Nano Power Mode Select
				                              *  0b0..Disable (Mode is determined by CMP_HPMD.)
				                              *  0b1..Enable
				                              */
				  LPCMP_CCR2_CMP_HPMD(1U);	/*! CMP_HPMD - CMP High Power Mode Select
				                              *  0b0..Low power(speed) comparison mode
				 	                          *  0b1..High power(speed) comparison mode
				 	                          */


	CMP2->DCR = LPCMP_DCR_DAC_DATA(0) |   /* CMP current threshold 7.5A. */

				LPCMP_DCR_VRSEL(0U)	  |   /*! VRSEL - DAC Reference High Voltage Source Select
				                           *  0b0..vrefh0
				                           *  0b1..vrefh1
				                           */
			    LPCMP_DCR_DAC_HPMD(1) |   /*! DAC_HPMD - DAC High Power Mode Select
			                               *  0b0..Disable
			                               *  0b1..Enable
			                               */
			    LPCMP_DCR_DAC_EN(1);      /*! DAC_EN - DAC Enable
			                               *  0b0..Disable
			                               *  0b1..Enable
			                               */

	/* CMP enable */
	CMP1->CCR0 |= LPCMP_CCR0_CMP_EN(1U);
	CMP2->CCR0 |= LPCMP_CCR0_CMP_EN(1U);

}

/*!
 * @brief   eFlexPWM initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsPwmInit(void)
{
	ui16RelayDuty = FS_PWM_MODULO/2;
	CLOCK_EnableClock(kCLOCK_Pwm1);
	RESET_ReleasePeripheralReset(kPWM1_RST_SHIFT_RSTn);

	PWM_Type *PWMBase = (PWM_Type *)PWM1;

	/* Enable clock to submodules */
	SYSCON->PWM1SUBCTL = (SYSCON_PWM1SUBCTL_CLK0_EN_MASK | SYSCON_PWM1SUBCTL_CLK1_EN_MASK | SYSCON_PWM1SUBCTL_CLK2_EN_MASK | SYSCON_PWM1SUBCTL_CLK3_EN_MASK);

	/* Value register initial values, duty cycle 50% */
	PWMBase->SM[0].INIT = PWM_INIT_INIT(0);
	PWMBase->SM[1].INIT = PWM_INIT_INIT(0);
	PWMBase->SM[2].INIT = PWM_INIT_INIT(0);
	PWMBase->SM[3].INIT = PWM_INIT_INIT(0);

	PWMBase->SM[0].VAL1 = PWM_VAL1_VAL1(FS_PWM_MODULO);
	PWMBase->SM[1].VAL1 = PWM_VAL1_VAL1(FS_PWM_MODULO);
	PWMBase->SM[2].VAL1 = PWM_VAL1_VAL1(FS_PWM_MODULO);
	PWMBase->SM[3].VAL1 = PWM_VAL1_VAL1(FS_PWM_MODULO);

	PWMBase->SM[0].VAL2 = 0;
	PWMBase->SM[1].VAL2 = 0;
	PWMBase->SM[2].VAL2 = 0;
	PWMBase->SM[3].VAL2 = 0;

	PWMBase->SM[0].VAL3 = FS_PWM_MODULO/2;
	PWMBase->SM[1].VAL3 = FS_PWM_MODULO/2;
	PWMBase->SM[2].VAL3 = FS_PWM_MODULO/2;
	PWMBase->SM[3].VAL3 = FS_PWM_MODULO/2;

	PWMBase->SM[3].VAL4 = 0;
	PWMBase->SM[3].VAL5 =  FS_PWM_MODULO/2;
	/* PWM0 module 0 trigger on VAL4 enabled for ADC synchronization */
	PWMBase->SM[0].VAL4   = PWM_VAL4_VAL4(0);
	//PWMBase->SM[0].TCTRL |= PWM_TCTRL_OUT_TRIG_EN(0b010000);

	PWMBase->SM[3].CTRL2 |= PWM_CTRL2_INDEP_MASK;

	/* Full cycle reload */
	PWMBase->SM[0].CTRL = PWM_CTRL_DBLEN(0)  	/*! DBLEN - Double Switching Enable
												 *  0b0..Double switching disabled.
												 *  0b1..Double switching enabled.
												 */
						| PWM_CTRL_DBLX(0)  	/*! DBLX - PWMX Double Switching Enable
												 *  0b0..PWMX double pulse disabled.
												 *  0b1..PWMX double pulse enabled.
												 */
						| PWM_CTRL_LDMOD(0)  	/*! LDMOD - Load Mode Select
												 *  0b0..Buffered registers of this submodule are loaded and take effect at the next PWM reload if MCTRL[LDOK] is set.
												 *  0b1..Buffered registers of this submodule are loaded and take effect immediately upon MCTRL[LDOK] being set.
												 *       In this case it is not necessary to set CTRL[FULL] or CTRL[HALF].
												 */
						| PWM_CTRL_SPLIT(0)  	/*! SPLIT - Split the DBLPWM signal to PWMA and PWMB
												 *  0b0..DBLPWM is not split. PWMA and PWMB each have double pulses.
												 *  0b1..DBLPWM is split to PWMA and PWMB.
												 */
						| PWM_CTRL_PRSC(0) 		/*  PRSC - Prescaler
												 *  0b000..Prescaler 1
												 *  0b001..Prescaler 2
												 *  0b010..Prescaler 4
												 *  0b011..Prescaler 8
												 *  0b100..Prescaler 16
												 *  0b101..Prescaler 32
												 *  0b110..Prescaler 64
												 *  0b111..Prescaler 128
												 */
						| PWM_CTRL_COMPMODE(0)	/*! COMPMODE - Compare Mode
												 *  0b0..The VAL* registers and the PWM counter are compared using an "equal to" method. This means that PWM edges
												 *       are only produced when the counter is equal to one of the VAL* register values. This implies that a PWMA
												 *       output that is high at the end of a period will maintain this state until a match with VAL3 clears the
												 *       output in the following period.
												 *  0b1..The VAL* registers and the PWM counter are compared using an "equal to or greater than" method. This
												 *       means that PWM edges are produced when the counter is equal to or greater than one of the VAL* register
												 *       values. This implies that a PWMA output that is high at the end of a period could go low at the start of the
												 *       next period if the starting counter value is greater than (but not necessarily equal to) the new VAL3 value.
												 */
						| PWM_CTRL_FULL(1)		/*! FULL - Full Cycle Reload
												 *  0b0..Full-cycle reloads disabled.
												 *  0b1..Full-cycle reloads enabled.
												 */
						| PWM_CTRL_HALF(0)		/*! HALF - Half Cycle Reload
												 *  0b0..Half-cycle reloads disabled.
												 *  0b1..Half-cycle reloads enabled.
												 */
						| PWM_CTRL_LDFQ(0);		/*! LDFQ - Load Frequency
												 *  0b0000..Every PWM opportunity
												 *  0b0001..Every 2 PWM opportunities
												 *  0b0010..Every 3 PWM opportunities
												 *  0b0011..Every 4 PWM opportunities
												 *  0b0100..Every 5 PWM opportunities
												 *  0b0101..Every 6 PWM opportunities
												 *  0b0110..Every 7 PWM opportunities
												 *  0b0111..Every 8 PWM opportunities
												 *  0b1000..Every 9 PWM opportunities
												 *  0b1001..Every 10 PWM opportunities
												 *  0b1010..Every 11 PWM opportunities
												 *  0b1011..Every 12 PWM opportunities
												 *  0b1100..Every 13 PWM opportunities
												 *  0b1101..Every 14 PWM opportunities
												 *  0b1110..Every 15 PWM opportunities
												 *  0b1111..Every 16 PWM opportunities
												 */

	/* Full cycle reload */
	PWMBase->SM[1].CTRL = PWM_CTRL_DBLEN(0)  	/*! DBLEN - Double Switching Enable
												 *  0b0..Double switching disabled.
												 *  0b1..Double switching enabled.
												 */
						| PWM_CTRL_DBLX(0)  	/*! DBLX - PWMX Double Switching Enable
												 *  0b0..PWMX double pulse disabled.
												 *  0b1..PWMX double pulse enabled.
												 */
						| PWM_CTRL_LDMOD(0)  	/*! LDMOD - Load Mode Select
												 *  0b0..Buffered registers of this submodule are loaded and take effect at the next PWM reload if MCTRL[LDOK] is set.
												 *  0b1..Buffered registers of this submodule are loaded and take effect immediately upon MCTRL[LDOK] being set.
												 *       In this case it is not necessary to set CTRL[FULL] or CTRL[HALF].
												 */
						| PWM_CTRL_SPLIT(0)  	/*! SPLIT - Split the DBLPWM signal to PWMA and PWMB
												 *  0b0..DBLPWM is not split. PWMA and PWMB each have double pulses.
												 *  0b1..DBLPWM is split to PWMA and PWMB.
												 */
						| PWM_CTRL_PRSC(0) 		/*  PRSC - Prescaler
												 *  0b000..Prescaler 1
												 *  0b001..Prescaler 2
												 *  0b010..Prescaler 4
												 *  0b011..Prescaler 8
												 *  0b100..Prescaler 16
												 *  0b101..Prescaler 32
												 *  0b110..Prescaler 64
												 *  0b111..Prescaler 128
												 */
						| PWM_CTRL_COMPMODE(0)	/*! COMPMODE - Compare Mode
												 *  0b0..The VAL* registers and the PWM counter are compared using an "equal to" method. This means that PWM edges
												 *       are only produced when the counter is equal to one of the VAL* register values. This implies that a PWMA
												 *       output that is high at the end of a period will maintain this state until a match with VAL3 clears the
												 *       output in the following period.
												 *  0b1..The VAL* registers and the PWM counter are compared using an "equal to or greater than" method. This
												 *       means that PWM edges are produced when the counter is equal to or greater than one of the VAL* register
												 *       values. This implies that a PWMA output that is high at the end of a period could go low at the start of the
												 *       next period if the starting counter value is greater than (but not necessarily equal to) the new VAL3 value.
												 */
						| PWM_CTRL_FULL(1)		/*! FULL - Full Cycle Reload
												 *  0b0..Full-cycle reloads disabled.
												 *  0b1..Full-cycle reloads enabled.
												 */
						| PWM_CTRL_HALF(0)		/*! HALF - Half Cycle Reload
												 *  0b0..Half-cycle reloads disabled.
												 *  0b1..Half-cycle reloads enabled.
												 */
						| PWM_CTRL_LDFQ(0);		/*! LDFQ - Load Frequency
												 *  0b0000..Every PWM opportunity
												 *  0b0001..Every 2 PWM opportunities
												 *  0b0010..Every 3 PWM opportunities
												 *  0b0011..Every 4 PWM opportunities
												 *  0b0100..Every 5 PWM opportunities
												 *  0b0101..Every 6 PWM opportunities
												 *  0b0110..Every 7 PWM opportunities
												 *  0b0111..Every 8 PWM opportunities
												 *  0b1000..Every 9 PWM opportunities
												 *  0b1001..Every 10 PWM opportunities
												 *  0b1010..Every 11 PWM opportunities
												 *  0b1011..Every 12 PWM opportunities
												 *  0b1100..Every 13 PWM opportunities
												 *  0b1101..Every 14 PWM opportunities
												 *  0b1110..Every 15 PWM opportunities
												 *  0b1111..Every 16 PWM opportunities
												 */

	/* Full cycle reload */
	PWMBase->SM[2].CTRL = PWM_CTRL_DBLEN(0)  	/*! DBLEN - Double Switching Enable
												 *  0b0..Double switching disabled.
												 *  0b1..Double switching enabled.
												 */
						| PWM_CTRL_DBLX(0)  	/*! DBLX - PWMX Double Switching Enable
												 *  0b0..PWMX double pulse disabled.
												 *  0b1..PWMX double pulse enabled.
												 */
						| PWM_CTRL_LDMOD(0)  	/*! LDMOD - Load Mode Select
												 *  0b0..Buffered registers of this submodule are loaded and take effect at the next PWM reload if MCTRL[LDOK] is set.
												 *  0b1..Buffered registers of this submodule are loaded and take effect immediately upon MCTRL[LDOK] being set.
												 *       In this case it is not necessary to set CTRL[FULL] or CTRL[HALF].
												 */
						| PWM_CTRL_SPLIT(0)  	/*! SPLIT - Split the DBLPWM signal to PWMA and PWMB
												 *  0b0..DBLPWM is not split. PWMA and PWMB each have double pulses.
												 *  0b1..DBLPWM is split to PWMA and PWMB.
												 */
						| PWM_CTRL_PRSC(0) 		/*  PRSC - Prescaler
												 *  0b000..Prescaler 1
												 *  0b001..Prescaler 2
												 *  0b010..Prescaler 4
												 *  0b011..Prescaler 8
												 *  0b100..Prescaler 16
												 *  0b101..Prescaler 32
												 *  0b110..Prescaler 64
												 *  0b111..Prescaler 128
												 */
						| PWM_CTRL_COMPMODE(0)	/*! COMPMODE - Compare Mode
												 *  0b0..The VAL* registers and the PWM counter are compared using an "equal to" method. This means that PWM edges
												 *       are only produced when the counter is equal to one of the VAL* register values. This implies that a PWMA
												 *       output that is high at the end of a period will maintain this state until a match with VAL3 clears the
												 *       output in the following period.
												 *  0b1..The VAL* registers and the PWM counter are compared using an "equal to or greater than" method. This
												 *       means that PWM edges are produced when the counter is equal to or greater than one of the VAL* register
												 *       values. This implies that a PWMA output that is high at the end of a period could go low at the start of the
												 *       next period if the starting counter value is greater than (but not necessarily equal to) the new VAL3 value.
												 */
						| PWM_CTRL_FULL(1)		/*! FULL - Full Cycle Reload
												 *  0b0..Full-cycle reloads disabled.
												 *  0b1..Full-cycle reloads enabled.
												 */
						| PWM_CTRL_HALF(0)		/*! HALF - Half Cycle Reload
												 *  0b0..Half-cycle reloads disabled.
												 *  0b1..Half-cycle reloads enabled.
												 */
						| PWM_CTRL_LDFQ(0);		/*! LDFQ - Load Frequency
												 *  0b0000..Every PWM opportunity
												 *  0b0001..Every 2 PWM opportunities
												 *  0b0010..Every 3 PWM opportunities
												 *  0b0011..Every 4 PWM opportunities
												 *  0b0100..Every 5 PWM opportunities
												 *  0b0101..Every 6 PWM opportunities
												 *  0b0110..Every 7 PWM opportunities
												 *  0b0111..Every 8 PWM opportunities
												 *  0b1000..Every 9 PWM opportunities
												 *  0b1001..Every 10 PWM opportunities
												 *  0b1010..Every 11 PWM opportunities
												 *  0b1011..Every 12 PWM opportunities
												 *  0b1100..Every 13 PWM opportunities
												 *  0b1101..Every 14 PWM opportunities
												 *  0b1110..Every 15 PWM opportunities
												 *  0b1111..Every 16 PWM opportunities
												 */

	/* Full cycle reload */
	PWMBase->SM[3].CTRL = PWM_CTRL_DBLEN(0)  	/*! DBLEN - Double Switching Enable
												 *  0b0..Double switching disabled.
												 *  0b1..Double switching enabled.
												 */
						| PWM_CTRL_DBLX(0)  	/*! DBLX - PWMX Double Switching Enable
												 *  0b0..PWMX double pulse disabled.
												 *  0b1..PWMX double pulse enabled.
												 */
						| PWM_CTRL_LDMOD(0)  	/*! LDMOD - Load Mode Select
												 *  0b0..Buffered registers of this submodule are loaded and take effect at the next PWM reload if MCTRL[LDOK] is set.
												 *  0b1..Buffered registers of this submodule are loaded and take effect immediately upon MCTRL[LDOK] being set.
												 *       In this case it is not necessary to set CTRL[FULL] or CTRL[HALF].
												 */
						| PWM_CTRL_SPLIT(0)  	/*! SPLIT - Split the DBLPWM signal to PWMA and PWMB
												 *  0b0..DBLPWM is not split. PWMA and PWMB each have double pulses.
												 *  0b1..DBLPWM is split to PWMA and PWMB.
												 */
						| PWM_CTRL_PRSC(0) 		/*  PRSC - Prescaler
												 *  0b000..Prescaler 1
												 *  0b001..Prescaler 2
												 *  0b010..Prescaler 4
												 *  0b011..Prescaler 8
												 *  0b100..Prescaler 16
												 *  0b101..Prescaler 32
												 *  0b110..Prescaler 64
												 *  0b111..Prescaler 128
												 */
						| PWM_CTRL_COMPMODE(0)	/*! COMPMODE - Compare Mode
												 *  0b0..The VAL* registers and the PWM counter are compared using an "equal to" method. This means that PWM edges
												 *       are only produced when the counter is equal to one of the VAL* register values. This implies that a PWMA
												 *       output that is high at the end of a period will maintain this state until a match with VAL3 clears the
												 *       output in the following period.
												 *  0b1..The VAL* registers and the PWM counter are compared using an "equal to or greater than" method. This
												 *       means that PWM edges are produced when the counter is equal to or greater than one of the VAL* register
												 *       values. This implies that a PWMA output that is high at the end of a period could go low at the start of the
												 *       next period if the starting counter value is greater than (but not necessarily equal to) the new VAL3 value.
												 */
						| PWM_CTRL_FULL(1)		/*! FULL - Full Cycle Reload
												 *  0b0..Full-cycle reloads disabled.
												 *  0b1..Full-cycle reloads enabled.
												 */
						| PWM_CTRL_HALF(0)		/*! HALF - Half Cycle Reload
												 *  0b0..Half-cycle reloads disabled.
												 *  0b1..Half-cycle reloads enabled.
												 */
						| PWM_CTRL_LDFQ(0);		/*! LDFQ - Load Frequency
												 *  0b0000..Every PWM opportunity
												 *  0b0001..Every 2 PWM opportunities
												 *  0b0010..Every 3 PWM opportunities
												 *  0b0011..Every 4 PWM opportunities
												 *  0b0100..Every 5 PWM opportunities
												 *  0b0101..Every 6 PWM opportunities
												 *  0b0110..Every 7 PWM opportunities
												 *  0b0111..Every 8 PWM opportunities
												 *  0b1000..Every 9 PWM opportunities
												 *  0b1001..Every 10 PWM opportunities
												 *  0b1010..Every 11 PWM opportunities
												 *  0b1011..Every 12 PWM opportunities
												 *  0b1100..Every 13 PWM opportunities
												 *  0b1101..Every 14 PWM opportunities
												 *  0b1110..Every 15 PWM opportunities
												 *  0b1111..Every 16 PWM opportunities
												 */

	/* Fault0 mapping */
	/* Each of the four bits of this field is one-to-one associated with the four FAULTx inputs of fault channel 0 */
	PWMBase->SM[0].DISMAP[0] = PWM_DISMAP_DIS0A(0)
				             | PWM_DISMAP_DIS0B(0)
							 | PWM_DISMAP_DIS0X(0);
	PWMBase->SM[1].DISMAP[0] = PWM_DISMAP_DIS0A(0)
				             | PWM_DISMAP_DIS0B(0)
							 | PWM_DISMAP_DIS0X(0);
	PWMBase->SM[2].DISMAP[0] = PWM_DISMAP_DIS0A(0)
				             | PWM_DISMAP_DIS0B(0)
							 | PWM_DISMAP_DIS0X(0);
	PWMBase->SM[3].DISMAP[0] = PWM_DISMAP_DIS0A(3)
				             | PWM_DISMAP_DIS0B(3)
							 | PWM_DISMAP_DIS0X(3);


	/* PWMs are re-enabled at PWM full cycle */
	PWMBase->FSTS = (PWMBase->FSTS & ~PWM_FSTS_FFULL_MASK) | PWM_FSTS_FFULL(0x1) | PWM_FSTS_FFULL(0x2);

	/* PWM fault filter - 3 Fast periph. clocks sample rate, 5 agreeing samples to activate */
	PWMBase->FFILT = (PWMBase->FFILT & ~PWM_FFILT_FILT_PER_MASK) | PWM_FFILT_FILT_PER(2);

	/* All interrupts disabled, safe manual fault clearing, inverse logic (trigger level = high) */
	PWMBase->FCTRL &= ~(PWM_FCTRL_FLVL_MASK | PWM_FCTRL_FAUTO_MASK | PWM_FCTRL_FSAFE_MASK | PWM_FCTRL_FIE_MASK);	/* Clear FCTRL register prior further settings */
	PWMBase->FCTRL |= PWM_FCTRL_FIE(0U); /* FAULT 0 & FAULT 1 - Interrupt disable */

	/* Fault 0 logic */
	PWMBase->FCTRL |= PWM_FCTRL_FLVL(0x0U);

	PWMBase->FCTRL |= PWM_FCTRL_FAUTO(0U);
	PWMBase->FCTRL |= PWM_FCTRL_FSAFE(0U);

	/* Fault 1 logic */
	PWMBase->FCTRL |= PWM_FCTRL_FLVL(0x2U);

	/* Clear all fault flags */
	PWMBase->FSTS = (PWMBase->FSTS & ~PWM_FSTS_FFLAG_MASK) | PWM_FSTS_FFLAG(0xF);

	/* Set load OK flags and run */
	PWMBase->MCTRL = (PWMBase->MCTRL & ~PWM_MCTRL_CLDOK_MASK) | PWM_MCTRL_CLDOK(0xF);
	PWMBase->MCTRL = (PWMBase->MCTRL & ~PWM_MCTRL_LDOK_MASK) | PWM_MCTRL_LDOK(0xF);
}

/*!
 * @brief   Ctimer initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsCtim4Init(void)
{
	CLOCK_EnableClock(kCLOCK_Timer4);
	RESET_ReleasePeripheralReset(kCTIMER4_RST_SHIFT_RSTn);

	/* Configure match control register. */
	CTIMER4->MCR |= CTIMER_MCR_MR0R(1U)  |   /* Enable reset of TC after it matches with MR0. */
					CTIMER_MCR_MR0I(1U);     /* Enable interrupt generation after TC matches with MR0. */

	/* Configure match register. */
	CTIMER4->MR[0] = (CLOCK_GetFreq(kCLOCK_Fro12M))  /* Get CTimer frequency for correct set Match register value. */
	                 / FS_SLOW_LOOP_FREQ_HZ;          /* Set slow control loop frequency in Hz. */
	/* Disable counter */
	CTIMER4->TCR &= ~CTIMER_TCR_CEN_MASK;
	/* Configure interrupt register. */
	CTIMER4->IR = CTIMER_IR_MR0INT_MASK;     /* Set interrupt flag for match channel 0. */

	NVIC_SetPriority(CTIMER4_IRQn, 2U);
	NVIC_EnableIRQ(CTIMER4_IRQn);
}


/*!
 * @brief   Interrupt monitor initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsIntmInit(void)
{
	CLOCK_EnableClock(kCLOCK_Intm);

	INTM0->MON[0].INTM_IRQSEL = ADC0_IRQn;
	INTM0->MON[0].INTM_LATENCY = 1000;
	INTM0->MON[0].INTM_TIMER &= ~INTM_MON_INTM_TIMER_TIMER_MASK;

	INTM0->INTM_MM |= INTM_INTM_MM_MM_MASK;
}

/*!
 * @brief   Error recording module initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsErmInit(void)
{
	ERM_Init(ERM0);

}

/*!
 * @brief   Frequency measurement module  initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsFreqmeInit(void)
{

	SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_FRO12MHZ_ENA_MASK;

    CLOCK_EnableClock(kCLOCK_InputMux);
    RESET_ReleasePeripheralReset(kFREQME_RST_SHIFT_RSTn);

    /* Get reference clock value */
    ui32RefFreq = CLOCK_GetFreq(kCLOCK_Fro12M);

    CLOCK_EnableClock(kCLOCK_Freqme);

    FREQME0->CTRL_W = FREQME_CTRL_W_REF_SCALE(FS_FREQME_REF_SCALE)
    		        | FREQME_CTRL_W_PULSE_MODE(0)
					| FREQME_CTRL_W_LT_MIN_INT_EN(0)
					| FREQME_CTRL_W_GT_MAX_INT_EN(0)
					| FREQME_CTRL_W_RESULT_READY_INT_EN(0)
					| FREQME_CTRL_W_CONTINUOUS_MODE_EN(0);

}

/*!
 * @brief   ITRC initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsItrcInit(void)
{
	ITRC_Init(ITRC0);
	ITRC_ClearAllStatus(ITRC0);
	/* FREQME trigger event */
#if FREQME_RESET_ENABLE
    ITRC0->OUT_SEL[4][0] = (ITRC0->OUT_SEL[4][0] & ~ ITRC_OUTX_SEL_OUTX_SELY_OUT_SEL_IN13_SELn_MASK) | (ITRC_OUTX_SEL_OUTX_SELY_OUT_SEL_IN13_SELn(0x1));
#endif
    /* INTM trigger event */
#if INTM_RESET_ENABLE
    ITRC0->OUT_SEL_1[4][0] = (ITRC0->OUT_SEL_1[4][0] & ~ ITRC_OUTX_SEL_1_OUTX_SELY_OUT_SEL_1_IN22_SELn_MASK) | (ITRC_OUTX_SEL_1_OUTX_SELY_OUT_SEL_1_IN22_SELn(0x1));
#endif
}

/*!
 * @brief   EFT initialization
 *
 * @param   None
 *
 * @return  None
 */
static void FsEftInit(void)
{
	PORT3->EDCR |= PORT_EDCR_EDHC_MASK;
	PORT3->EDCR = 0;
	PORT3->EDCR |= PORT_EDCR_EDLC_MASK;
	PORT3->EDCR = 0;

	PORT2->EDCR |= PORT_EDCR_EDHC_MASK;
	PORT2->EDCR = 0;
	PORT2->EDCR |= PORT_EDCR_EDLC_MASK;
	PORT2->EDCR = 0;
}

/*!
 * @brief   Control Pilot initialization
 *
 * @param   None
 *
 * @return  None
 */
void FsCPInit(void)
{
	/* Structure of initialize PWM */
	pwm_config_t pwmConfig;
	pwm_fault_param_t faultConfig;

	/*
	 * pwmConfig.enableDebugMode = false;
	 * pwmConfig.enableWait = false;
	 * pwmConfig.reloadSelect = kPWM_LocalReload;
	 * pwmConfig.clockSource = kPWM_BusClock;
	 * pwmConfig.prescale = kPWM_Prescale_Divide_1;
	 * pwmConfig.initializationControl = kPWM_Initialize_LocalSync;
	 * pwmConfig.forceTrigger = kPWM_Force_Local;
	 * pwmConfig.reloadFrequency = kPWM_LoadEveryOportunity;
	 * pwmConfig.reloadLogic = kPWM_ReloadImmediate;
	 * pwmConfig.pairOperation = kPWM_Independent;
	 */
	PWM_GetDefaultConfig(&pwmConfig);

	/* Use full cycle reload */
	pwmConfig.reloadLogic = kPWM_ReloadPwmFullCycle;
	/* PWM A & PWM B form a complementary PWM pair */
	pwmConfig.pairOperation   = kPWM_Independent;
	pwmConfig.enableDebugMode = true;
	pwmConfig.prescale        = kPWM_Prescale_Divide_4;

	/* Initialize submodule 0 */
	if (PWM_Init(BOARD_CPPWM_BASEADDR, kPWM_Module_0, &pwmConfig) == kStatus_Fail)
	{
		return;
	}

	/*
	 *   config->faultClearingMode = kPWM_Automatic;
	 *   config->faultLevel = false;
	 *   config->enableCombinationalPath = true;
	 *   config->recoverMode = kPWM_NoRecovery;
	 */
	PWM_FaultDefaultConfig(&faultConfig);

	faultConfig.faultLevel = true;

	/* Sets up the PWM fault protection */
	PWM_SetupFaults(BOARD_CPPWM_BASEADDR, kPWM_Fault_0, &faultConfig);
	PWM_SetupFaults(BOARD_CPPWM_BASEADDR, kPWM_Fault_1, &faultConfig);
	PWM_SetupFaults(BOARD_CPPWM_BASEADDR, kPWM_Fault_2, &faultConfig);
	PWM_SetupFaults(BOARD_CPPWM_BASEADDR, kPWM_Fault_3, &faultConfig);

	/* Set PWM fault disable mapping for submodule 0/1/2 */
	PWM_SetupFaultDisableMap(BOARD_CPPWM_BASEADDR, kPWM_Module_0, kPWM_PwmA, kPWM_faultchannel_0,
			kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3);
	PWM_SetupFaultDisableMap(BOARD_CPPWM_BASEADDR, kPWM_Module_1, kPWM_PwmA, kPWM_faultchannel_0,
			kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3);
	PWM_SetupFaultDisableMap(BOARD_CPPWM_BASEADDR, kPWM_Module_2, kPWM_PwmA, kPWM_faultchannel_0,
			kPWM_FaultDisable_0 | kPWM_FaultDisable_1 | kPWM_FaultDisable_2 | kPWM_FaultDisable_3);

	AppCP_SetDutyCycle(0U);
}

/*!
 * @brief Initializes the Proximity Pilot.
 *
 * This function initializes the variables for Proximity pilot handling.
 *
 */
static void FsPPInit(void)
{
	/* Define the init structure for the input switch pin */
	gpio_pin_config_t pp_wakeup_config = {
			kGPIO_DigitalInput,
			0,
	};

	/* Init input switch GPIO. */
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
		(!defined(FSL_FEATURE_SOC_PORT_COUNT))
	GPIO_SetPinInterruptConfig(PP_WAKEUP_GPIO, PP_WAKEUP_GPIO_PIN, kGPIO_InterruptFallingEdge);
#else
	PORT_SetPinInterruptConfig(PP_WAKEUP_GPIO, PP_WAKEUP_GPIO_PIN, kPORT_InterruptFallingEdge);
#endif
	EnableIRQ(PP_WAKEUP_IRQ);
	GPIO_PinInit(PP_WAKEUP_GPIO, PP_WAKEUP_GPIO_PIN, &pp_wakeup_config);
}

int16_t SetTemperature(uint16_t ui16ExtTemp)
{
	/* The D0-D3 are 0 */
	if (ui16ExtTemp & 0xF)
	{
		ui32FsAppFaults |= FS_FAULT_TEMP_COM;
	}
	else
	{
		i16ExtTemp = ui16ExtTemp;
		//f32ExtTemp = 0.0625f * (ui16ExtTemp>>4);
	}

	return 0;
}

/*
 * int16_t SetChargeCmd(uint16_t chargeVal)
 *
 * Parameters   : None
 *
 * Return Value : None
 *
 * Description	: RPMSG function
 */
int16_t SetChargeCmd(uint16_t chargeVal)
{
#if 0
	/* Timeout check */
	if(CtimerValue > CHARGE_TIMEOUT)
	{
		FsSafeState();
	}
	else
	{	/* Restart ctimer */
		CtimerValue = 0;
	}

	/* Value check */
	if(ui16ChargeDataPrev != chargeVal)
	{
		FsSafeState();
	}
	else
	{
		ui16ChargeDataPrev++;
	}

	return ui16ChargeDataPrev;
#endif
}

/*!
 * @brief   Initialization state
 *
 * @param   None
 *
 * @return  None
 */
static void AppInit(void)
{
	ui32Delay12VCnt = 0;
	AppTransInitToStop();
}

/*!
 * @brief   Transition function
 *
 * @param   None
 *
 * @return  None
 */
static void AppTransInitToStop(void)
{
	ui32AppState = APP_STOP;
}

/**
 * @brief Stops the application and transitions to appropriate states based on system conditions.
 *
 * This function performs the following operations:
 * - Disables the software-controlled load switch.
 * - Disables PWM output and sets the PWM value register to 0.
 * - Monitors the mirror contact state and performs a delay-based diagnostic.
 * - If charging is requested, performs a 12V rail OFF test and transitions to charge state if valid.
 * - If any global fault is detected, transitions to the error state.
 *
 * @note This function is safety-critical and includes diagnostics for mirror contact and voltage levels.
 *
 */
static void AppStop(void)
{
	FS_LOAD_SW_OFF;
#if 0
	//ui32LoadSwLoopback = FS_LOAD_SW_GET;
	ui32LoadSwLoopback = GPIO3->PDIR;

	if(FuSaCheckLevelEq(ui32LoadSwLoopback,0U, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_12V;
	}
#endif
	PWM_DIS(PWM1);
	PWM_SET_DUTY(PWM1,0U);

	/* Off state mirror contact monitoring */
	ui32RlyMirrorState = FS_GET_MIRROR_STATE;

	if(ui32RlyMirrorState != 2U)
	{
		/* Mirror contact delay diagnostic */
		if (ui32MirrorOffDelay < MIRROR_OFF_TIME_ISR_CNT)
		{
			ui32MirrorOffDelay++;
		}
		else
		{
#if !ENABLE_SIMULATION
			ui32FsGlobalFault = FS_GLOBAL_FAULT;
			ui32FsAppFaults |= FS_FAULT_MIRROR;
#endif /* ENABLE_SIMULATION */
		}
	}

	/* 12V rail check after delay time to override 12V OFF transient */
#if ENABLE_RELAY_TEST
	/* 12V rail OFF test */
	if(ui32Delay12VCnt < DELAY_12V_OFF)
	{
		/* Skip for transient period */
		ui32Delay12VCnt++;
	}
	else
	{
		/* Still not set -> Set error */
		if(FuSaCheckLevelHi(sAdc0res.i16V12Sense,FS_F16_12V_OFF_HI, &ui32FsGlobalFault))
		{
			ui32FsAppFaults |= FS_FAULT_12V;
			FsSafeState();
		}
	}
#endif
	/* Condition for error will be here */
	if(ui32FsGlobalFault != FS_GLOBAL_NOFAULT)
	{
		AppTransStopToError();
	}
	/* Condition for charge will be here */
	else if((ui32SetCharge) && (ui8SetChargeBlocker == 0))
	{
		AppTransStopToCharge();
	}
}

/**
 * @brief Transitions the application from STOP state to CHARGE state.
 *
 * This function performs the following actions:
 * - Resets the duty limit counter.
 * - Enables the software-controlled load switch.
 * - Enables the PWM output.
 * - Updates the application state to charging mode.
 *
 */
static void AppTransStopToCharge(void)
{
	ui32DutyLimCnt = 0;
	FS_LOAD_SW_ON;
	PWM_EN(PWM1);
	ui32RelayOnDelay = 0;
	ui32AppState = APP_CHARGE;
}

/*!
 * @brief   Transition function
 *
 * @param   None
 *
 * @return  None
 */
static void AppTransStopToError(void)
{
	ui32AppState = APP_ERROR;
}

/**
 * @brief Manages the application behavior during the CHARGE state.
 *
 * This function performs the following operations:
 * - Gradually limits the PWM duty cycle during the initial charging phase.
 * - Loads updated PWM settings.
 * - Transitions to INIT state if charging is no longer requested.
 * - Performs safety diagnostics including:
 *   - Undervoltage checks on all three phases (if enabled).
 *   - Overvoltage checks on all three phases.
 *   - Overcurrent checks on all three phases.
 *   - Total Harmonic Distortion (THD) check.
 *   - 12V rail voltage range check.
 * - Transitions to the ERROR state if any global fault is detected.
 *
 * @note This function is part of a safety-critical charging process and includes
 *       multiple runtime diagnostics to ensure safe operation.
 *
 */
static void AppCharge(void)
{
#if 0
	//ui32LoadSwLoopback = FS_LOAD_SW_GET;
	//ui32LoadSwLoopback = GPIO_PinRead(GPIO3, 10);
	ui32LoadSwLoopback = GPIO3->PDIR;
#endif
	if (ui32DutyLimCnt < DUTY_LIM_TIME_ISR_CNT)
	{
		ui32DutyLimCnt++;
		/* Set full duty */
		PWM_SET_DUTY(PWM1,RELAY_FULL_DUTY);
	}
	else
	{
		/* Set limited duty */
		PWM_SET_DUTY(PWM1,RELAY_REDUCED_DUTY);
	}

		/* Off state mirror contact monitoring */
	ui32RlyMirrorState = FS_GET_MIRROR_STATE;
#if UNDERVOLTAGE_TEST_ENABLE
	/* Undervoltage SW test here */
	if(FuSaCheckLevelLo(sAdc0res.i16Vph1Sense,FS_F16_VPH_LO, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_UNDERVOLTAGE_PH1;
	}

	if(FuSaCheckLevelLo(sAdc0res.i16Vph2Sense,FS_F16_VPH_LO, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_UNDERVOLTAGE_PH2;
	}

	if(FuSaCheckLevelLo(sAdc0res.i16Vph3Sense,FS_F16_VPH_LO, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_UNDERVOLTAGE_PH3;
	}
#endif
	/* Overvoltage SW test here */
	if(FuSaCheckLevelHi(sAdc0res.i16Vph1Sense,FS_F16_VPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERVOLTAGE_PH1;
	}

	if(FuSaCheckLevelHi(sAdc0res.i16Vph2Sense,FS_F16_VPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERVOLTAGE_PH2;
	}

	if(FuSaCheckLevelHi(sAdc0res.i16Vph3Sense,FS_F16_VPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERVOLTAGE_PH3;
	}

	/* Overcurrent SW tests */
	if(FuSaCheckLevelHi(sAdc0res.i16Iph1SenseA,FS_F16_IPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERCURRENT_PH1;
	}

	if(FuSaCheckLevelHi(sAdc0res.i16Iph2SenseA,FS_F16_VPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERCURRENT_PH2;
	}

	if(FuSaCheckLevelHi(sAdc0res.i16Iph3SenseA,FS_F16_VPH_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_OVERCURRENT_PH3;
	}


	/* CMP selftests will be here */


	/* THD test */
	if(FuSaCheckLevelHi(i16CurrThd,FS_F16_THD_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_THD;
	}
#if ENABLE_RELAY_TEST
	/* 12V rail ON test */
	if (ui32RelayOnDelay < DUTY_LIM_TIME_ISR_CNT * 2)
	{
		/* Skip for transient period */
		ui32RelayOnDelay++;
	}
	else
	{
		/* 12V rail test */
		if(FuSaCheckLevelHi(sAdc0res.i16V12Sense,FS_F16_12V_ON_HI, &ui32FsGlobalFault))
		{
			ui32FsAppFaults |= FS_FAULT_12V;
		}

		if(FuSaCheckLevelLo(sAdc0res.i16V12Sense,FS_F16_12V_ON_LO, &ui32FsGlobalFault))
		{
			ui32FsAppFaults |= FS_FAULT_12V;
		}
	}
#endif

	/* Condition for stop  will be here */
	//AppTransChargeToInit();

	/* Condition for error will be here */
	if(ui32FsGlobalFault != FS_GLOBAL_NOFAULT)
	{
		AppTransChargeToError();
	}
	else if(!ui32SetCharge || (ui8SetChargeBlocker == 1))
	{
		AppTransChargeToInit();
	}
}

/**
 * @brief Transitions the application from CHARGE state to INIT state.
 *
 * This function performs the following actions:
 * - Resets the mirror contact delay counter.
 * - Disables the software-controlled load switch.
 * - Disables the PWM output.
 * - Updates the application state to initialization mode.
 *
 * @note This function is typically called when charging is no longer requested or completed.
 */
static void AppTransChargeToInit(void)
{
	ui32MirrorOffDelay = 0;
	ui32Delay12VCnt  = 0;
	ui32SetCharge = 0;
	FS_LOAD_SW_OFF;
	PWM_DIS(PWM1);
	ui32AppState = APP_INIT;
}

/*!
 * @brief   Transition function
 *
 * @param   None
 *
 * @return  None
 */
static void AppTransChargeToError(void)
{
	ui32AppState = APP_ERROR;
}

/**
 * @brief Handles the application behavior in the ERROR state.
 *
 * This function performs the following actions:
 * - Disables the software-controlled load switch.
 * - Disables the PWM output.
 * - Transitions the system to a predefined safe state.
 *
 * @note This function is called when a critical fault is detected and the system must shut down safely.
 *
 * @see FsSafeState()
 */
static void AppError(void)
{
	FS_LOAD_SW_OFF;
	PWM_DIS(PWM1);
	PWM_SET_DUTY(PWM1,0U);
	//PWM_SET_INJ_FAULT(PWM1);

	//FsSafeState();
}

/*!
 * @brief Initializes the Control Pilot PWM.
 *
 * @param dutyCyclePercent Percentage duty cycle of the PWM during initialization
 *
 */
static void AppCP_PWMInit(uint8_t dutyCyclePercent)
{
	uint16_t deadTimeVal;
	pwm_signal_param_t pwmSignal[2];
	uint32_t pwmSourceClockInHz;
	uint32_t pwmFrequencyInHz = APP_DEFAULT_CPPWM_FREQUENCY;


	pwmSourceClockInHz = CPPWM_SRC_CLK_FREQ;

	/* Set dead time count, we set this to about 650ns */
	deadTimeVal = ((uint64_t)pwmSourceClockInHz * 650) / 1000000000;

	pwmSignal[0].pwmChannel       = kPWM_PwmA;
	pwmSignal[0].level            = kPWM_HighTrue;
	pwmSignal[0].dutyCyclePercent = dutyCyclePercent;
	pwmSignal[0].deadtimeValue    = deadTimeVal;
	pwmSignal[0].faultState       = kPWM_PwmFaultState0;
    pwmSignal[0].pwmchannelenable = true;

	PWM_StopTimer(BOARD_CPPWM_BASEADDR, kPWM_Control_Module_0);
    /*********** PWMA_SM0 - phase A, configuration, setup PWM A channel only ************/
	PWM_SetupPwm(BOARD_CPPWM_BASEADDR, kPWM_Module_0, pwmSignal, 1, kPWM_SignedCenterAligned, pwmFrequencyInHz,
			pwmSourceClockInHz);

	/* Setup the VAL0 trigger */
	BOARD_CPPWM_BASEADDR->SM[0].TCTRL |= 0x01;

	/* Set the load okay bit for all submodules to load registers from their buffer */
	PWM_SetPwmLdok(BOARD_CPPWM_BASEADDR, kPWM_Control_Module_0, true);
}

/*!
 * @brief Starts the PWM generation for Control Pilot.
 *
 */
void AppCP_StartPWM(void)
{
	/* Start the PWM generation from Submodules 0, 1 and 2 */
	PWM_StartTimer(BOARD_CPPWM_BASEADDR, kPWM_Control_Module_0);
}

/*!
 * @brief Sets up the duty cycle of Control Pilot PWM.
 *
 * This function dynamically change the duty cycle of the Control Pilot PWM.
 *
 * @param dutyCyclePercentMilli   duty cycle in milli percentage. Range 0-1000.
 */
void AppCP_SetDutyCycle(uint16_t dutyCyclePercentMilli)
{
	/* converting 0-1000 to 0-100 range */
	AppCP_PWMInit(dutyCyclePercentMilli/10);
}

void AppCP_UpdateDutyCycle(uint16_t dutyCyclePercentMilli)
{
	/* Set the load okay bit for all submodules to load registers from their buffer */
	PWM_SetPwmLdok(BOARD_CPPWM_BASEADDR, kPWM_Control_Module_0, false);
	PWM_UpdatePwmDutycycle(BOARD_CPPWM_BASEADDR,
			kPWM_Module_0,
			kPWM_PwmA,
			kPWM_SignedCenterAligned,
			dutyCyclePercentMilli/10);
	/* Set the load okay bit for all submodules to load registers from their buffer */
	PWM_SetPwmLdok(BOARD_CPPWM_BASEADDR, kPWM_Control_Module_0, true);
}

const uint32_t App_GetAppState()
{
	return ui32AppState;
}

void App_SetChargeBlocker(uint8_t charge_blocker)
{
	ui8SetChargeBlocker = charge_blocker;
}

void App_SetCharge(uint32_t isCharging)
{
	ui32SetCharge = isCharging;
}

void App_ClearFaults()
{
	if (ui32AppState == APP_ERROR)
	{
		ui8AppClearFaults = 1;
	}
}

/*!
 * @brief Returns high/low state of the Proximity Pilot signal.
 */
uint32_t AppPP_GetGPIOState(void)
{
	return ppValRead;
}

/*!
 * @brief Returns the ADC value of the Proximity Pilot signal.
 */
uint16_t AppPP_GetADCVal(void)
{
	return sAdc1res.ui16PpSense;
}

/**
 * @brief Interrupt handler for CTIMER4.
 *
 * This function is triggered by the CTIMER4 interrupt. It performs the following tasks:
 * - Clears the match register interrupt flag.
 * - Initializes the slow loop flow monitoring.
 * - Increments the CTIMER4 counter.
 * - Conditionally updates the slow loop flow for fault injection.
 * - Executes real-time CPU safety checks.
 * - Performs ISR timing cross-checks.
 * - Reads status registers from the ITRC module.
 * - Reads debug-related GPIO states.
 * - Optionally checks for GFCI test errors and logs safety faults.
 * - Finalizes the slow loop flow check if enabled.
 *
 * @note This function is part of a safety-critical system and includes
 *       flow monitoring and fault injection mechanisms for runtime diagnostics.
 *
 * @see FsFlowInit()
 * @see FsFlowSlowLoopUpdate()
 * @see FsCpuTestRt()
 * @see FsIsrXcheckSlow()
 * @see FuSaCheckLevelHi()
 * @see FsFlowCheckEnd()
 */
void CTIMER4_IRQHandler()
{
	/* Clear flag */
	CTIMER4->IR |= CTIMER_IR_MR0INT(1U);
	/* Flow init */
	FsFlowInit(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_1, &ui32SlowLoopNodeCnt);
	ui32Ctimer4Cnt++;
	/* Fault injection into flow check */
	if(ui32SlFlowFi==0)
	{
		FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_2);
	}
	/* Execute realtime cpu checks */
	FsCpuTestRt();
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_7);
	/* Execute cross check isr timing check */
	FsIsrXcheckSlow();
#if HEARTBEAT_TEST_ENABLE
	FsHeartbeatCheckSlow();
#endif /* HEARTBEAT_TEST_ENABLE */
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_11);
	/* Error rec module check */
	FsErmEccRt();
	FsFlowSlowLoopUpdate(&ui32SlowLoopFlowG, NODE_SLOW_LOOP_15);
	/* Read status registers */
	ui32ItrcStat0 = ITRC0->STATUS;
	ui32ItrcStat1 = ITRC0->STATUS1;
	/* Live port read - for debug only */
	ui32EmstopState = GPIO_PinRead(GPIO3,1U);
	ui32GfciState = GPIO_PinRead(GPIO2,0U);


#if TEMPERATURE_TEST_ENABLE
	FsTemperatureCheckSlow();
#endif

#if SLOW_LOOP_FLOW_ENABLE
	FsFlowCheckEnd(&ui32SlowLoopFlowFault, SLOW_FLOW_ERROR, &ui32SlFlowFi);
#endif
}

/*!
 * @brief   Interrupt handler for ADC0 FIFO overflow event.
 *
 * This function is triggered from ADC0 sequence complete, FIFO overflow event when all measured data
 * are available from ADC0, ADC1. ADC0 is selected because has longer channel scan.
 * It performs following operations:
 * - Makes flow check including fault injection
 * - Validates number of results in FIFOs
 * - Reads raw data
 * - Validates data diagnostic bits for each result
 * - Stores 16-bit results without diagnostic bits
 * - Makes Hi, Lo checks of reference bandgap voltage of both ADCs
 * - Process interrupt monitoring, PWM fault and temperature check
 * - Makes watchdog refresh
 *
 * @param   None
 *
 * @return  None
 */
void ADC0_IRQHandler()
{
	/* Init node*/
	FsFlowInit(&ui32FastLoopFlowG, NODE_FAST_LOOP_1, &ui32FastLoopNodeCnt);
	ui32AdcCnt++;
	/* Clear the FIFO INT flag */
	ADC0->STAT |= ADC_STAT_FOF0_MASK;
	/* Fault injection into flow check */
	if(ui32FlFlowFi==0)
	{
		FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_2);
	}

	/* Get number of results in FIFOs */
	ui32Fcount0 = ADC0->FCTRL[0] & ADC_FCTRL_FCOUNT_MASK;
	ui32Fcount1 = ADC1->FCTRL[0] & ADC_FCTRL_FCOUNT_MASK;
	/* Check num of FIFO results */
	if(FuSaCheckLevelEq(ui32Fcount0,FS_ADC0_FIFOA_EXP, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_3);

	if(FuSaCheckLevelEq(ui32Fcount1,FS_ADC1_FIFOA_EXP, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_4);

	/* Store raw results */
	sAdc0raw.ui32V12Sense   = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph1SenseA = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph2SenseA = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph3SenseA = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph1SenseB = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph2SenseB = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph3SenseB = ADC0->RESFIFO[0];
	sAdc0raw.ui32Iph3SenseC = ADC0->RESFIFO[0];
	sAdc0raw.ui32Vph2Sense 	= ADC0->RESFIFO[0];
	sAdc0raw.ui32Vph1SenseRelay  = ADC0->RESFIFO[0];
	sAdc0raw.ui32Vph1Sense = ADC0->RESFIFO[0];
	sAdc0raw.ui32Vph3Sense = ADC0->RESFIFO[0];
	sAdc0raw.ui32Vbandgap  = ADC0->RESFIFO[0];

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_5);
	/* ADC0 sequence test */
	if(FuSaCheckLevelEq(((sAdc0raw.ui32V12Sense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),1U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_6);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph1SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),2U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_7);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph2SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),3U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_8);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph3SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),4U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_9);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph1SenseB&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),5U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_10);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph2SenseB&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),6U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_11);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph3SenseB&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),7U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_12);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Iph3SenseC&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),8U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_13);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Vph2Sense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),9U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_14);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Vph1SenseRelay&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),10U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_15);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Vph1Sense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),11U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_16);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Vph3Sense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),12U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_17);
	if(FuSaCheckLevelEq(((sAdc0raw.ui32Vbandgap&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),13U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_18);
	sAdc1raw.ui32Vph3SenseA = ADC1->RESFIFO[0];
	sAdc1raw.ui32CpSense 	= ADC1->RESFIFO[0];
	sAdc1raw.ui32PpSense 	= ADC1->RESFIFO[0];
	sAdc1raw.ui32Iph1SenseA = ADC1->RESFIFO[0];
	sAdc1raw.ui32Iph2SenseA = ADC1->RESFIFO[0];
	sAdc1raw.ui32Iph3SenseA = ADC1->RESFIFO[0];
	sAdc1raw.ui32Vbandgap 	= ADC1->RESFIFO[0];
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_19);
	/* ADC1 sequence test */
	if(FuSaCheckLevelEq(((sAdc1raw.ui32Vph3SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),1U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_20);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32CpSense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),2U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_21);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32PpSense&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),3U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_22);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32Iph1SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),4U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_23);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32Iph2SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),5U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_24);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32Iph3SenseA&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),6U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_25);
	if(FuSaCheckLevelEq(((sAdc1raw.ui32Vbandgap&ADC_RESFIFO_CMDSRC_MASK)>>ADC_RESFIFO_CMDSRC_SHIFT),7U, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_FIFO_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_26);
	/* Store results */
	sAdc0res.i16V12Sense   = sAdc0raw.ui32V12Sense&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph1SenseA = sAdc0raw.ui32Iph1SenseA&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph2SenseA = sAdc0raw.ui32Iph2SenseA&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph3SenseA = sAdc0raw.ui32Iph3SenseA&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph1SenseB = sAdc0raw.ui32Iph1SenseB&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph2SenseB = sAdc0raw.ui32Iph2SenseB&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph3SenseB = sAdc0raw.ui32Iph3SenseB&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Iph3SenseC = sAdc0raw.ui32Iph3SenseC&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Vph2Sense  = sAdc0raw.ui32Vph2Sense&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Vph1SenseRelay  = sAdc0raw.ui32Vph1SenseRelay&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Vph1Sense = sAdc0raw.ui32Vph1Sense&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Vph3Sense = sAdc0raw.ui32Vph3Sense&ADC_RESFIFO_D_MASK;
	sAdc0res.i16Vbandgap  = sAdc0raw.ui32Vbandgap&ADC_RESFIFO_D_MASK;


	sAdc1res.i16Vph3SenseA = sAdc1raw.ui32Vph3SenseA&ADC_RESFIFO_D_MASK;
	sAdc1res.ui16CpSense    = sAdc1raw.ui32CpSense&ADC_RESFIFO_D_MASK;
	sAdc1res.ui16PpSense    = sAdc1raw.ui32PpSense&ADC_RESFIFO_D_MASK;
	sAdc1res.i16Iph1SenseA = sAdc1raw.ui32Iph1SenseA&ADC_RESFIFO_D_MASK;
	sAdc1res.i16Iph2SenseA = sAdc1raw.ui32Iph2SenseA&ADC_RESFIFO_D_MASK;
	sAdc1res.i16Iph3SenseA = sAdc1raw.ui32Iph3SenseA&ADC_RESFIFO_D_MASK;
	sAdc1res.i16Vbandgap   = sAdc1raw.ui32Vbandgap&ADC_RESFIFO_D_MASK;

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_27);
	/* BANDGAP VOLTAGE TEST ADC0 */
	if(FuSaCheckLevelHi(sAdc0res.i16Vbandgap,FS_F16_BANDGAP_HI, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_BAND_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_28);
	if(FuSaCheckLevelLo(sAdc0res.i16Vbandgap,FS_F16_BANDGAP_LO, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_BAND_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_29);
	/* BANDGAP VOLTAGE TEST ADC1 */
	if(FuSaCheckLevelHi(sAdc1res.i16Vbandgap,FS_F16_BANDGAP_HI, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_BAND_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_30);
	if(FuSaCheckLevelLo(sAdc1res.i16Vbandgap,FS_F16_BANDGAP_LO, &ui32FsGlobalFault))
	{
		sFusaClassBcommon.ui32SafetyErrors |= ADC_BAND_ERROR;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_31);

	/* Call app state machine */
	AppStateMachine[ui32AppState]();

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_32);
	FsIsrXcheckFast();
	FsHeartbeatFast();
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_33);
	/* Realtime tests */
	FsIsrTests();

	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_34);

	/* Everytime executed, state machine independent application tests */

	/* Latched gfci state */
	ui32GfciStateLatch = (PORT2->EDFR) & PORT_EDFR_EDF0_MASK;
	/* Latched emstop state */
	ui32EmstopStateLatch = (PORT3->EDFR) & PORT_EDFR_EDF1_MASK;
	
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_35);
#if GFCI_TEST_ENABLE
	if(FuSaCheckLevelHi(ui32GfciStateLatch, PORT_EDFR_EDF0_MASK, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_GFCI;
	}
#endif
	/* Emstop SW check */
	if(FuSaCheckLevelHi((int16_t)ui32EmstopStateLatch,PORT_EDFR_EDF1_MASK, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_EMSTOP;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_36);
	/* Read states */
	ui32PwmOutState = PWM1->OUTEN;
	ui32PwmFault0State = (PWM1->FSTS)&PWM_FSTS_FFLAG_MASK & 0x1;
	ui32PwmFault1State = (PWM1->FSTS)&PWM_FSTS_FFLAG_MASK & 0x2;

	/* PWM fault0 state SW check*/
	if(FuSaCheckLevelHi((int16_t)ui32PwmFault0State, 1U, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_EMSTOP;
	}
	/* PWM fault1 state SW check*/
	if(FuSaCheckLevelHi((int16_t)ui32PwmFault1State, 2U, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_GFCI;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_37);
	/* Ext temperature SW check */
	if(FuSaCheckLevelHi(i16ExtTemp,FS_F16_EXT_TEMP_HI, &ui32FsGlobalFault))
	{
		ui32FsAppFaults |= FS_FAULT_TEMP;
	}
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_38);
	/* Check global fault */
	FsCheckGlobalFault();
	FsFlowFastLoopUpdate(&ui32FastLoopFlowG, NODE_FAST_LOOP_39);
	FsTemperatureFast();

	/* Flow check */
#if FAST_LOOP_FLOW_ENABLE
	FsFlowCheckEnd(&ui32FastLoopFlowFault, FAST_FLOW_ERROR,&ui32FlFlowFi);
#endif
	FS_WD_REFRESH;

	if(ui32FsAppFaults > 0U)
	{
		sFusaClassBcommon.ui32SafetyErrors |= FS_APP_ERROR;
	}
	/* Force reset - for debug */
	if(ui32SysResetReq)
	{
		NVIC_SystemReset();
	}
	if (ui8AppClearFaults)
	{
		ui8AppClearFaults = false;
		ui32AppState = APP_INIT;
		ui32FsAppFaults = 0;
		sFusaClassBcommon.ui32SafetyErrors = 0;
		ui32FsGlobalFault = FS_GLOBAL_NOFAULT;
		/* Clear the faults on the latch if they are any */
		FsEftInit();
		/* Clear the faults */
		PWM1->FSTS = (PWM1->FSTS & ~PWM_FSTS_FFLAG_MASK) | PWM_FSTS_FFLAG(0xF);
	}
	/* Service INTM */
#if INTM_ENABLE
	FsIntmAdc0();
#endif
}

void APP_PP_GPIO_IRQ_HANDLER(void)
{
#if (defined(FSL_FEATURE_PORT_HAS_NO_INTERRUPT) && FSL_FEATURE_PORT_HAS_NO_INTERRUPT) || \
    (!defined(FSL_FEATURE_SOC_PORT_COUNT))
    /* Clear external interrupt flag. */
    GPIO_GpioClearInterruptFlags(PP_WAKEUP_GPIO, 1U << PP_WAKEUP_GPIO_PIN);
#else
    /* Clear external interrupt flag. */
    GPIO_PortClearInterruptFlags(PP_WAKEUP_GPIO, 1U << PP_WAKEUP_GPIO_PIN);
#endif

    ppValRead = GPIO_PinRead(PP_WAKEUP_GPIO, BOARD_PP_WAKEUP_PIN);

    SDK_ISR_EXIT_BARRIER;
}
