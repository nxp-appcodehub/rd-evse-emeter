/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "FuSa_primary.h"
#include "FuSa_control.h"
#include "iec60730b_types.h"

/*!
 * @brief  Checks if the input value exceeds or equals a threshold and sets a fault flag if true.
 *
 * This function compares the given value against a specified threshold. If the value is greater than
 * or equal to the threshold, it sets the fault flag to a predefined global fault code and returns TRUE.
 * Otherwise, it returns FALSE. A null pointer check is recommended for the fault parameter.
 *
 * @param[in]  value     The input value to be checked.
 * @param[in]  threshold The threshold to compare against.
 * @param[out] fault     Pointer to a variable where the fault code will be set if the check fails.
 *
 * @return TRUE if value >= threshold and fault is set; FALSE otherwise.
 */
bool FuSaCheckLevelHi(int16_t value, int16_t threshold, uint32_t *fault)
{
	if (fault == NULL)
	{
		return FALSE;
	}

	if (value >= threshold)
	{
		*fault = FS_GLOBAL_FAULT;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/*!
 * @brief  Checks if the input value exceeds or equals a threshold and sets a fault flag if true.
 *
 * This function compares the given value against a specified threshold. If the value is greater than
 * or equal to the threshold, it sets the fault flag to a predefined global fault code and returns TRUE.
 * Otherwise, it returns FALSE. A null pointer check is recommended for the fault parameter.
 *
 * @param[in]  value     The input value to be checked.
 * @param[in]  threshold The threshold to compare against.
 * @param[out] fault     Pointer to a variable where the fault code will be set if the check fails.
 *
 * @return TRUE if value >= threshold and fault is set; FALSE otherwise.
 */
bool FuSaCheckLevelHi32(int32_t value, int32_t threshold, uint32_t *fault)
{
	if (fault == NULL)
	{
		return FALSE;
	}

	if (value >= threshold)
	{
		*fault = FS_GLOBAL_FAULT;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/*!
 * @brief  Checks if the input value is below a threshold and sets a fault flag if true.
 *
 * This function compares the given value against a specified threshold. If the value is less than
 * the threshold, it sets the fault flag to a predefined global fault code and returns TRUE.
 * Otherwise, it returns FALSE. A null pointer check is recommended for the fault parameter.
 *
 * @param[in]  value     The input value to be checked.
 * @param[in]  threshold The threshold to compare against.
 * @param[out] fault     Pointer to a variable where the fault code will be set if the check fails.
 *
 * @return TRUE if value < threshold and fault is set; FALSE otherwise.
 */

bool FuSaCheckLevelLo(int16_t value, int16_t threshold, uint32_t *fault)
{
	if (fault == NULL)
	{
		return FALSE;
	}

	if (value < threshold)
	{
		*fault = FS_GLOBAL_FAULT;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/*!
 * @brief  Checks if the input value is not equal to a threshold and sets a fault flag if true.
 *
 * This function compares the given value against a specified threshold. If the value is not equal
 * to the threshold, it sets the fault flag to a predefined global fault code and returns TRUE.
 * Otherwise, it returns FALSE.
 *
 * @param[in]  value     The input value to be checked.
 * @param[in]  threshold The threshold to compare against.
 * @param[out] fault     Pointer to a variable where the fault code will be set if the check fails.
 *
 * @return TRUE if value != threshold and fault is set; FALSE otherwise.
 */

bool FuSaCheckLevelEq(int16_t value, int16_t threshold, uint32_t *fault)
{
	if (fault == NULL)
	{
		return FALSE;
	}

	if (value != threshold)
	{
		*fault = FS_GLOBAL_FAULT;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
