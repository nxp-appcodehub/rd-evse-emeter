/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef EXT_AFE_MKM_H_
#define EXT_AFE_MKM_H_

#if defined(__cplusplus)
extern "C" {
#endif

#include "metrology_app.h"
/*!
 * @addtogroup external_afe
 * @{
 */

/*! @file */

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define SPI_TRANSFER_BAUDRATE 40000000U /* Transfer baudrate - 40M */

#if AFE_MODE == 1

#define SAMPLE_RATE			4000U	/* External AFE is pre-configured to generate
									   4000 samples per second at a constant rate. */
#define DEFAULT_LINE_FREQ	50U		/* Typically AC line frequency is 50 Hertz */
/* There will be AFE_SAMPLES/DEFAULT_LINE_FREQ = 64 samples captured by external AFE for each
   channel. FFT algorithm will need these 64 samples buffered for a cycle to
   start FFT metrology without interpolation. */
#define AFE_INP_SAMPLES (SAMPLE_RATE/DEFAULT_LINE_FREQ)
#endif

//#define DUMP_AFE_SAMPES_CH_ID	  AFE_U1_INDEX	// 0 = U1, 1 = U2, 2 = U3, 4 = I1, 5 = I2, 6 = I3
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * API
 ******************************************************************************/
/*!
 * @brief Initialize SPI and DMA channels for external AFE interface.
 *
 * This function can be used to initialize the SPI master and DMA channels
 * to drive and get data from external AFE SPI slave.
 *
 */
void AFE_Init(void);

/*!
 * @brief De-Initialize SPI and DMA channels for external AFE interface.
 */
void AFE_DeInit(void);

#if defined(__cplusplus)
}
#endif

/*!
 * @}
 */

#endif /* EXT_AFE_MKM_H_ */
