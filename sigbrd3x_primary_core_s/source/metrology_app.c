/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "fsl_debug_console.h"
#include "fraclib.h"           /* fractional library header */
#include "meterlibfft.h"       /* metering library header */

#include "metrology_app.h"
#include "ext_afe_mkm.h"
#include "fsl_lpcmp.h"
#include "fsl_inputmux.h"
#include "fsl_ctimer.h"
#include "meterconfig.h"
#include "swisr.h"
#include "i2ceepromdriver.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define MET_POST_PROCESS_BASE_TASK_FREQ		52U
#define MET_POST_PROCESS_NEW_TASK_FREQ		4U
#define MET_SAVE_ENERGY_BASE_TASK_FREQ		(4*5*60)
#define MET_SAVE_ENERGY_NEW_TASK_FREQ		1U

#define ADC_INP_SAMPLES 95U /* accurate number of input samples */
#define INP_SAMPLES MAX(FFT_SAMPLES, MAX(ADC_INP_SAMPLES, AFE_INP_SAMPLES))
/* Frequency conversion macros                                                */
#define TMRPRCLK        (double)(150.0e6/64.0)
#define TMR1FREQ(x)     (double)(TMRPRCLK/(double)x)

/* Metrology emulation constants */
#define WHI_EMU_DELTA 					156.15 		/* 3*(230V * 16 A / 50 Hz)/1.414 */
#define WHI_EMU_PULSE_VAL 				1800
#define VARHI_EMU_DELTA 				156.15 		/* 3*(230V * 16 A / 50 Hz)/1.414 */
#define VARHI_EMU_PULSE_VAL 			1800
#define KWH_KVARH_LED_TIMER_EMU_VAL 	23666U
#define URMS_EMU_VAL					230.0
#define IRMS_EMU_VAL					16.0
#define FREQ_EMU_VAL					500.0
#define S_EMU_VAL						3680.0		/* URMS_EMU_VAL * IRMS_EMU_VAL */
#define P_EMU_VAL						2602.546	/* S_EMU_VAL / 1.414 */
#define Q_EMU_VAL						2602.546	/* S_EMU_VAL / 1.414 */
#define Wh_EMU_VAL						6			/* 0.6 Wh with 0.1 resolution */
#define VARh_EMU_VAL					6			/* 0.6 VARh with 0.1 resolution */
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void ctimer3_capturedOnRising_callback(uint32_t flags);
static void CMP_Init(void);

/*******************************************************************************
 * Variables
 ******************************************************************************/
/* multiplexed mandatory buffers (time domain / frequency domain in the Cartesian form) */
/* U-ADC output buffer/FFT real part output buffer (Ph1) */
frac24 u1_re[NUM_MET_BUFFERS][INP_SAMPLES];
/* I-ADC output buffer/FFT real part output buffer (Ph1) */
frac24 i1_re[NUM_MET_BUFFERS][INP_SAMPLES];
/* U-ADC output buffer/FFT real part output buffer (Ph2) */
frac24 u2_re[NUM_MET_BUFFERS][INP_SAMPLES];
/* I-ADC output buffer/FFT real part output buffer (Ph2) */
frac24 i2_re[NUM_MET_BUFFERS][INP_SAMPLES];
/* U-ADC output buffer/FFT real part output buffer (Ph3) */
frac24 u3_re[NUM_MET_BUFFERS][INP_SAMPLES];
/* I-ADC output buffer/FFT real part output buffer (Ph3) */
frac24 i3_re[NUM_MET_BUFFERS][INP_SAMPLES];

/* dedicated mandatory buffers (frequency domain in the Cartesian form) */
frac24 u1_im[FFT_SAMPLES];     /* U-FFT imaginary part output buffer (Ph1) */
frac24 i1_im[FFT_SAMPLES];     /* I-FFT imaginary part output buffer (Ph1) */
frac24 u2_im[FFT_SAMPLES];     /* U-FFT imaginary part output buffer (Ph2) */
frac24 i2_im[FFT_SAMPLES];     /* I-FFT imaginary part output buffer (Ph2) */
frac24 u3_im[FFT_SAMPLES];     /* U-FFT imaginary part output buffer (Ph3) */
frac24 i3_im[FFT_SAMPLES];     /* I-FFT imaginary part output buffer (Ph3) */

/* auxiliary buffers (frequency domain in the Polar form) */
frac24 i1_mag[AUX_SAMPLES];    /* U-magnitudes output buffer (Ph1) */
frac24 u1_mag[AUX_SAMPLES];    /* I-magnitudes output buffer (Ph1) */
frac24 i2_mag[AUX_SAMPLES];    /* U-magnitudes output buffer (Ph2) */
frac24 u2_mag[AUX_SAMPLES];    /* I-magnitudes output buffer (Ph2) */
frac24 i3_mag[AUX_SAMPLES];    /* U-magnitudes output buffer (Ph3) */
frac24 u3_mag[AUX_SAMPLES];    /* I-magnitudes output buffer (Ph3) */
long i1_ph[AUX_SAMPLES];       /* U-phases output buffer (Ph1) */
long u1_ph[AUX_SAMPLES];       /* I-phases output buffer (Ph1) */
long i2_ph[AUX_SAMPLES];       /* U-phases output buffer (Ph2) */
long u2_ph[AUX_SAMPLES];       /* I-phases output buffer (Ph2) */
long i3_ph[AUX_SAMPLES];       /* U-phases output buffer (Ph3) */
long u3_ph[AUX_SAMPLES];       /* I-phases output buffer (Ph3) */

/* auxiliary U-I phase shift buffers [0.001°] - used for S/W phase shift correction (Ph1..Ph3) */
frac32 shift1[FFT_SAMPLES/2] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
frac32 shift2[FFT_SAMPLES/2] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
frac32 shift3[FFT_SAMPLES/2] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

double frequency = 500.0;       /* line frequency [mHz] - should be measured finaly */
unsigned long current_sample;
unsigned long adc_samples;             /* number of true ADC samples (it can be slightly changed
                                          due to mains frequency varying in real application) */
long fcn_out;                          /* metering functions output or functions error state */
tMETERLIBFFT3PH_DATA mlib;               /* 3-PH main metering structure */
double urms1,irms1,p1,q1,s1,pf1,thdu1,thdi1;/* non-billing (instantaneous) metering values Ph1*/
double urms2,irms2,p2,q2,s2,pf2,thdu2,thdi2;/* non-billing (instantaneous) metering values Ph2*/
double urms3,irms3,p3,q3,s3,pf3,thdu3,thdi3;/* non-billing (instantaneous) metering values Ph3*/
double u12_ph, u13_ph, u23_ph;        /* phase shifts */
unsigned long whi,whe,varhi,varhe;    /* billing (accumulative) metering values */
int wr_buffer = 0;
int rd_buffer = 1;
static tENERGY_REG last_energies = {0l, 0l, 0l, 0l, 0l, 0l};

long read_period = 0;                 /* reading period for non-billing averaged values */
long seq;                             /* sense of rotation */
frac24 afe1_offs = 0;                 /* AFE1 I-offset correction value [bit] */
frac24 afe2_offs = 0;                 /* AFE2 I-offset correction value [bit] */
frac24 afe3_offs = 0;                 /* AFE3 I-offset correction value [bit] */

frac24 adc1_offs = 0;                 /* AFE1 I-offset correction value [bit] */
frac24 adc2_offs = 0;                 /* AFE2 I-offset correction value [bit] */
frac24 adc3_offs = 0;                 /* AFE3 I-offset correction value [bit] */

/* The scope of met_mode variable should remain within metrology_application.
 * Use exposed APIs - Metering_GetMeterologyMode and Metering_SetMeterologyMode
 * instead of extern-ing this variable outside metrology_application.
 */
met_mode_t met_mode = kMetModeSize;

volatile uint32_t risingCaptureVal = 0;
volatile uint32_t lastRisingEdgeTmrVal, TmrPeriodCounts;
/* Array of function pointers for callback for each channel */
ctimer_callback_t ctimer3_callback[1] = {ctimer3_capturedOnRising_callback};
volatile bool g_ac_mains_on_detected = false;
bool g_relayClosedState = false;
/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief ISR for LPCMP interrupt function.
 */
void DEMO_LPCMP_IRQ_HANDLER_FUNC(void)
{
    LPCMP_ClearStatusFlags(DEMO_LPCMP_BASE, kLPCMP_OutputRisingEventFlag);

    SDK_ISR_EXIT_BARRIER;
}

static void ctimer3_capturedOnRising_callback(uint32_t flags)
{
	risingCaptureVal = CTIMER3->CR[0];
	if(g_ac_mains_on_detected)
	{
		TmrPeriodCounts = 0x100000000 + risingCaptureVal - lastRisingEdgeTmrVal;
		frequency = (double)((10*TMRPRCLK)/(double)TmrPeriodCounts);
		lastRisingEdgeTmrVal = risingCaptureVal;
	}
	else
	{
		frequency = 500.0;
	}
}

static void CMP_Init(void)
{
	lpcmp_config_t mLpcmpConfigStruct;
	lpcmp_dac_config_t mLpcmpDacConfigStruct;
    ctimer_config_t config;

	/* Initialize HSCMP for zero-cross check */
	/*
	 *   k_LpcmpConfigStruct->enableStopMode      = false;
	 *   k_LpcmpConfigStruct->enableOutputPin     = false;
	 *   k_LpcmpConfigStruct->useUnfilteredOutput = false;
	 *   k_LpcmpConfigStruct->enableInvertOutput  = false;
	 *   k_LpcmpConfigStruct->hysteresisMode      = kLPCMP_HysteresisLevel0;
	 *   k_LpcmpConfigStruct->powerMode           = kLPCMP_LowSpeedPowerMode;
	 *   k_LpcmpConfigStruct->functionalSourceClock = kLPCMP_FunctionalClockSource0;
	 */
	LPCMP_GetDefaultConfig(&mLpcmpConfigStruct);
	/* Init the LPCMP module. */
	LPCMP_Init(DEMO_LPCMP_BASE, &mLpcmpConfigStruct);

	/* Configure the internal DAC to output half of reference voltage. */
	mLpcmpDacConfigStruct.enableLowPowerMode = false;
#ifdef DEMO_LPCMP_REFERENCE
	mLpcmpDacConfigStruct.referenceVoltageSource = DEMO_LPCMP_REFERENCE;
#else
	mLpcmpDacConfigStruct.referenceVoltageSource = kLPCMP_VrefSourceVin2;
#endif
	mLpcmpDacConfigStruct.DACValue =
			((LPCMP_DCR_DAC_DATA_MASK >> LPCMP_DCR_DAC_DATA_SHIFT) >> 1U); /* Half of reference voltage. */
	LPCMP_SetDACConfig(DEMO_LPCMP_BASE, &mLpcmpDacConfigStruct);

	/* Configure LPCMP input channels. */
	LPCMP_SetInputChannels(DEMO_LPCMP_BASE, DEMO_LPCMP_USER_CHANNEL_L1, DEMO_LPCMP_DAC_CHANNEL);

	/* Initialize CTIMER3 for capture HSCMP0_OUT */
	CTIMER_GetDefaultConfig(&config);

	CTIMER_Init(CTIMER3, &config);

	CTIMER_RegisterCallBack(CTIMER3, &ctimer3_callback[0], kCTIMER_SingleCallback);
	CTIMER_SetupCapture(CTIMER3, kCTIMER_Capture_0, kCTIMER_Capture_RiseEdge, true);
	CTIMER_StartTimer(CTIMER3);

	/* Connect CMP0_OUT to CTIMER3 CAP0 input through INPUTMUX */
	INPUTMUX_AttachSignal(INPUTMUX, 0U, kINPUTMUX_Cmp0OutToTimer3Captsel);

	/* Connet Comparator o/p to HPGP_ZC signal to on board optical isolator */
	/* Connect CMP0_OUT to CTIMER3 CAP0 input through INPUTMUX */
	INPUTMUX_AttachSignal(INPUTMUX, 0U, kINPUTMUX_Cmp0OutToExtTrigger);
}

void Metering_MetrologyHWInit(met_mode_t metrology_mode)
{
	switch(metrology_mode)
	{
		case kMetAFEMode:
			/* Save number of samples added */
			adc_samples = 0;
			current_sample = 0;
			rd_buffer = 0;
			/* switch buffer at the completion of one sin~wave */
			wr_buffer = 0;

			AFE_Init();
			CMP_Init();
			break;

		default :
			break;
	}
}

/*!
 * @brief Meterology Initialization
 */
void Metering_Init(met_mode_t met_mode)
{
	PRINTF("Initializing metering\r\n");

	/* if calibration data were collected then calibration parameters are       */
	/* calculated and saved to flash                                            */
	if (CONFIG_CalcCalibData ((tCONFIG_FLASH_DATA*)&ramcfg) == TRUE)
		CONFIG_SaveToNV ((tCONFIG_FLASH_DATA*)&ramcfg, ramcfg.flag);

	/* Mandatory initialization section - for main FFT calculation             */
	fcn_out = METERLIBFFT3PH_InitParam(&mlib,FFT_SAMPLES, SENS_PROP, IMP2000, IMP2000, EN_RES10);
	fcn_out = METERLIBFFT3PH_SetCalibCoeffPh1(&mlib, (U_MAX * ramcfg.u1_gain), (I_MAX * ramcfg.i1_gain), NULL, 0.0, 0.0);
	fcn_out = METERLIBFFT3PH_SetCalibCoeffPh2(&mlib, (U_MAX * ramcfg.u2_gain), (I_MAX * ramcfg.i2_gain), NULL, 0.0, 0.0);
	fcn_out = METERLIBFFT3PH_SetCalibCoeffPh3(&mlib, (U_MAX * ramcfg.u3_gain), (I_MAX * ramcfg.i3_gain), NULL, 0.0, 0.0);

	shift1[1] = ramcfg.angle1;
	shift2[1] = ramcfg.angle2;
	shift3[1] = ramcfg.angle3;

	/* Energy registers can be zeroed or filled-up with some initial values    */
	METERLIBFFT_SetEnergy(mlib, 0, 0, 0, 0);

	/* Auxiliary initialization - for magnitudes and phase shifts computing only */
	METERLIBFFT3PH_InitAuxBuffPh1(&mlib, u1_mag, i1_mag, u1_ph, i1_ph);
	METERLIBFFT3PH_InitAuxBuffPh2(&mlib, u2_mag, i2_mag, u2_ph, i2_ph);
	METERLIBFFT3PH_InitAuxBuffPh3(&mlib, u3_mag, i3_mag, u3_ph, i3_ph);

	wr_buffer = 0;
	rd_buffer = 1;
}

void Metering_SampleReset(void)
{
	current_sample = 0;
}

uint32_t Metering_SampleAdd(frac24 u1, frac24 u2, frac24 u3, frac24 i1, frac24 i2, frac24 i3)
{
	if (current_sample < INP_SAMPLES)
	{
		u1_re[wr_buffer][current_sample] = (frac32)(u1 << 8);
		u2_re[wr_buffer][current_sample] = (frac32)(u2 << 8);
		u3_re[wr_buffer][current_sample] = (frac32)(u3 << 8);
		i1_re[wr_buffer][current_sample] = i1;
		i2_re[wr_buffer][current_sample] = i2;
		i3_re[wr_buffer][current_sample] = i3;

		current_sample++;
	}
	return current_sample;
}

void Metering_SampleFinish(void)
{
	/* Save number of samples added */
	adc_samples = current_sample;
	/* Reset the buffer */
	current_sample = 0;
	/* Save written buffer */
	rd_buffer = wr_buffer;
	/* switch buffer at the completion of one sin~wave */
	wr_buffer = 1 - wr_buffer;
}

/*!
 * @brief Metrology Processing
 */
void Metering_Process(void)
{
	uint32_t tmp_cmp = 0;                           /* Temporary variable for LED blinking */
	static volatile uint32_t oLd_tmp_cmp = 0;                           /* Temporary variable for LED blinking */

	METERLIBFFT3PH_InitMainBuffPh1(&mlib, u1_re[rd_buffer], i1_re[rd_buffer], u1_im, i1_im, shift1);
	METERLIBFFT3PH_InitMainBuffPh2(&mlib, u2_re[rd_buffer], i2_re[rd_buffer], u2_im, i2_im, shift2);
	METERLIBFFT3PH_InitMainBuffPh3(&mlib, u3_re[rd_buffer], i3_re[rd_buffer], u3_im, i3_im, shift3);

	if (adc_samples > FFT_SAMPLES)
	{
		/* performs interpolation only for asynchronous processing */
		fcn_out = METERLIBFFT3PH_Interpolation(&mlib, ORD2, ORD3, adc_samples);
	}

	/* main calculation (FFT, scaling, averaging) */
	METERLIBFFT3PH_CalcMain(&mlib);

	/* gets max. 32 FFT magnitudes for all lines (auxiliary output only) */
	METERLIBFFT3PH_GetMagnitudesPh1(&mlib, AUX_SAMPLES);
	METERLIBFFT3PH_GetMagnitudesPh2(&mlib, AUX_SAMPLES);
	METERLIBFFT3PH_GetMagnitudesPh3(&mlib, AUX_SAMPLES);

	/* gets max. 32 FFT phases for all lines (auxiliary output only) */
	METERLIBFFT3PH_GetPhasesPh1(&mlib, AUX_SAMPLES);
	METERLIBFFT3PH_GetPhasesPh2(&mlib, AUX_SAMPLES);
	METERLIBFFT3PH_GetPhasesPh3(&mlib, AUX_SAMPLES);

	/* sense of rotation measurement */
	seq = METERLIBFFT3PH_GetRotation(&mlib, &u12_ph, &u13_ph, &u23_ph);

	if(g_ac_mains_on_detected)
	{
		/* calculates active energy increment and threshold value for active energy timer */
		tmp_cmp = TMRCMPVAL(METERLIBFFT3PH_CalcWattHours(&mlib, &whi, &whe, (frequency*100)),2343750);
		/* Computes timer compare value for energy LED driving:
				  ledclk - active/reactive energy LED flashing frequency in the current line period [mHz]
				  tmrclk - timer clock base [Hz], should be < 4294967 Hz */
	}
	else if (g_relayClosedState)
	{
		/* emulated whi, whe, tmp_cmp */
		whi += WHI_EMU_DELTA;
		if(whi >= WHI_EMU_PULSE_VAL)
		{
			tmp_cmp = KWH_KVARH_LED_TIMER_EMU_VAL;
			whi = 0;
		}
	}

	/* Active energy, pulse generation */
	if(tmp_cmp != 0)
	{
		/* CTIMER 1 reset, Stop timer */
		CTIMER1->TCR                    =  CTIMER_TCR_CRST(1);
		__NOP();
		__NOP();
		__NOP();
		/* CTIMER 1 reset, Release reset */
		CTIMER1->TCR                    =  CTIMER_TCR_CRST(0);
		/* MAT3 value, pulse rising Edge */
		CTIMER1->MR[3]                  =  CTIMER_MR_MATCH(tmp_cmp);
		/* MAT0 value, pulse falling Edge */
		CTIMER1->MR[0]                  =  CTIMER_MR_MATCH(tmp_cmp + 0x2000);
		/* CTIMER 1 enable */
		CTIMER1->TCR                    =  CTIMER_TCR_CEN(1);
	}

	if(g_ac_mains_on_detected)
	{
		/* calculates reactive energy increment and threshold value for reactive energy timer */
		tmp_cmp = TMRCMPVAL(METERLIBFFT3PH_CalcVarHours(&mlib, &varhi, &varhe, (frequency*100)),2343750);

		/* Computes timer compare value for energy LED driving:
			  ledclk - active/reactive energy LED flashing frequency in the current line period [mHz]
			  tmrclk - timer clock base [Hz], should be < 4294967 Hz */

	}
	else if (g_relayClosedState)
	{
		/* emulated varhi, varhe, tmp_cmp */
		varhi += VARHI_EMU_DELTA;
		if(varhi >= VARHI_EMU_PULSE_VAL)
		{
			tmp_cmp = KWH_KVARH_LED_TIMER_EMU_VAL;
			varhi = 0;
		}
	}

	/* ReActive energy, pulse generation */
	if(tmp_cmp != 0)
	{
		/* CTIMER 2 reset, Stop timer */
		CTIMER2->TCR                    =  CTIMER_TCR_CRST(1);
		__NOP();
		__NOP();
		__NOP();
		/* CTIMER 2 reset, Release reset */
		CTIMER2->TCR                    =  CTIMER_TCR_CRST(0);
		/* MAT2 value, pulse rising Edge */
		CTIMER2->MR[2]                  =  CTIMER_MR_MATCH(tmp_cmp);
		/* MAT0 value, pulse falling Edge */
		CTIMER2->MR[0]                  =  CTIMER_MR_MATCH(tmp_cmp + 0x2000);
		/* CTIMER 2 enable */
		CTIMER2->TCR                    =  CTIMER_TCR_CEN(1);
	}

	if(g_ac_mains_on_detected)
	{
		/* reads all non-billing instantaneous metering values (all lines) */
		METERLIBFFT3PH_GetInstValuesPh1(&mlib, &urms1, &irms1, &p1, &q1, &s1, &pf1, &thdu1, &thdi1);
		METERLIBFFT3PH_GetInstValuesPh2(&mlib, &urms2, &irms2, &p2, &q2, &s2, &pf2, &thdu2, &thdi2);
		METERLIBFFT3PH_GetInstValuesPh3(&mlib, &urms3, &irms3, &p3, &q3, &s3, &pf3, &thdu3, &thdi3);
	}

	/* Will invoke Metering_PostProcess */
	SWISR_HandlerFreqCall (2, MET_POST_PROCESS_BASE_TASK_FREQ, MET_POST_PROCESS_NEW_TASK_FREQ);
}

/*!
* @brief Metrology Post-Processing. Called ~@4 Hz.
*/
void Metering_PostProcess(void)
{
	if(g_ac_mains_on_detected)
	{
		/* simulate asynchronous reading of all averaged values */
		METERLIBFFT3PH_GetAvrgValuesPh1(&mlib, &urms1, &irms1, &p1, &q1, &s1, &pf1, &thdu1, &thdi1);
		METERLIBFFT3PH_GetAvrgValuesPh2(&mlib, &urms2, &irms2, &p2, &q2, &s2, &pf2, &thdu2, &thdi2);
		METERLIBFFT3PH_GetAvrgValuesPh3(&mlib, &urms3, &irms3, &p3, &q3, &s3, &pf3, &thdu3, &thdi3);
		read_period = 0;

		/* calibration - perform pre-processing conditionally and toggle user LED   */
		CONFIG_PreProcessing ((tCONFIG_FLASH_DATA*)&ramcfg,
				urms1, irms1, urms2, irms2, urms3, irms3,
				p1, q1, p2, q2, p3, q3);

		if (ramcfg.flag == 0xffa4)
		{
			CONFIG_SaveToNV   ((tCONFIG_FLASH_DATA*)&ramcfg, 0xffa5);
		}

		/* add this energy to the cumulative energy counter for saving to NVM later */
		ramcnt.energy.wh_t   += mlib.energy.cnt.wh_t - last_energies.wh_t;
		ramcnt.energy.wh_i   += mlib.energy.cnt.wh_i - last_energies.wh_i;
		ramcnt.energy.wh_e   += mlib.energy.cnt.wh_e - last_energies.wh_e;
		ramcnt.energy.varh_t += mlib.energy.cnt.varh_t - last_energies.varh_t;
		ramcnt.energy.varh_i += mlib.energy.cnt.varh_i - last_energies.varh_i;
		ramcnt.energy.varh_e += mlib.energy.cnt.varh_e - last_energies.varh_e;
		last_energies = mlib.energy.cnt;
	}
	else
	{
		/* Set all channels fake voltages */
		urms1 = urms2 = urms3 = URMS_EMU_VAL;

		/* Set all channels fake current and power only if relay is closed */
		irms1 = irms2 = irms3 = (g_relayClosedState)?IRMS_EMU_VAL:0;
		p1 = p2 = p3 = (g_relayClosedState)?P_EMU_VAL:0;
		q1 = q2 = q3 = (g_relayClosedState)?Q_EMU_VAL:0;
		s1 = s2 = s3 = (g_relayClosedState)?S_EMU_VAL:0;
		frequency = 500.0;

		/* add this energy to the cumulative energy counter for saving to NVM later */
		/* integrate power with time = 1/4 seconds every time */
		ramcnt.energy.wh_t   += Wh_EMU_VAL;
		ramcnt.energy.wh_i   += Wh_EMU_VAL;
		ramcnt.energy.wh_e   += 0;
		ramcnt.energy.varh_t += VARh_EMU_VAL;
		ramcnt.energy.varh_i += VARh_EMU_VAL;
		ramcnt.energy.varh_e += 0;
	}

	/*
	 * Will invoke SaveEnergyToNVM.  Called once in 5 minutes.
	 * This will allow about 9.51 years for EEPROM wiht endurance 1,000,000 cycles
	 * program/write.
	 */
	SWISR_HandlerFreqCall (3, MET_SAVE_ENERGY_BASE_TASK_FREQ, MET_SAVE_ENERGY_NEW_TASK_FREQ);
}

void SaveEnergyToNVM(void)
{
	EEPROMWrite(BOARD_I2C_MASTER_INSTANCE, I2C_MASTER_SLAVE_ADDR_7BIT, EEPROM_ENERGY_SAVE_OFFSET, (void*)&ramcnt, sizeof(tCONFIG_NOINIT_DATA));
}

void ReadEnergyFromNVM(void* ptr, uint32_t size)
{
	if(ptr != NULL)
	{
		EEPROMRead(BOARD_I2C_MASTER_INSTANCE, I2C_MASTER_SLAVE_ADDR_7BIT, EEPROM_ENERGY_SAVE_OFFSET, (uint8_t *)ptr, size);
	}
}

