/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _VENEER_TABLE_EVSE_H
#define _VENEER_TABLE_EVSE_H

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#include "evse_defines.pb.h"
#include "metrology_defines.pb.h"
#include "types.pb.h"
#include "fsl_common.h"

typedef void __attribute__((cmse_nonsecure_call)) ns_func_t(command_id_t event_id);

void EVSE_Set_EventAsync_CbNS(ns_func_t *cb);
void EVSE_Set_EventAsync_S(command_id_t event_id);

/*******************************************************************************
 * EVSE API
 ******************************************************************************/
/* Getter for Control Pilot, Proximity Pilot state*/
proximity_pilot_state_t EVSE_Get_ProximityPilot_NS(void);
control_pilot_state_t EVSE_Get_ControlPilot_NS(void);
control_pilot_value_t EVSE_Get_ControlPilotRawValue_NS(void);

/* Getter and Setter for Control Pilot pwm */
status_t EVSE_Get_PWM_NS(pwm_value_t *pwm_value);
status_t EVSE_Set_PWM_NS(pwm_value_t pwm_value);
status_t EVSE_Get_PWM_Ms_NS(pwm_ms_value_t *pwm_value);
status_t EVSE_Set_PWM_Ms_NS(pwm_ms_value_t pwm_value);

/*******************************************************************************
 * FuSa API
 ******************************************************************************/
/* Getter for FuSa faults */
status_t EVSE_ClearFaultsNS();
status_t EVSE_Get_ClassB_Fault_DetailedNS(class_b_detailed_faults_t *classb_faults);
status_t EVSE_Get_App_Fault_DetailedNS(app_detailed_faults_t *app_faults);
status_t EVSE_Get_FaultNS(fault_value_t *faults);
status_t EVSE_Get_GFCIPresent_NS(gfci_state_t *gfci_state);

/* Getter and Setter for Power limits, Current Limits, Voltage Limits */
status_t EVSE_Set_PowerHighLimit_NS(power_high_limit_t *power_limit);
status_t  EVSE_Get_PowerHighLimit_NS(power_high_limit_t *power_limit);
status_t EVSE_Set_VoltageHighLimit_NS(voltage_high_limit_t *voltage_limit);
status_t EVSE_Get_VoltageHighLimit_NS(voltage_high_limit_t *voltage_limit);
status_t EVSE_Set_VoltageLowLimit_NS(voltage_low_limit_t *voltage_limit);
status_t EVSE_Get_VoltageLowLimit_NS(voltage_low_limit_t *voltage_limit);
status_t EVSE_Set_CurrentHighLimit_NS(current_high_limit_t *current_limit);
status_t EVSE_Get_CurrentHighLimit_NS(current_high_limit_t *current_limit);
status_t EVSE_Set_NominalCurrent_NS(nominal_current_t *current);
status_t EVSE_Get_NominalCurrent_NS(nominal_current_t *current);
status_t EVSE_Get_Temperature_NS(temperature_t *tmp);

/* Getter and Setter for Charge process */
status_t EVSE_Get_Relay_NS(relay_state_t *relay_state);
status_t EVSE_Set_Relay_NS(relay_state_t relay_state);
status_t EVSE_Get_ChargeReadinessNS(allow_charge_t *charge);
status_t EVSE_Set_ChargeReadinessNS(allow_charge_t charge);
status_t EVSE_Set_ChargeProcessNS(charging_process_t charge);
status_t EVSE_Get_ChargeProcessNS(charging_process_t *charge);



#if defined(__cplusplus)
}
#endif

#endif /* _VENEER_TABLE_EVSE_H */
