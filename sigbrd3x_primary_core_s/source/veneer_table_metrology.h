/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _VENEER_TABLE_METROLOGY_H
#define _VENEER_TABLE_METROLOGY_H

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#include "metrology_defines.pb.h"

/*******************************************************************************
 * API
 ******************************************************************************/

/**
 * @brief Get power direction for all phases
 * @param power_direction Pointer to store power direction information
 */
void Metrology_Get_PowerDirection_NS(power_direction_t *power_direction);

/**
 * @brief Get RMS voltage values for all three phases
 * @param VL1 Pointer to store L1 phase voltage RMS value
 * @param VL2 Pointer to store L2 phase voltage RMS value
 * @param VL3 Pointer to store L3 phase voltage RMS value
 */
void Metrology_Get_VoltageRMS_NS(double *VL1, double *VL2, double *VL3);

/**
 * @brief Get RMS current values for all three phases
 * @param IL1 Pointer to store L1 phase current RMS value
 * @param IL2 Pointer to store L2 phase current RMS value
 * @param IL3 Pointer to store L3 phase current RMS value
 */
void Metrology_Get_CurrentRMS_NS(double *IL1, double *IL2, double *IL3);

/**
 * @brief Get active power values for all three phases
 * @param P1 Pointer to store L1 phase active power value
 * @param P2 Pointer to store L2 phase active power value
 * @param P3 Pointer to store L3 phase active power value
 */
void Metrology_Get_ActivePower_NS(double *P1, double *P2, double *P3);

/**
 * @brief Get apparent power values for all three phases
 * @param S1 Pointer to store L1 phase apparent power value
 * @param S2 Pointer to store L2 phase apparent power value
 * @param S3 Pointer to store L3 phase apparent power value
 */
void Metrology_Get_ApparentPower_NS(double *S1, double *S2, double *S3);

/**
 * @brief Get reactive power values for all three phases
 * @param Q1 Pointer to store L1 phase reactive power value
 * @param Q2 Pointer to store L2 phase reactive power value
 * @param Q3 Pointer to store L3 phase reactive power value
 */
void Metrology_Get_ReactivePower_NS(double *Q1, double *Q2, double *Q3);

/**
 * @brief Get frequency measurement
 * @param p_freq Pointer to store frequency value
 */
void Metrology_Get_Frequency_NS(double *p_freq);

/**
 * @brief Get active energy import value
 * @param whi Pointer to store active energy import value in Wh
 */
void Metrology_Get_EnergyActiveImport_NS(uint32_t *whi);

/**
 * @brief Get active energy export value
 * @param whe Pointer to store active energy export value in Wh
 */
void Metrology_Get_EnergyActiveExport_NS(uint32_t *whe);

/**
 * @brief Get reactive energy import value
 * @param varhi Pointer to store reactive energy import value in VARh
 */
void Metrology_Get_EnergyReactiveImport_NS(uint32_t *varhi);

/**
 * @brief Get reactive energy export value
 * @param varhe Pointer to store reactive energy export value in VARh
 */
void Metrology_Get_EnergyReactiveExport_NS(uint32_t *varhe);

/**
 * @brief Get total active energy value
 * @param wh Pointer to store total active energy value in Wh
 */
void Metrology_Get_EnergyActiveTotal_NS(uint32_t *wh);

/**
 * @brief Get total reactive energy value
 * @param varh Pointer to store total reactive energy value in VARh
 */
void Metrology_Get_EnergyReactiveTotal_NS(uint32_t *varh);

/**
 * @brief Update AC mains state
 * @param ac_mains_on_detected Boolean flag indicating if AC mains is detected as on
 */
void Update_ACMainsStateNS(bool ac_mains_on_detected);

#if defined(__cplusplus)
}
#endif

#endif /* _VENEER_TABLE_METROLOGY_H */
