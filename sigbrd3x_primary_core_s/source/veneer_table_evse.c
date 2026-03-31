/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "veneer_table_evse.h"
#include "fsl_common.h"
#include "tzm_api.h"
#include <arm_cmse.h>
#include "multicore_comm.h"
#include "veneer_table.h"

extern void check_addres_range(void *addr, uint32_t size);

#define PWM_MIN_VALUE 0
#define PWM_MAX_VALUE 100
#define PWM_MS_MAX_VALUE 1000


/*******************************************************************************
 * EVSE API
 ******************************************************************************/

ns_func_t *set_event_function = NULL;

TZM_IS_NOSECURE_ENTRY void EVSE_Set_EventAsync_CbNS(ns_func_t *cb)
{
	set_event_function = cmse_nsfptr_create(cb);
}

void EVSE_Set_EventAsync_S(command_id_t event_id)
{
	if (cmse_is_nsfptr(set_event_function))
	{
		set_event_function(event_id);
	}
	else
	{
		/* Fail to send event */
	}
}
/*******************************************************************************
 * EVSE API
 ******************************************************************************/

TZM_IS_NOSECURE_ENTRY proximity_pilot_state_t EVSE_Get_ProximityPilot_NS(void)
{
	return get_proximity_pilot_state();
}
TZM_IS_NOSECURE_ENTRY control_pilot_state_t EVSE_Get_ControlPilot_NS(void)
{
	return get_control_pilot_state();
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_PWM_NS(pwm_value_t *pwm_value)
{
	if (pwm_value ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(pwm_value, sizeof(pwm_value_t));
	*pwm_value = get_pwm_raw_value();

	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_PWM_NS(pwm_value_t pwm_value)
{
	if ((pwm_value.pwm_value < PWM_MIN_VALUE) || (pwm_value.pwm_value > PWM_MAX_VALUE))
	{
		return kStatus_InvalidArgument;
	}

	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_PWM, (uint32_t)pwm_value.pwm_value) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}

	return kStatus_Success;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_PWM_Ms_NS(pwm_ms_value_t *pwm_value)
{
	if (pwm_value ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(pwm_value, sizeof(pwm_ms_value_t));
	*pwm_value = get_pwm_ms_raw_value();

	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_PWM_Ms_NS(pwm_ms_value_t pwm_value)
{
	if (pwm_value.pwm_value >  PWM_MS_MAX_VALUE)
		return kStatus_InvalidArgument;

	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_PWM_MS, pwm_value.pwm_value) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY control_pilot_value_t EVSE_Get_ControlPilotRawValue_NS(void)
{
	control_pilot_value_t control_pilot;
	control_pilot = get_control_pilot_raw_value();
	return control_pilot;
}

/*******************************************************************************
 * FuSa API
 ******************************************************************************/


TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_ClassB_Fault_DetailedNS(class_b_detailed_faults_t *classb_faults)
{
	if (classb_faults ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(classb_faults, sizeof(class_b_detailed_faults_t));
	get_classb_faults(classb_faults);
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_ClearFaultsNS()
{
	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_CLEAR_FAULTS, 0) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_App_Fault_DetailedNS(app_detailed_faults_t *app_faults)
{
	if (app_faults ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(app_faults, sizeof(app_detailed_faults_t));
	get_app_faults(app_faults);
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_FaultNS(fault_value_t *faults)
{
	if (faults ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(faults, sizeof(fault_value_t));
	*faults = get_fault_values();
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_GFCIPresent_NS(gfci_state_t *gfci_state)
{
	if (gfci_state ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(gfci_state, sizeof(gfci_state_t));

	*gfci_state = get_gfci_state();
	return kStatus_Success;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_Relay_NS(relay_state_t *relay_state)
{
	if (relay_state ==  NULL)
		return kStatus_InvalidArgument;

	check_addres_range(relay_state, sizeof(relay_state_t));

	*relay_state = get_relay_state();

	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_Relay_NS(relay_state_t relay_state)
{
	if ((RELAY_STATE_RELAY_OPEN != relay_state) && (RELAY_STATE_RELAY_CLOSED != relay_state))
	{
		return kStatus_InvalidArgument;
	}

	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_RELAY_STATE, relay_state) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}

	return kStatus_Success;
}

/* Not going to cover for now */
TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_PowerHighLimit_NS(power_high_limit_t *power_limit)
{
	if (power_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(power_limit, sizeof(power_high_limit_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t  EVSE_Get_PowerHighLimit_NS(power_high_limit_t *power_limit)
{
	if (power_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(power_limit, sizeof(power_high_limit_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_VoltageHighLimit_NS(voltage_high_limit_t *voltage_limit)
{
	if (voltage_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(voltage_limit, sizeof(voltage_high_limit_t));

	return kStatus_Fail;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_VoltageHighLimit_NS(voltage_high_limit_t *voltage_limit)
{
	if (voltage_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(voltage_limit, sizeof(voltage_high_limit_t));

	return kStatus_Fail;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_VoltageLowLimit_NS(voltage_low_limit_t *voltage_limit)
{
	if (voltage_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(voltage_limit, sizeof(voltage_low_limit_t));

	return kStatus_Fail;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_VoltageLowLimit_NS(voltage_low_limit_t *voltage_limit)
{
	if (voltage_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(voltage_limit, sizeof(voltage_low_limit_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_CurrentHighLimit_NS(current_high_limit_t *current_limit)
{
	if (current_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(current_limit, sizeof(current_high_limit_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_CurrentHighLimit_NS(current_high_limit_t *current_limit)
{
	if (current_limit == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(current_limit, sizeof(current_high_limit_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_NominalCurrent_NS(nominal_current_t *current)
{
	if (current == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(current, sizeof(nominal_current_t));

	return kStatus_Fail;
}
TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_NominalCurrent_NS(nominal_current_t *current)
{
	if (current == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(current, sizeof(nominal_current_t));

	return kStatus_Fail;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_Temperature_NS(temperature_t *tmp)
{
	if (tmp == NULL)
		return kStatus_InvalidArgument;

	check_addres_range(tmp, sizeof(temperature_t));
	*tmp = get_temperature();
	return kStatus_Success;
}


TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_ChargeProcessNS(charging_process_t charge)
{
	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_CHARGE_STATE, charge) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_ChargeProcessNS(charging_process_t *charge)
{
	if (charge == NULL)
		return kStatus_InvalidArgument;
	check_addres_range(charge, sizeof(charging_process_t));
	*charge = get_charging_state();
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Set_ChargeReadinessNS(allow_charge_t charge)
{
	if (Async_SendMulticoreMessage_Queue(COMMAND_ID_SET_ALLOW_CHARGE, charge) != 0)
	{
		/* failed to add it in the queue */
		return kStatus_Fail;
	}
	return kStatus_Success;
}

TZM_IS_NOSECURE_ENTRY status_t EVSE_Get_ChargeReadinessNS(allow_charge_t *charge)
{
	if (charge == NULL)
		return kStatus_InvalidArgument;
	check_addres_range(charge, sizeof(allow_charge_t));
	*charge = get_charge_readiness();
	return kStatus_Success;
}
