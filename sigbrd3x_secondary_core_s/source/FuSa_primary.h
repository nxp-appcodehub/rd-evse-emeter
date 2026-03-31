/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FUSA_PRIMARY_H_
#define FUSA_PRIMARY_H_

#include "fsl_common.h"



bool FuSaCheckLevelHi(int16_t value, int16_t threshold, uint32_t *fault);
bool FuSaCheckLevelLo(int16_t value, int16_t threshold, uint32_t *fault);
bool FuSaCheckLevelEq(int16_t value, int16_t threshold, uint32_t *fault);

bool FuSaCheckLevelHi32(int32_t value, int32_t threshold, uint32_t *fault);


#endif /* FUSA_PRIMARY_H_ */
