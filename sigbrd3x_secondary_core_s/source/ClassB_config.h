/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef CLASSB_CONFIG_H_
#define CLASSB_CONFIG_H_

#include "fsl_common.h"

/* Enable/disable tests */
#define	AR_FUSA_ENABLE				1
#define SAFE_STATE_LOOP_ENABLE		0
#define	FLASH_TEST_ENABLE			1
#define	RAM_TEST_ENABLE				1
#define	RAM_STACK_TEST_ENABLE		1
#define	STACK_TEST_ENABLE			1
#define	CLOCK_TEST_ENABLE			1
#define	INTM_RESET_ENABLE			0
#define	INTM_ENABLE					1
#define	FREQME_RESET_ENABLE			0
#define	MAIN_FLOW_ENABLE			1
#define	FAST_LOOP_FLOW_ENABLE		1
#define	SLOW_LOOP_FLOW_ENABLE		1
#define	WD_RESET_ENABLE				0
#define	PWM_FAULT_FI_ENABLE			1
#define GFCI_TEST_ENABLE			1
#define HEARTBEAT_TEST_ENABLE       0
#define UNDERVOLTAGE_TEST_ENABLE	0
#define TEMPERATURE_TEST_ENABLE     1


/* Safety sections */
#define SAFETY_FUNC_LOC 	__attribute__((section(".safety_func_section")))
#define VAR_BSS_LOC 		__attribute__((section(".safety_var_bss_section")))
#define VAR_DATA_LOC 		__attribute__((section(".safety_var_data_section")))
#define VAR_NO_INIT_LOC  	__attribute__((section(".safety_var_no_init_section")))
#define VAR_WD_NOINIT_LOC  	__attribute__((section(".safety_var_wd_noinit")))
#define RAM_BACKUP_LOC 		__attribute__((used, section(".ram_backup_section")))
#define IMAGE_RAM_LOC 		__attribute__((used, section(".flash_crc_section")))


#define FS_FLASH_INITAL_VAL	(0xFFFFFFFFU)
#define FS_DATA_INITAL_VAL	(0xEEEEEEEEU)

/* FLASH test macros */
#define HW_FLASH_TEST             	0		/* Use HW = 1, SW = 0  flash TEST */
#define FLASH_TEST_BLOCK_SIZE     	0x20
#define CRC_BASE                  	CRC0_BASE
#define FLASH_TEST_CONDITION_SEED	0x0000 	/* 0xFFFFFFFF CRC32, 0x0000 CRC16 */
#define CRC_POLY					0x00001021

/* RAM test macros */
#define RAM_TEST_BACKUP_SIZE  	0x20
#define RAM_TEST_BLOCK_SIZE 	0x4

/* STACK test macros */
#define STACK_TEST_PATTERN 		0x77776666

/* CLOCK test macros */
#define CLOCK_TEST_HI_LIM 		13000U
#define CLOCK_TEST_LO_LIM 		11000U

#define FUSA_ISR_X_CHECK_HI_LIM		11
#define FUSA_ISR_X_CHECK_LO_LIM		9

#define COMM_TIMEOUT				3000
#define HEARTBEAT_TIMEOUT_HI_LIM	(COMM_TIMEOUT/1000 * APP_DEFAULT_CPPWM_FREQUENCY)
#define TEMP_TIMEOUT_HI_LIM         (COMM_TIMEOUT/1000 * APP_DEFAULT_CPPWM_FREQUENCY)

#endif /* CLASSB_CONFIG_H_ */
