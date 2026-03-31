/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

//******************************************************************************
//**** Constant definition file for PCA85176 external AD converter **************
//******************************************************************************
//******************************************************************************
//**** Device:    PCA85176                                                  ****
//**** Project:                                                             ****
//**** File:	  REG_PCA85176.inc                                          ****
//**** Version:	  0.0.1  02.12.2025                                         ****
//**** Author:	                       					    ****
//******************************************************************************

#ifndef _REG_PCA85176_H_
#define _REG_PCA85176_H_                   /**< Symbol preventing repeated inclusion */

//******************************************************************************
//**** PCA85176 Constants ******************************************************
//******************************************************************************
  //****************************************************************************
  //**** I2C adddres and "C" flag **********************************************
  //****************************************************************************
#define	PCA85176_DEV_ADR                0x38              //Device address  A[7:2] | A[SA0] = 0b0111 00SAR/W, for SA = "0"
#define	PCA85176_DEV_ADR_WR             0x70              //Device address, Write  A[7:2] | A[SA0] = 0b0111 00SAW, for SA = "0"
#define	PCA85176_DEV_ADR_RD             0x71              //Device address, Read  A[7:2] | A[SA0] = 0b0111 00SAR, for SA = "0"
#define	PCA85176_COMMAND                0x80              //"C" bit Nexl write will be Command 
#define	PCA85176_DATA                   0x00              //"C" bit Nexl write will be Data

//******************************************************************************
//**** Command Mode_Set ********************************************************
//******************************************************************************
  //****************************************************************************
  //**** Command bits definition ***********************************************
  //****************************************************************************
#define	PCA85176_MODESET_FIX            0x40             //Mandatory Fixed Value
#define	PCA85176_MODESET_E_EN           0x08             //Display Enable
#define	PCA85176_MODESET_E_DIS          0x00             //Display Enable
#define	PCA85176_MODESET_B_12           0x04             //Bias configuration
#define	PCA85176_MODESET_B_13           0x00             //Bias configuration
#define	PCA85176_MODESET_M_BP2          0x03             //Drive Mode selection
#define	PCA85176_MODESET_M_BP1          0x02             //Drive Mode selection
#define	PCA85176_MODESET_M_BP0          0x01             //Drive Mode selection
#define	PCA85176_MODESET_M_BP3          0x00             //Drive Mode selection

//******************************************************************************
//**** Command Load_Data_Pointer ***********************************************
//******************************************************************************
  //****************************************************************************
  //**** Command bits definition ***********************************************
  //****************************************************************************
#define	PCA85176_LOADDP_P               0x01             //Data Pointer, 6Bit value 0- 39 

//******************************************************************************
//**** Command Device_Select ***************************************************
//******************************************************************************
  //****************************************************************************
  //**** Command bits definition ***********************************************
  //****************************************************************************
#define	PCA85176_DEVSEL_FIX             0x60             //Mandatory Fixed Value
#define	PCA85176_DEVSEL_ADDR            0x01             //Device select address, 3Bit value 0 - 7

//******************************************************************************
//**** Command Bank_Select *****************************************************
//******************************************************************************
  //****************************************************************************
  //**** Command bits definition ***********************************************
  //****************************************************************************
#define	PCA85176_BANKSEL_FIX            0x78             //Mandatory Fixed Value
#define	PCA85176_BANKSEL_I_ROW2         0x02             //Input Bank selection, Rows 2 and 3
#define	PCA85176_BANKSEL_I_ROW0         0x00             //Input Bank selection, Rows 0 and 1
#define	PCA85176_BANKSEL_O_ROW2         0x01             //Output Bank selection, Rows 2 and 3
#define	PCA85176_BANKSEL_O_ROW0         0x00             //Output Bank selection, Rows 0 and 1

//******************************************************************************
//**** Command Blink_Select ****************************************************
//******************************************************************************
  //****************************************************************************
  //**** Command bits definition ***********************************************
  //****************************************************************************
#define	PCA85176_BLINKSEL_FIX           0x70             //Mandatory Fixed Value
#define	PCA85176_BLINKSEL_AB_RAM        0x04             //Blink Mode selection
#define	PCA85176_BLINKSEL_AB_NB         0x00             //Blink Mode selection
#define	PCA85176_BLINKSEL_BF_3          0x03             //Blink Frequency selection
#define	PCA85176_BLINKSEL_BF_2          0x02             //Blink Frequency selection
#define	PCA85176_BLINKSEL_BF_1          0x01             //Blink Frequency selection
#define	PCA85176_BLINKSEL_BF_OFF        0x00             //Blink Frequency selection

#endif  /* _REG_PCA85176_H_ */
