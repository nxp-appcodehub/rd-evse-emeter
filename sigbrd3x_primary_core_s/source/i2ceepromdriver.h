/*
 * Copyright (c) 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2021, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef _I2CEEPROMDRIVER_H
#define _I2CEEPROMDRIVER_H

#include "fsl_common.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* Macros related to EEPROM */
#define EEPROM_MAX_ADDR             0xFFFF
/** Page boundary for EEPROM */
#define PAGE_BITS                   7U
#define PAGE_BOUNDARY               (1<<PAGE_BITS)

#define I2C_BAUDRATE               100000U

#define EEPROM_I2C_MASTER ((LPI2C_Type *)EVSEEMETER_I2C_MASTER_BASE)

#define I2C_MASTER_SLAVE_ADDR_7BIT (0x50U | 0x0)  /* A2, A1, A0 = 000b */
#define EEPROM_DATA_LENGTH            128U

#define EEPROM_SIZE           	(512 * 1024)/8
#define EEPROM_PAGE_SIZE      	PAGE_BOUNDARY  /* 256 bytes*/

#define EEPROM_ENERGY_SAVE_OFFSET	0U
/*******************************************************************************
* Prototypes
******************************************************************************/
/*!
 *  @brief Writes NBytes bytes of data to I2C EEPROM.
 *  @param    i2c_instance : instance to i2c
 *  @param    ucslaveAddr : i2c slave address on this bus
 *  @parma	  Address : Address of the peripheral internal register
 *  @param    Buffer : pointer of data buffer
 *  @param    NBytes : Size of data buffer to be written to EEPROM
 *  @return   return : kStatus_Success if Successful write
 */
status_t EEPROMWrite(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NBytes);
/*!
 *  @brief Reads NBytes bytes of data from I2C EEPROM.
 *  @param    i2c_instance : instance to i2c
 *  @param    ucslaveAddr : i2c slave address on this bus
 *  @parma	  Address : Address of the peripheral internal register
 *  @param    Buffer : pointer of data buffer
 *  @param    NBytes : Size of data buffer to be written to EEPROM
 *  @return   return : kStatus_Success if Successful read
 */
status_t EEPROMRead(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NBytes);
#endif /*_I2CEEPROMDRIVER_H ends*/
