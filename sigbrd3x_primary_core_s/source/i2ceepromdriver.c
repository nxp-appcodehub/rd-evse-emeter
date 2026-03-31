/*
 * Copyright 2016-2021, 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "fsl_lpi2c.h"
#include "fsl_clock.h"
#include "i2ceepromdriver.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static status_t IICReadData(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NoOfBytes);
static status_t IICWriteData(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NoOfBytes);
/*******************************************************************************
 * Variables
 ******************************************************************************/
/** Defines NV memory address */
static uint32_t NVmemAddr = 0;

/** Defines page number */
static uint16_t PageNumber = 0;

/** Defines no. of bytes to write */
static uint16_t NoOfBytesWrite = 0;

/** Defines no. of bytes, pending */
static uint16_t NoOfBytesPending = 0;

/** Pointer to write buffer */
static uint8_t  *Buffer = NULL;

/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * @brief Writes NBytes bytes of data to I2C EEPROM.
 */
status_t EEPROMWrite(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t DstAddress, uint8_t *pucBuffer, uint16_t NBytes)
{
	status_t  ucReturnValue;

	NoOfBytesWrite = 0;
	NoOfBytesPending = NBytes;
	ucReturnValue = kStatus_Success;

	/* this check assumes NVMEM_FU_MAX_ADDR > NVMEM_MAX_ADDR */
	if ((DstAddress + NBytes) > (EEPROM_MAX_ADDR+1))
	{
		ucReturnValue = kStatus_OutOfRange;
		NoOfBytesPending = 0;
	}

	while (NoOfBytesPending != 0)
	{
		/* Increment the address */
		NVmemAddr = DstAddress + NoOfBytesWrite;
		Buffer = pucBuffer + NoOfBytesWrite;
		PageNumber = (uint16_t)(NVmemAddr / PAGE_BOUNDARY);

		/* Compute the number of bytes to be written in 1st
		 * write operation to EEPROM
		 */
		if ((((PageNumber + 1) * PAGE_BOUNDARY) - NVmemAddr) >= (NoOfBytesPending))
		{
			/* less than PAGE bytes */
			NoOfBytesWrite = NoOfBytesPending;

			for(int i = 0; i < NoOfBytesWrite; i++)
			{
				/* EEPROM byte write */
				ucReturnValue = IICWriteData(i2c_instance, ucslaveAddr, (NVmemAddr + i), (Buffer + i), 1U);
				SDK_DelayAtLeastUs(5000, SystemCoreClock);
			}
		}
		else
		{
			/* = PAGE bytes */
			NoOfBytesWrite = (uint16_t)((((PageNumber + 1) * PAGE_BOUNDARY)) - NVmemAddr);
			/* EEPROM page write */
			ucReturnValue = IICWriteData(i2c_instance, ucslaveAddr, NVmemAddr, Buffer, NoOfBytesWrite);
		}

		/* Manipulate the number of bytes has to be written */
		NoOfBytesPending -= NoOfBytesWrite;
		SDK_DelayAtLeastUs(5000, CLOCK_GetCoreSysClkFreq());
	}
	return ucReturnValue;
}

/*!
 * @brief Reads NBytes bytes of data from I2C EEPROM.
 */
status_t EEPROMRead(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t SrcAddress, uint8_t *pucBuffer, uint16_t NBytes)
{
	uint16_t i;
	uint16_t j;
	status_t ucReturnValue;

	if ((SrcAddress + NBytes) > (EEPROM_MAX_ADDR+1))
	{
		ucReturnValue = kStatus_OutOfRange;
	}
	else
	{
		/* Initiate the IIC read operation */
		ucReturnValue = IICReadData(i2c_instance, ucslaveAddr, SrcAddress,pucBuffer,NBytes);
		SDK_DelayAtLeastUs(5000, SystemCoreClock);

		ucReturnValue = kStatus_Success;
	}
	return ucReturnValue;
}

/*!
 * @brief Implements I2C read transaction to device.
 */
static status_t IICReadData(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NoOfBytes)
{
	uint16_t i;
	LPI2C_Type *const kLpi2cBases[] = LPI2C_BASE_PTRS;
	LPI2C_Type *base = kLpi2cBases[i2c_instance];
	status_t retVal;
	lpi2c_master_transfer_t masterXfer = {0};

	/* selective read (dummy write slave address) */
	masterXfer.slaveAddress   = ucslaveAddr;
	masterXfer.direction      = kLPI2C_Write;
	masterXfer.subaddress     = (uint32_t)Address;
	masterXfer.subaddressSize = 2U;
	masterXfer.data           = NULL;
	masterXfer.dataSize       = 0U;
	masterXfer.flags          = kLPI2C_TransferDefaultFlag;

#if 0
	retVal = LPI2C_MasterTransferNonBlocking(base, &s_m_handle, &masterXfer);
#else
	retVal = LPI2C_MasterTransferBlocking(base, &masterXfer);
#endif
	if (retVal != kStatus_Success)
	{
		return retVal;
	}

	/* immediate address read */
	/* subAddress = 0x01, data = g_master_rxBuff - read from slave.
	      start + slaveaddress(w) + subAddress + repeated start + slaveaddress(r) + rx data buffer + stop */
	masterXfer.slaveAddress   = ucslaveAddr;
	masterXfer.direction      = kLPI2C_Read;
	masterXfer.subaddress     = 0U; //(uint32_t)Address;
	masterXfer.subaddressSize = 0U; //2U;
	masterXfer.data           = Buffer;
	masterXfer.dataSize       = NoOfBytes;
	masterXfer.flags          = kLPI2C_TransferDefaultFlag;

	retVal = LPI2C_MasterTransferBlocking(base, &masterXfer);

	if (retVal != kStatus_Success)
	{
		return retVal;
	}

	return kStatus_Success;
}

/*!
 * @brief Implements write transaction to device.
 */
static status_t IICWriteData(uint8_t i2c_instance, uint8_t ucslaveAddr, uint32_t Address, uint8_t *Buffer, uint16_t NoOfBytes)
{
	LPI2C_Type *const kLpi2cBases[] = LPI2C_BASE_PTRS;
	LPI2C_Type *base = kLpi2cBases[i2c_instance];
	uint16_t i;
	status_t retVal;
	lpi2c_master_transfer_t masterXfer = {0};

	/* subAddress = 0x01, data = g_master_txBuff - write to slave.
	      start + slaveaddress(w) + subAddress + length of data buffer + data buffer + stop*/
	masterXfer.slaveAddress   = ucslaveAddr;
	masterXfer.direction      = kLPI2C_Write;
	masterXfer.subaddress     = (uint32_t)Address;
	masterXfer.subaddressSize = 2U;
	masterXfer.data           = Buffer;
	masterXfer.dataSize       = NoOfBytes;
	masterXfer.flags          = kLPI2C_TransferDefaultFlag;

	/* Send master non-blocking data to slave */
	retVal = LPI2C_MasterTransferBlocking(base, &masterXfer);

	if (retVal != kStatus_Success)
	{
		return retVal;
	}

	return kStatus_Success;
}
