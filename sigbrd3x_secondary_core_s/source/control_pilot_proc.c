 /*
 * Copyright 2022-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "control_pilot.h"
#include "FuSa_control.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define OLD_SAMPLE_QUEUE 5

#define STATEA_MIN_LEVEL				58000
#define STATEA_MAX_LEVEL				62000
#define STATEB_MIN_LEVEL				52000
#define STATEB_MAX_LEVEL				54000
#define STATEC_MIN_LEVEL				46000
#define STATEC_MAX_LEVEL				49000
#define STATED_MIN_LEVEL				40000
#define STATED_MAX_LEVEL				44000
#define STATEF_MIN_LEVEL				9000	/* -12V low state value */
#define STATEF_MAX_LEVEL				14000	/* -12V low state value */

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
static control_pilot_state_t s_NewCPState, s_OldCPState = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_A;


/*******************************************************************************
 * Code
 ******************************************************************************/

static control_pilot_state_t CP_Classify( uint16_t convValue)
{

}
/*!
 * @brief Control Process.
 *
 * This function measures the Control Pilot states and saves to user accessible variables.
 *
 */
void CP_Process(uint16_t convValue, control_pilot_state_t *new_state, uint32_t *info)
{
	uint8_t count_presence[CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_F + 1] = {0};
	static uint16_t old_values[OLD_SAMPLE_QUEUE] = {0};
	static uint16_t writing_index = 0;

	if (new_state == NULL || info == NULL)
	{
		return;
	}

	/* Insert into the old value queue */
	old_values[writing_index] = convValue;
	writing_index = (writing_index + 1) % OLD_SAMPLE_QUEUE;

	*info = CP_INFOTYPE_NO_CHANGE;

	for (size_t i = 0; i < OLD_SAMPLE_QUEUE; i++)
	{
		if (old_values[i] == 0)
		{
			*new_state = s_OldCPState;
			return;
		}
	}

	for (size_t i = 0; i < OLD_SAMPLE_QUEUE; i++)
	{
		control_pilot_state_t state = s_OldCPState;
		uint16_t sample = old_values[i];

		if (((sample) > STATEF_MIN_LEVEL) &&  (sample < STATEF_MAX_LEVEL))
		{
			state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_F;
		}
		else if ((sample > STATEA_MIN_LEVEL) &&  (sample < STATEA_MAX_LEVEL))
		{
			state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_A;
		}
		else if ((sample > STATEB_MIN_LEVEL) &&  (sample < STATEB_MAX_LEVEL))
		{
			state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_B;
		}
		else if ((sample > STATEC_MIN_LEVEL) &&  (sample < STATEC_MAX_LEVEL))
		{
			state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_C;
		}
		else if ((sample > STATED_MIN_LEVEL) &&  (sample < STATED_MAX_LEVEL))
		{
			state = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_D;
		}
		count_presence[state]++;
	}

	s_NewCPState = s_OldCPState;

	for (control_pilot_state_t st = CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_A;
			st <= CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_F; st++)
	{
		if (count_presence[st] > count_presence[s_NewCPState])
			s_NewCPState = st;
	}

	if(s_NewCPState != s_OldCPState)
	{
		*info = CP_INFOTYPE_STATE_CHANGED;
		if ((s_NewCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_B) && (s_OldCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_A))
		{
			*info |= CP_INFOTYPE_CAR_PLUGED_IN;
		}
		else if ((s_NewCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_A) &&
				((s_OldCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_B) || (s_OldCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_C)
						|| (s_OldCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_D)))
		{
			*info |= CP_INFOTYPE_CAR_REMOVED;
		}
		else if (((s_NewCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_C) || (s_NewCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_D))
			&& (s_OldCPState == CONTROL_PILOT_STATE_CONTROL_PILOT_STATE_B))
		{
			*info |= CP_INFOTYPE_CAR_POWER_REQUEST;
		}

		s_OldCPState = s_NewCPState;
	}

	*new_state = s_NewCPState;
}

