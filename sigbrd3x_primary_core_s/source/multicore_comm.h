/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MULTICORE_COMM_H_
#define MULTICORE_COMM_H_

#include "evse_defines.pb.h"
#include "types.pb.h"

/* Getter API */
void get_classb_faults(class_b_detailed_faults_t *classb_faults);
void get_app_faults(app_detailed_faults_t *app_faults);
charging_process_t get_charging_state(void);
allow_charge_t get_charge_readiness(void);
temperature_t get_temperature(void);
control_pilot_state_t get_control_pilot_state(void);
control_pilot_value_t get_control_pilot_raw_value(void);
proximity_pilot_state_t get_proximity_pilot_state(void);
gfci_state_t get_gfci_state(void);
fault_value_t get_fault_values(void);
pwm_value_t get_pwm_raw_value(void);
pwm_ms_value_t get_pwm_ms_raw_value(void);
relay_state_t get_relay_state(void);

/* Multicore Communication API */
/* Add cmd in a queue that will be executed on the main secured thread */
int Async_SendMulticoreMessage_Queue(command_id_t cmd_id, uint32_t data);

/* Send the message directly. RPMSG is not thread safe so there is a risk if called from IRQ */
void Async_SendMulticoreMessage(command_id_t cmd_id, uint32_t data);

/* Send all the element from the Queue. Should be called only from the main space */
void MulticoreCommunication_Process(void);
void Init_MulticoreCommunication(void);

#endif /* MULTICORE_COMM_H_ */
