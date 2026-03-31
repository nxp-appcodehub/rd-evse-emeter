/*
 * Copyright 2022-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "proximity_pilot.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define PP_DETECTED_LEVEL_MIN	2000	/* 2V at PP_DET */
#define PP_DETECTED_150R_MIN	16000
#define PP_DETECTED_150R_MAX	22000
#define PP_DETECTED_480R_MIN	30000
#define PP_DETECTED_480R_MAX	38000

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
proximity_pilot_state_t g_PPState;
proximity_pilot_state_t g_oldPPState = PROXIMITY_PILOT_STATE_PROXIMITY_PILOT_PLUGGED_LATCHED;

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Initializes the Proximity Pilot.
 *
 * This function initializes the variables for Proximity pilot handling.
 *
 */

/*!
 * @brief Process Proximity Pilot.
 *
 * This function analyze the state of proximity pilot signal.
 *
 */
void PP_Process(uint16_t convValue, proximity_pilot_state_t *new_state, PP_INFOTYPE *info)
{

	if((new_state == NULL) || (info == NULL))
	{
		return;
	}
	
	*info = PP_INFOTYPE_NO_CHANGE;
	uint32_t ppVal = convValue;

	if (ppVal < PP_DETECTED_LEVEL_MIN)
	{
		g_PPState = PROXIMITY_PILOT_STATE_PROXIMITY_PILOT_UNPLUGGED;
	}
	else if ((ppVal >= PP_DETECTED_150R_MIN) && (ppVal < PP_DETECTED_150R_MAX))
	{
		g_PPState = PROXIMITY_PILOT_STATE_PROXIMITY_PILOT_PLUGGED_NOT_LATCHED;
	}
	else if ((ppVal >= PP_DETECTED_480R_MIN) && (ppVal < PP_DETECTED_480R_MAX))
	{
		g_PPState = PROXIMITY_PILOT_STATE_PROXIMITY_PILOT_PLUGGED_LATCHED;
	}

	if(g_PPState != g_oldPPState)
	{
		*info =  PP_INFOTYPE_STATE_CHANGED;
		g_oldPPState = g_PPState;
	}

	*new_state = g_PPState;
}
