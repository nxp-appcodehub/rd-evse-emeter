/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef _PCA85176_H
#define _PCA85176_H

#include "reg_pca85176.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* LCD initialization constant */
#define LCD_INIT_MODE           ( PCA85176_COMMAND | PCA85176_MODESET_FIX | PCA85176_MODESET_E_EN | PCA85176_MODESET_B_12 | PCA85176_MODESET_M_BP3 )

#define LCD_INIT_DP0            ( PCA85176_DATA | 0x00 )

#define LCD_INIT_DA             ( PCA85176_COMMAND | PCA85176_DEVSEL_FIX | 0x00 )

#define LCD_INIT_BANK           ( PCA85176_COMMAND | PCA85176_BANKSEL_FIX | PCA85176_BANKSEL_I_ROW0 | PCA85176_BANKSEL_O_ROW0 )

#define LCD_INIT_BLINK          ( PCA85176_COMMAND | PCA85176_BLINKSEL_FIX | PCA85176_BLINKSEL_AB_NB | PCA85176_BLINKSEL_BF_OFF )

/* LCD data bytes for write constant */
#define LCD_NO_DATA_BYTES       17                                              /* No of data bytes per one LCD write */

/* LCD number position constant in LCD driver data buffer, Big segments, Number_0 is numeral highest weight */
#define LCD_BNUM_POS0           0x01                                            /* Position in data buffer, Xxxxxxxx */
#define LCD_BNUM_POS1           0x02                                            /* Position in data buffer, xXxxxxxx */
#define LCD_BNUM_POS2           0x03                                            /* Position in data buffer, xxXxxxxx */
#define LCD_BNUM_POS3           0x04                                            /* Position in data buffer, xxxXxxxx */
#define LCD_BNUM_POS4           0x05                                            /* Position in data buffer, xxxxXxxx */
#define LCD_BNUM_POS5           0x06                                            /* Position in data buffer, xxxxxXxx */
#define LCD_BNUM_POS6           0x07                                            /* Position in data buffer, xxxxxxXx */
#define LCD_BNUM_POS7           0x08                                            /* Position in data buffer, xxxxxxxX */

/* LCD number position constant in LCD driver data buffer, Small segments, Number_0 is numeral highest weight */
#define LCD_SNUM_POS0           0x10                                            /* Position in data buffer, Xxxxx */
#define LCD_SNUM_POS1           0x0F                                            /* Position in data buffer, xXxxx */
#define LCD_SNUM_POS2           0x0E                                            /* Position in data buffer, xxXxx */
#define LCD_SNUM_POS3           0x0D                                            /* Position in data buffer, xxxXx */
#define LCD_SNUM_POS4           0x0C                                            /* Position in data buffer, xxxxX */

/* Phase for LCD decoding */
#define LCD_L1                  0x00                                            /* Code for phase L1 */
#define LCD_L2                  0x01                                            /* Code for phase L2 */
#define LCD_L3                  0x02                                            /* Code for phase L3 */

/* Phase for LCD decoding */
#define LCD_PL1                 0x00                                            /* Code for active power phase L1 */
#define LCD_QL1                 0x01                                            /* Code for reactive power phase L1 */
#define LCD_SL1                 0x02                                            /* Code for apparent power phase L1 */
#define LCD_PL2                 0x03                                            /* Code for active power phase L2 */
#define LCD_QL2                 0x04                                            /* Code for reactive power phase L2 */
#define LCD_SL2                 0x05                                            /* Code for apparent power phase L2 */
#define LCD_PL3                 0x06                                            /* Code for active power phase L3 */
#define LCD_QL3                 0x07                                            /* Code for reactive power phase L3 */
#define LCD_SL3                 0x08                                            /* Code for apparent power phase L3 */

#define DIM(x)          (sizeof(x)/sizeof(x[0]))
/*******************************************************************************
 * Variables
 ******************************************************************************/
/* I2C LCD data buffers */
extern uint8_t g_master_LcdRAMBuff[LCD_NO_DATA_BYTES];
extern uint8_t g_lcd_raw_Buf[2*LCD_NO_DATA_BYTES];
/*******************************************************************************
* Prototypes
******************************************************************************/
extern void LCD_Init(void);
extern void LCD_irms(double irms, uint8_t phase);
extern void LCD_urms(double urms, uint8_t phase);
extern void LCD_pwr(double pwr, uint8_t pwrphase);
extern void LCD_Energy(uint32_t energy, uint8_t index);
extern void LCD_frequency(double freq);
extern void LCD_temparature(double temparature);
extern void LCD_date(uint16_t year, uint8_t month, uint8_t day);
extern void LCD_time(uint8_t hour, uint8_t minute, uint8_t second);
#endif /*_I2CEEPROMDRIVER_H ends*/
