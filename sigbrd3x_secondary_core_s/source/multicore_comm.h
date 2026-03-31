/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MULTICORE_COMM_H_
#define MULTICORE_COMM_H_

#include "evse_defines.pb.h"
#include "types.pb.h"

/**
 * @brief Sets the state of the relay.
 *
 * @param state The desired relay state.
 */
void EVSE_Set_Relay_State(const relay_state_t state);

/**
 * @brief Updates the charging state machine with a new state.
 *
 * @param new_charging_state The new charging process state.
 */
void EVSE_ChargingStateMachine(const charging_process_t new_charging_state);

/**
 * @brief Sets the temperature value for the EVSE system.
 *
 * @param tmp The temperature value in degrees raw samples
 */
void EVSE_Set_Temperature(const uint16_t tmp);

/**
 * @brief Sets the charge readiness status.
 *
 * @param charge_readiness Indicates whether charging is allowed.
 */
void EVSE_Set_ChargeReadines(const allow_charge_t charge_readiness);

/**
 * @brief Sets the Ground Fault Circuit Interrupter (GFCI) state.
 *
 * @param gfci_state The current GFCI state.
 */
void EVSE_Set_GFCI_State(const uint32_t gfci_state);

/**
 * @brief Sets fault values for Class B and application-specific faults.
 *
 * @param classB_faults Bitmask representing Class B faults.
 * @param app_faults Bitmask representing application-specific faults.
 */
void EVSE_Set_Fault_Values(const uint32_t classB_faults, const uint32_t app_faults);

/**
 * @brief Sets the raw PWM (Pulse Width Modulation) value as a float.
 *
 * @param value The raw PWM value, typically between 0.0 and 100.0 representing duty cycle percentage.
 */
void EVSE_Set_PWM_Raw_Value(const float value);

/**
 * @brief Sets the raw PWM value in milliseconds.
 *
 * @param value The PWM value in milliseconds, representing pulse duration.
 */
void EVSE_Set_PWM_MS_Raw_Value(const uint32_t value);

/**
 * @brief Sets the raw Control Pilot (CP) signal value.
 *
 * @param cp_value Raw CP signal value.
 */
void EVSE_Set_CP_Raw(const uint32_t cp_value);

/**
 * @brief Sets the interpreted Control Pilot (CP) state.
 *
 * @param cp_state The current CP state.
 */
void EVSE_Set_CP_State(const control_pilot_state_t cp_state);

/**
 * @brief Sets the interpreted Proximity Pilot (PP) state.
 *
 * @param pp_state The current PP state.
 */
void EVSE_Set_PP_State(const proximity_pilot_state_t pp_state);

/**
 * @brief Sends a command and associated data to another core asynchronously.
 *
 * @param cmd_id The command identifier.
 * @param data The data to be sent with the command.
 */
void Async_SendMulticoreMessage(command_id_t cmd_id, uint32_t data);

/**
 * @brief Initializes multicore communication mechanisms.
 */
void Init_MulticoreCommunication();

#endif /* MULTICORE_COMM_H_ */
