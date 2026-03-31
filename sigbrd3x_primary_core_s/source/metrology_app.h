/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef METEROLOGY_APP_H__
#define METEROLOGY_APP_H__

#include "types.h"
#include "meterlibfft.h"
#include "app.h"

#if defined(__cplusplus)
extern "C" {
#endif


/*!
 * @addtogroup metrology_application
 * @{
 */

/*! @file */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define DEMO_DISTRIBUTION_FREQUENCY         50U    /* The frequency is 50Hz */

/*Metering*/
#define FFT_SAMPLES  SAMPLES64    /* number of required FFT samples (power-of-two) */
#define AUX_SAMPLES  (FFT_SAMPLES / 2)       /*!< Number of samples for one FFT calculation */
/* AFE_MODE=1 - asynchronous mode, sampling isn't synchronized with the mains, AFE is running in
                the S/W-triggered continuous conversion mode
   AFE_MODE=0 - synchronous mode, sampling is synchronized with the mains, AFE is running in the
                H/W-triggered single conversion mode */
#define AFE_MODE     1

#define TMRCLK 2343750 /* timer clock base (MHz) */
/* Computes timer compare value for energy LED driving:
ledclk - active/reactive energy LED flashing frequency in the current line period [mHz]
tmrclk - timer clock base [Hz], should be < 4294967 Hz */
#define TMRCMPVAL(ledclk,tmrclk) (((unsigned long)(tmrclk)*1000)/(unsigned long)(ledclk))

#define NUM_MET_BUFFERS 2

#define DEMO_PHASE							3U

#define U_MAX         390.000          /*!< Maximal voltage U-peak                    */
#define I_MAX         172.000          /*!< Maximal current I-peak, 100A 2x1r5,AR     */

/* Buid data and time formatting                                              */
#define _SEC_   ((__TIME__[6]==' '?0:__TIME__[6]-'0')*10+(__TIME__[7]-'0'))
#define _MIN_   ((__TIME__[3]==' '?0:__TIME__[3]-'0')*10+(__TIME__[4]-'0'))
#define _HOUR_  ((__TIME__[0]==' '?0:__TIME__[0]-'0')*10+(__TIME__[1]-'0'))
#define _DAY_   ((__DATE__[4]==' '?0:__DATE__[4]-'0')*10+(__DATE__[5]-'0'))
#define _MON_   (__DATE__[2] == 'n' ? (__DATE__[1] == 'a' ? 1 : 6)            \
                :__DATE__[2] == 'b' ? 2                                       \
                :__DATE__[2] == 'r' ? (__DATE__[0] == 'M' ? 3 : 4)            \
                :__DATE__[2] == 'y' ? 5                                       \
                :__DATE__[2] == 'l' ? 7                                       \
                :__DATE__[2] == 'g' ? 8                                       \
                :__DATE__[2] == 'p' ? 9                                       \
                :__DATE__[2] == 't' ? 10                                      \
                :__DATE__[2] == 'v' ? 11 : 12)
#define _YEAR_  ((((__DATE__[7]-'0')*10+(__DATE__[8] -'0'))*10+               \
                   (__DATE__[9]-'0'))*10+(__DATE__[10]-'0'))
#define M_TAB   (_MON_ == 1 ? 6: _MON_ == 2 ? 2: _MON_ == 3 ? 2:              \
                 _MON_ == 4 ? 5: _MON_ == 5 ? 0: _MON_ == 6 ? 3:              \
                 _MON_ == 7 ? 5: _MON_ == 8 ? 1: _MON_ == 9 ? 4:              \
                 _MON_ == 10? 6: _MON_ == 11? 2: 4)
#define Y2000   (_YEAR_ % 2000)
#define _WDAY_  (((!(Y2000%4)) && (_MON_<3))?(Y2000+Y2000/4+M_TAB+_DAY_-1)%7: \
                                             (Y2000+Y2000/4+M_TAB+_DAY_)%7)

#define BUILD_DATE_TIME(t)                                                    \
{                                                                             \
  t.second = _SEC_; t.minute = _MIN_; t.hour = _HOUR_; t.day = _DAY_;               \
  t.month = _MON_; t.year= _YEAR_; t.weekDay = _WDAY_;                             \
}
/*******************************************************************************
 * Conditioned settings                                                        *
 ******************************************************************************/

typedef enum
{
	kMetAFEMode,
	kMetADCMode,
	kMetModeSize = kMetADCMode
}met_mode_t;

/*******************************************************************************
 * Variables                                                                   *
 ******************************************************************************/
extern double urms1,irms1,p1,q1,s1;/* non-billing (instantaneous) metering values Ph1*/
extern double urms2,irms2,p2,q2,s2;/* non-billing (instantaneous) metering values Ph2*/
extern double urms3,irms3,p3,q3,s3;/* non-billing (instantaneous) metering values Ph3*/
extern double frequency;
extern uint32_t g_LpadcChnVIConversionCompletedCount;
extern int dump_afe_buff_index;
extern volatile bool g_ac_mains_on_detected;
extern bool g_relayClosedState;
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*!
 * @brief Meterology Initialization
 */
void Metering_Init(met_mode_t met_mode);

/*!
 * @brief Meterology Processing
 */
void Metering_Process(void);

/*!
 * @brief Meterology Post Processing
 */
void Metering_PostProcess(void);

/*!
 * @brief Save Energy counters calculated by Metrology
 */
void SaveEnergyToNVM(void);

/*!
 * @brief Read metrology energy counter form Non-volatile memory
 */
void ReadEnergyFromNVM(void* ptr, uint32_t size);

/**
 * @brief Reset sampling index and variable
 * 
 */
void Metering_SampleFinish(void);

/**
 * @brief Reset the current buffer to the beginning all data added will pe lost.
 * 
 */
void Metering_SampleReset(void);

/**
 * @brief Add sample in the buffer. 
 * 
 * @param u1 Phase 1 Voltage
 * @param u2 Phase 2 Voltage
 * @param u3 Phase 3 Voltage
 * @param i1 Phase 1 Current
 * @param i2 Phase 2 Current
 * @param i3 Phase 3 Current
 * @return uint32_t Return the number of samples already added
 */
uint32_t Metering_SampleAdd(frac24 u1, frac24 u2, frac24 u3, frac24 i1, frac24 i2, frac24 i3);

/**
 * @brief Init the HW for the specific metrology mode chosen
 * 
 * @param metrology_mode metrology mode for which to apply the init
 */
void Metering_MetrologyHWInit(met_mode_t metrology_mode);

/*******************************************************************************
 * API
 ******************************************************************************/
#if defined(__cplusplus)
extern "C" {
#endif

#if defined(__cplusplus)
}
#endif

/*!
 * @}
 */

#endif /* METEROLOGY_APP_H__ */
