/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "fsl_lpi2c.h"
#include "pca85176.h"
#include "reg_pca85176.h"
#include "lcdglass_fpt12597.h"
#include "veneer_table.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define LCD_I2C_MASTER ((LPI2C_Type *)LPI2C7_BASE)
#define I2C_MASTER_SLAVE_ADDR_7BIT (0x38U | 0x0)  /* A2, A1, A0 = 000b */

#define LCD_INIT_DATA_BYTES 2U
/*******************************************************************************
 * Prototypes
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/
const uint8_t LCD_BIG_NUMBERS[10]   = { NUMB_0, NUMB_1, NUMB_2, NUMB_3, NUMB_4, NUMB_5, NUMB_6, NUMB_7, NUMB_8, NUMB_9 };
const uint8_t LCD_SMALL_NUMBERS[10] = { NUMS_0, NUMS_1, NUMS_2, NUMS_3, NUMS_4, NUMS_5, NUMS_6, NUMS_7, NUMS_8, NUMS_9 };

uint8_t g_master_LcdBuff[LCD_NO_DATA_BYTES];

extern volatile bool g_MagTamper;

/*******************************************************************************
 * Code
 ******************************************************************************/
/*!
 * brief Initialise LCD driver.
 *
 */
int8_t LCD_I2C_InitReg(LPI2C_Type *base, void *Buff, uint8_t byteCount)
{
	i2c_data_t i2c_data = {
			.base = base,
			.deviceAddress = PCA85176_DEV_ADR,
			.dpAddress = 0,
			.Buff = Buff,
			.bytecount = byteCount
	};
	return LCD_I2C_InitReg_NSE(&i2c_data);
}

/*!
 * brief Write LCD Data to driver.
 *
 */
int8_t LCD_I2C_Write(LPI2C_Type *base, uint8_t dpAddress, void *Buff, uint8_t byteCount)
{
	i2c_data_t i2c_data = {
			.base = base,
			.deviceAddress = PCA85176_DEV_ADR,
			.dpAddress = dpAddress,
			.Buff = Buff,
			.bytecount = byteCount
	};
	return LCD_I2C_Write_NSE(&i2c_data);
}

void LCD_Init(void)
{
	/* Initialize PCA85176 w/o blinking */
	g_master_LcdBuff[0] = LCD_INIT_MODE;

	LCD_I2C_InitReg(LCD_I2C_MASTER, g_master_LcdBuff, LCD_INIT_DATA_BYTES-1);

	/* All segments OFF */
	for (int i = 0; i <LCD_NO_DATA_BYTES; i++)
	{
		g_master_LcdBuff[i] = 0x00;
	}

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

/*!
 * Convert double float RMS current value to LCD format.
 * Set OBIS for RMS current.
 * Set Symbols for RMS curent
 *
 * Input:       irms,  input current float double
 *              *Buff, data buffer for LCD
 *              phase, 0x00U is phase L1
 *              phase, 0x01U is phase L2
 *              phase, 0x02U is phase L3
 *              phase, 0x03U - 0xFFU is phase L1
 */
void LCD_irms(double irms, uint8_t phase)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	/* Convert double float to fix format, xxx.xxx * 1000 = xxx xxx Irms */
	u32_work_a = (uint32_t)(irms * 1000.000);

	/* Convert double float to LCD`s format xxx xxx Irms */
	u32_work_b = (u32_work_a / 100000);                  /* Separation Xxx.xxx Irms */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 100000);     /* Decrease number*/
	u32_work_b = (u32_work_a / 10000);                   /* Separation xXx.xxx Irms */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 10000);      /* Decrease number*/
	u32_work_b = (u32_work_a / 1000);                    /* Separation xxX.xxx Irms */
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 1000);       /* Decrease number*/
	u32_work_b = (u32_work_a / 100);                     /* Separation xxx.Xxx Irms */
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 100);        /* Decrease number */
	u32_work_b = (u32_work_a / 10);                      /* Separation xxx.xXx Irms */
	g_master_LcdBuff[LCD_BNUM_POS6] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);      /* Separation xxx.Xxx Irms */
	g_master_LcdBuff[LCD_BNUM_POS7] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add decimal point */
	g_master_LcdBuff[LCD_BNUM_POS4] = ( g_master_LcdBuff[LCD_BNUM_POS4] | SEGMENT_D8 );

	/* Set unit "A" */
	g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 );

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS0] = NUMB_SPACE;
	g_master_LcdBuff[LCD_BNUM_POS1] = NUMB_SPACE;

	/* Set OBIS code */
	switch (phase)
	{
	case LCD_L1:
	{
		/* OBIS RMS Current L1 */
		g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_3;
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L1" */
		g_master_LcdBuff[10]           |= SEGMENT_L1;
		break;
	}

	case LCD_L2:
	{
		/* OBIS RMS Current L2 */
		g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_5;
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L2" */
		g_master_LcdBuff[10]           |= SEGMENT_L2;
		break;
	}

	case LCD_L3:
	{
        /* OBIS RMS Current L3 */
        g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
        g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_7;
        g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
        g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
        g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L3" */
		g_master_LcdBuff[10]           |= SEGMENT_L3;
		break;
	}

	default:
	{
		/* OBIS RMS Current L1 */
		g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_3;
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L1" */
		g_master_LcdBuff[10]           |= SEGMENT_L1;
		break;
	}
	}

	g_master_LcdBuff[0]  = NUMB_SPACE;
	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[11] = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

/*!
 * Convert double float RMS voltage value to LCD format.
 * Set OBIS for RMS voltage.
 * Set Symbols for RMS votage
 *
 * Input:       urms,  input voltage float double
 *              *Buff, data buffer for LCD
 *              phase, 0x00U is phase L1
 *              phase, 0x01U is phase L2
 *              phase, 0x02U is phase L3
 *              phase, 0x03U - 0xFFU is phase L1
 */
void LCD_urms(double urms, uint8_t phase)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	/* Convert double float to fix format, xxx.x * 10 = xxxx Vrms */
	u32_work_a = (uint32_t)(urms * 10.000);

	/* Convert double float to LCD`s format xxx.x Vrms */
	u32_work_b = (u32_work_a / 1000);                   /* Separation Xxx.x Vrms */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 1000);      /* Decrease number*/
	u32_work_b = (u32_work_a / 100);                    /* Separation xXx.x Vrms */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 100);       /* Decrease number*/
	u32_work_b = (u32_work_a / 10);                     /* Separation xxX.x Vrms */
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);        /* Separation xxx.X Vrms */
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add decimal point */
	g_master_LcdBuff[LCD_BNUM_POS4] = ( g_master_LcdBuff[LCD_BNUM_POS4] | SEGMENT_D8 );

	/* Set unit "V" */
	g_master_LcdBuff[11]            = SEGMENT_S23;

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS0] = NUMB_SPACE;
	g_master_LcdBuff[LCD_BNUM_POS1] = NUMB_SPACE;
	g_master_LcdBuff[LCD_BNUM_POS6] = NUMB_SPACE;
	g_master_LcdBuff[LCD_BNUM_POS7] = NUMB_SPACE;

	 /* Set OBIS code */
	switch (phase)
	{
	case LCD_L1:
	{
        /* OBIS RMS Voltage L1 */
        g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
        g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_3;
        g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_2 | SEGMENT_D3);
        g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
        g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L1" */
		g_master_LcdBuff[10]            = SEGMENT_L1;
		break;
	}

	case LCD_L2:
	{
        /* OBIS RMS Voltage L2 */
        g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
        g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_5;
        g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_2 | SEGMENT_D3);
        g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
        g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L2" */
		g_master_LcdBuff[10]            = SEGMENT_L2;
		break;
	}

	case LCD_L3:
	{
		/* OBIS RMS Voltage L3 */
		g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_7;
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_2 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L3" */
		g_master_LcdBuff[10]            = SEGMENT_L3;
		break;
	}

	default:
	{
		/* OBIS RMS Voltage L1 */
		g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS1] =   NUMS_3;
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_2 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		/* Set Phase mark "L3" */
		g_master_LcdBuff[10]            = SEGMENT_L1;
		break;
	}
	}

	g_master_LcdBuff[0]  = NUMB_SPACE;
	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[9]  = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

/*!
 * Convert double float Powers value to LCD format.
 * Set OBIS for Powers.
 * Set Unit for Powres
 *
 * Input:       irms,  input current float double
 *              *Buff, data buffer for LCD
 *              phase, 0x00U is active power phase L1
 *              phase, 0x01U is reactive power phase L1
 *              phase, 0x02U is apparent power phase L1
 *              phase, 0x03U is active power phase L2
 *              phase, 0x04U is reactive power phase L2
 *              phase, 0x05U is apparent power phase L2
 *              phase, 0x06U is active power phase L3
 *              phase, 0x07U is reactive power phase L3
 *              phase, 0x08U is apparent power phase L3
 *              phase, 0x09U - 0xFFU is phase active power L1
 */
void LCD_pwr(double pwr, uint8_t pwrphase)
{
    /* Local variable */
    uint32_t   u32_work_a;
    uint32_t   u32_work_b;
    uint8_t    u8_zerosum;

    /* CLear Zero summator */
    u8_zerosum = 0x00;

    /* Negative number check */
    if( pwr >= 0) /* Positive value, no signum show */
    {
      g_master_LcdBuff[LCD_BNUM_POS0] = NUMB_SPACE;
    }
    else  /* Negative value, signum show, convert value to positive */
    {
      g_master_LcdBuff[LCD_BNUM_POS0] = SEGMENTB_G;
      pwr = pwr * (-1);
    }

    /* Convert double float to fix format */
    u32_work_a = (uint32_t)pwr;

    /* Convert double float to LCD`s format Power */
    u32_work_b = (u32_work_a / 10000);                  /* Separation Xx xxx Power */
    u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
    if(u8_zerosum != 0x00)
    {
      g_master_LcdBuff[LCD_BNUM_POS1] = LCD_BIG_NUMBERS[u32_work_b];
    }
    else
    {
      g_master_LcdBuff[LCD_BNUM_POS1] = NUMB_SPACE;
    }

    /* Convert double float to LCD`s format Power */
    u32_work_a = u32_work_a - (u32_work_b * 10000);     /* Decrease number*/
    u32_work_b = (u32_work_a / 1000);                   /* Separation x Xxxx Power */
    u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
    if(u8_zerosum != 0x00)
    {
      g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];
    }
    else
    {
      g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
    }

    u32_work_a = u32_work_a - (u32_work_b * 1000);      /* Decrease number*/
    u32_work_b = (u32_work_a / 100);                    /* Separation xx Xxx Power */
    u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
    if(u8_zerosum != 0x00)
    {
      g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];
    }
    else
    {
      g_master_LcdBuff[LCD_BNUM_POS3] = NUMB_SPACE;
    }

    u32_work_a = u32_work_a - (u32_work_b * 100);       /* Decrease number*/
    u32_work_b = (u32_work_a / 10);                     /* Separation xx xXx Power */
    u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
    if(u8_zerosum != 0x00)
    {
      g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];
    }
    else
    {
      g_master_LcdBuff[LCD_BNUM_POS4] = NUMB_SPACE;
    }

    u32_work_b = u32_work_a - (u32_work_b * 10);        /* Separation xx xxX Power */
    g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

    /* Clear unused Big Numbers */
    g_master_LcdBuff[LCD_BNUM_POS6] = NUMB_SPACE;
    g_master_LcdBuff[LCD_BNUM_POS7] = NUMB_SPACE;

    /* Set OBIS code */
    switch (pwrphase)
    {
      case LCD_PL1:
        {
          /* OBIS Active Power L1 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "W" and mark "L1" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 | SEGMENT_L1);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

      case LCD_QL1:
        {
          /* OBIS Reactive Power L1 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_3 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VAr" and mark "L1" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 | SEGMENT_L1);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

     case LCD_SL1:
        {
          /* OBIS Apparent Power L1 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_9 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VA" and mark "L1" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_L1);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

      case LCD_PL2:
        {
          /* OBIS Active Power L2 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "W" and mark "L2" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 | SEGMENT_L2);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

      case LCD_QL2:
        {
          /* OBIS Reactive Power L2 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_3 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VAr" and mark "L2" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 | SEGMENT_L2 );
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

     case LCD_SL2:
        {
          /* OBIS Apparent Power L2 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_9 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VA" and mark "L2" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_L2);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

      case LCD_PL3:
        {
          /* OBIS Active power L3 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "W" and mark "L3" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 | SEGMENT_L3);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

      case LCD_QL3:
        {
          /* OBIS Reactive Power L3 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_3 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VAr" and mark "L3" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 | SEGMENT_L3);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

     case LCD_SL3:
        {
          /* OBIS Apparent Power L3 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_9 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "VA" and mark "L3" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_L3);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }

    default:
        {
          /* OBIS Active Power L1 */
          g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
          g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_6 | SEGMENT_D4);
          g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
          /* Set unit "W" and mark "L1" */
          g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 | SEGMENT_L1);
          g_master_LcdBuff[11]            = SEGMENT_S23;
          break;
        }
    }

    /* Clear unused rest small number of segments */
    g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
    g_master_LcdBuff[LCD_SNUM_POS1] =   NUMB_SPACE;

    g_master_LcdBuff[0]  = NUMB_SPACE;
    if(g_MagTamper)
    {
    	g_master_LcdBuff[0]  |= SEGMENT_S18;
    }

    /* Clear unused rest of segments */
    g_master_LcdBuff[9]  = NUMB_SPACE;
    g_master_LcdBuff[9]  = NUMB_SPACE;

    LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

void LCD_Energy(uint32_t energy, uint8_t index)
{
	/* Local variable */
	uint32_t   u32_work_a;
	uint32_t   u32_work_b;
	uint8_t    u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	/* Convert double float to fix format */
	u32_work_a = (uint32_t)energy;

	/* Convert double float to LCD`s format Power */
	u32_work_b = (u32_work_a / 100000);                  /* Separation Xx xxx Power */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];

	/* Convert double float to LCD`s format Power */
	u32_work_a = u32_work_a - (u32_work_b * 100000);     /* Decrease number*/
	u32_work_b = (u32_work_a / 10000);                   /* Separation x Xxxx Power */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 10000);      /* Decrease number*/
	u32_work_b = (u32_work_a / 1000);                    /* Separation xx Xxx Power */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 1000);       /* Decrease number*/
	u32_work_b = (u32_work_a / 100);                     /* Separation xx xXx Power */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 100);       /* Decrease number*/
	u32_work_b = (u32_work_a / 10);                     /* Separation xx xXx Power */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	g_master_LcdBuff[LCD_BNUM_POS6] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);        /* Separation xx xxX Power */
	g_master_LcdBuff[LCD_BNUM_POS7] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add decimal point at D8 */
	g_master_LcdBuff[LCD_BNUM_POS4] |= SEGMENT_D8;

	/* OBIS Active Power L1 */
	g_master_LcdBuff[LCD_SNUM_POS2] = NUMB_SPACE;
	g_master_LcdBuff[LCD_SNUM_POS3] = NUMB_SPACE;
	g_master_LcdBuff[LCD_SNUM_POS4] = NUMB_SPACE;

	switch(index)
	{
	case 0:
		/* Set unit "kWht" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_t;
		/* OBIS code blank */
		g_master_LcdBuff[LCD_SNUM_POS2] = NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS3] = NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;

	case 1:
		/* Set unit "kWhi" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_i;
		/* OBIS code 1.8.0 Active import energy (A+) */
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_1 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;

	case 2:
		/* Set unit "kWhe" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S25 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_e;
		/* OBIS code 2.8.0 Active import energy (A-) */
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_2 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;

	case 3:
		/* Set unit "kVARht" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_t;
		/* OBIS code blank */
		g_master_LcdBuff[LCD_SNUM_POS2] = NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS3] = NUMB_SPACE;
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;

	case 4:
		/* Set unit "kVARhi" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_i;
		/* OBIS code 3.8.0 Active import energy (R+) */
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_3 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;

	case 5:
		/* Set unit "kVARhe" */
		g_master_LcdBuff[10]            = ( SEGMENT_S24 | SEGMENT_S26 | SEGMENT_S27 );
		g_master_LcdBuff[11]            = SEGMENT_S22 | SEGMENT_S23;
		g_master_LcdBuff[LCD_BNUM_POS6] |= SEGMENT_S28;
		g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_e;
		/* OBIS code 4.8.0 Active import energy (R-) */
		g_master_LcdBuff[LCD_SNUM_POS2] = ( NUMS_4 | SEGMENT_D3);
		g_master_LcdBuff[LCD_SNUM_POS3] = ( NUMS_8 | SEGMENT_D4);
		g_master_LcdBuff[LCD_SNUM_POS4] =   NUMS_0;
		break;
	}

	/* Clear unused rest small number of segments */
	g_master_LcdBuff[LCD_SNUM_POS0] =   NUMB_SPACE;
	g_master_LcdBuff[LCD_SNUM_POS1] =   NUMB_SPACE;

	g_master_LcdBuff[0]  = NUMB_SPACE;
	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[9]  = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

void LCD_frequency(double freq)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	/* Convert double float to fix format, xxx.xxx * 1000 = xxx xxx Irms */
	u32_work_a = (uint32_t)(freq * 100.000);

	/* Convert double float to LCD`s format xxx xxx Irms */
	u32_work_b = (u32_work_a / 100000);                  /* Separation Xxx.xxx */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 100000);     /* Decrease number*/
	u32_work_b = (u32_work_a / 10000);                   /* Separation xXx.xxx */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 10000);      /* Decrease number*/
	u32_work_b = (u32_work_a / 1000);                    /* Separation xxX.xxx  */
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 1000);       /* Decrease number*/
	u32_work_b = (u32_work_a / 100);                     /* Separation xxx.Xxx  */
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 100);        /* Decrease number */
	u32_work_b = (u32_work_a / 10);                      /* Separation xxx.xXx  */
	g_master_LcdBuff[LCD_BNUM_POS6] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);      /* Separation xxx.xxX  */
	g_master_LcdBuff[LCD_BNUM_POS7] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add decimal point */
	g_master_LcdBuff[LCD_BNUM_POS4] = ( g_master_LcdBuff[LCD_BNUM_POS4] | SEGMENT_D8 );

	/* Set unit "Hz" */
	g_master_LcdBuff[11]            = SEGMENT_S21;

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS1] = NUMB_SPACE;

	g_master_LcdBuff[0]  = NUMB_SPACE;
	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;

	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[10] = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

void LCD_temparature(double temparature)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	/* Convert double float to fix format, xxx.xxx * 1000 = xxx xxx Irms */
	u32_work_a = (uint32_t)(temparature * 1000.000);

	/* Convert double float to LCD`s format xxx xxx Irms */
	u32_work_b = (u32_work_a / 100000);                  /* Separation Xxx.xxx */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS2] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 100000);     /* Decrease number*/
	u32_work_b = (u32_work_a / 10000);                   /* Separation xXx.xxx */
	u8_zerosum = u8_zerosum + u32_work_b;               /* Add actual number */
	if(u8_zerosum != 0x00)
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];
	}
	else
	{
		g_master_LcdBuff[LCD_BNUM_POS3] = NUMB_SPACE;
	}

	u32_work_a = u32_work_a - (u32_work_b * 10000);      /* Decrease number*/
	u32_work_b = (u32_work_a / 1000);                    /* Separation xxX.xxx  */
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 1000);       /* Decrease number*/
	u32_work_b = (u32_work_a / 100);                     /* Separation xxx.Xxx  */
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = u32_work_a - (u32_work_b * 100);        /* Decrease number */
	u32_work_b = (u32_work_a / 10);                      /* Separation xxx.xXx  */
	g_master_LcdBuff[LCD_BNUM_POS6] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);      /* Separation xxx.xxX  */
	g_master_LcdBuff[LCD_BNUM_POS7] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add decimal point */
	g_master_LcdBuff[LCD_BNUM_POS4] = ( g_master_LcdBuff[LCD_BNUM_POS4] | SEGMENT_D8 );

	g_master_LcdBuff[LCD_BNUM_POS0] = CHAR_C;

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS1] = NUMB_SPACE;

	g_master_LcdBuff[0]  = NUMB_SPACE;
	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[10] = NUMB_SPACE;
	g_master_LcdBuff[11] = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

void LCD_date(uint16_t year, uint8_t month, uint8_t day)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	u32_work_a = day;

	/* Convert double float to LCD`s format dd date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS0] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS1] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = month;

	/* Convert double float to LCD`s format mm date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = year - 2000;

	/* Convert double float to LCD`s format yy date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add D5 colon point */
	g_master_LcdBuff[LCD_BNUM_POS1] = ( g_master_LcdBuff[LCD_BNUM_POS1] | SEGMENT_D5 );
	g_master_LcdBuff[LCD_BNUM_POS3] = ( g_master_LcdBuff[LCD_BNUM_POS3] | SEGMENT_D6 );
	g_master_LcdBuff[LCD_BNUM_POS7] = CHAR_d;

	/* Add S16 Clock icon */
	g_master_LcdBuff[0] = SEGMENT_S16;

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS6] = NUMB_SPACE;

	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[10] = NUMB_SPACE;
	g_master_LcdBuff[11] = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

void LCD_time(uint8_t hour, uint8_t minute, uint8_t second)
{
	/* Local variable */
	uint32_t    u32_work_a;
	uint32_t    u32_work_b;
	uint8_t     u8_zerosum;

	/* CLear Zero summator */
	u8_zerosum = 0x00;

	u32_work_a = hour;

	/* Convert double float to LCD`s format dd date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS0] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS1] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = minute;

	/* Convert double float to LCD`s format mm date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS2] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS3] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_a = second;

	/* Convert double float to LCD`s format yy date */
	u32_work_b = (u32_work_a / 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS4] = LCD_BIG_NUMBERS[u32_work_b];

	u32_work_b = u32_work_a - (u32_work_b * 10);
	u8_zerosum = u8_zerosum + u32_work_b;
	g_master_LcdBuff[LCD_BNUM_POS5] = LCD_BIG_NUMBERS[u32_work_b];

	/* Add D5 colon point */
	g_master_LcdBuff[LCD_BNUM_POS1] = ( g_master_LcdBuff[LCD_BNUM_POS1] | SEGMENT_D5 );
	g_master_LcdBuff[LCD_BNUM_POS3] = ( g_master_LcdBuff[LCD_BNUM_POS3] | SEGMENT_D6 );
	g_master_LcdBuff[LCD_BNUM_POS7] = CHAR_t;

	/* Add S16 Clock icon */
	g_master_LcdBuff[0] = SEGMENT_S16;

	/* Clear unused Big Numbers */
	g_master_LcdBuff[LCD_BNUM_POS6] = NUMB_SPACE;

	if(g_MagTamper)
	{
		g_master_LcdBuff[0]  |= SEGMENT_S18;
	}

	/* Clear unused rest of segments */
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[9]  = NUMB_SPACE;
	g_master_LcdBuff[10] = NUMB_SPACE;
	g_master_LcdBuff[11] = NUMB_SPACE;

	LCD_I2C_Write(LCD_I2C_MASTER, LCD_INIT_DP0, g_master_LcdBuff, LCD_NO_DATA_BYTES);
}

