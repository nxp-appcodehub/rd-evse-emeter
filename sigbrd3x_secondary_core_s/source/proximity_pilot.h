/*
 * Copyright 2023-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef PROXMIMITY_PILOT_H__
#define PROXMIMITY_PILOT_H__

#if defined(__cplusplus)
extern "C" {
#endif

#include "evse_defines.pb.h"
/*!
 * @addtogroup proximity_pilot
 * @{
 */

/*! @file */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Info types for application callback function */
typedef enum
{
	PP_INFOTYPE_NO_CHANGE,
    PP_INFOTYPE_STATE_CHANGED,      /*!< Pilot Control line voltage state changed. */
} PP_INFOTYPE;


/*******************************************************************************
 * API
 ******************************************************************************/
#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * @brief Process Proximity Pilot.
 *
 * This function analyze the state of proximity pilot signal.
 *
 */
void PP_Process(uint16_t convValue, proximity_pilot_state_t *new_state, PP_INFOTYPE *info);

#if defined(__cplusplus)
}
#endif

/*!
 * @}
 */

#endif /* PROXMIMITY_PILOT_H__ */
