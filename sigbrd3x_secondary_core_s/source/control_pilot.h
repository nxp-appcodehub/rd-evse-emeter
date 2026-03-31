/*
 * Copyright 2023-2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef CONTROL_PILOT_H__
#define CONTROL_PILOT_H__

#if defined(__cplusplus)
extern "C" {
#endif
#include "types.pb.h"
#include "evse_defines.pb.h"

/*!
 * @addtogroup control_pilot
 * @{
 */

/*! @file */

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*! @brief Info types for application callback function */
typedef enum
{
	CP_INFOTYPE_NO_CHANGE = 0,
    CP_INFOTYPE_STATE_CHANGED = 1 << 1,      /*!< Pilot Control line voltage state changed. */
	CP_INFOTYPE_DUTY_CYCLE_STATE_CHANGED = 1 << 2,      /*!< Pilot Control duty cycle changed. */
	CP_INFOTYPE_CAR_PLUGED_IN = 1 << 3,
	CP_INFOTYPE_CAR_REMOVED = 1 << 4,
	CP_INFOTYPE_CAR_POWER_REQUEST = 1 << 5,
} CP_INFOTYPE;

/*******************************************************************************
 * API
 ******************************************************************************/
#if defined(__cplusplus)
extern "C" {
#endif



/*!
 * @brief Processes Control Pilot signal and detects state changes.
 *
 * This function analyzes the Control Pilot signal based on the provided ADC conversion value.
 * It updates the state of the Control Pilot and populates the `info` variable with relevant
 * event flags from the CP_INFOTYPE enumeration.
 *
 * Each bit in `info` corresponds to a specific event, such as voltage state changes,
 * duty cycle changes, or car connection status. The function sets the appropriate bits
 * to signal these events to the application layer.
 *
 * @param convValue ADC conversion value representing the Control Pilot signal.
 * @param new_state Pointer to a structure where the new Control Pilot state will be stored.
 * @param info Pointer to a variable where event flags will be set. The value is a bitwise OR
 *             of  CP_INFOTYPE flags indicating the detected changes.
 *
 */

void CP_Process(uint16_t convValue, control_pilot_state_t *new_state, uint32_t *info);



#endif /* CONTROL_PILOT_H__ */
