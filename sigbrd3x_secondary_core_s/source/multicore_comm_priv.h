/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MULTICORE_COMM_PRIV_H_
#define MULTICORE_COMM_PRIV_H_

#include "evse_defines.pb.h"
#include "types.pb.h"

#define SH_MEM_TOTAL_SIZE (0x1800U)

/**
 * @brief Packed and 4-byte aligned structure representing the complete EVSE (Electric Vehicle Supply Equipment) state.
 *
 * This structure aggregates all relevant runtime data for the EVSE system, including control and proximity pilot states,
 * fault indicators, temperature, relay status, and charging process state. It is designed for efficient inter-core or
 * inter-module communication.
 */
typedef struct __attribute__((packed, aligned(4))) EVSE_data
{
    control_pilot_state_t control_pilot_state;     /**< Current state of the Control Pilot (CP) signal. */
    control_pilot_value_t control_pilot_raw_value; /**< Raw analog value of the CP signal. */
    proximity_pilot_state_t proximity_pilot_state; /**< Current state of the Proximity Pilot (PP) signal. */
    gfci_state_t gfci_state;                       /**< Ground Fault Circuit Interrupter (GFCI) state. */
    fault_value_t fault_values;                    /**< Bitmask or structure representing current fault conditions. */
    pwm_value_t pwm_raw_value;                     /**< Raw PWM duty cycle value (e.g., percentage). */
    pwm_ms_value_t pwm_ms_raw_value;               /**< PWM pulse width in milliseconds. */
    relay_state_t relay_state;                     /**< Current state of the relay (open, closed). */
    temperature_t temperature;                     /**< Measured temperature value. */
    allow_charge_t allow_charge;                   /**< Indicates whether charging is allowed. */
    charging_process_t charge_state;               /**< Current state of the charging process. */
    /* faults */
    class_b_detailed_faults_t classb_faults;
    app_detailed_faults_t app_faults;
} EVSE_DATA_T, *EVSE_DATA_PTR;

typedef struct __attribute__((packed, aligned(4)))  multicore_message
{
	command_id_t cmd_id;
    uint32_t DATA;
} multicore_message_t, *multicore_message_ptr_t;

#endif /* MULTICORE_COMM_PRIV_H_ */
