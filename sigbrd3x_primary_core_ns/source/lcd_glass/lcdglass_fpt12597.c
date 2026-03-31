/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "lcdglass_fpt12597.h"
#include "pca85176.h"
#include "veneer_table_metrology.h"
#include "veneer_table.h"
#include <time.h>

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/* menu function prototypes                                                   */
static void menu_disp_date   (void);
static void menu_disp_time   (void);
static void menu_disp_urms1  (void);
static void menu_disp_urms2  (void);
static void menu_disp_urms3  (void);
static void menu_disp_irms1  (void);
static void menu_disp_irms2  (void);
static void menu_disp_irms3  (void);
static void menu_disp_kW1    (void);
static void menu_disp_kVAR1  (void);
static void menu_disp_kVA1   (void);
static void menu_disp_kW2    (void);
static void menu_disp_kVAR2  (void);
static void menu_disp_kVA2   (void);
static void menu_disp_kW3    (void);
static void menu_disp_kVAR3  (void);
static void menu_disp_kVA3   (void);
static void menu_disp_kWh    (void);
static void menu_disp_kVARh  (void);
static void menu_disp_freq   (void);
static void menu_disp_kWhi 	 (void);
static void menu_disp_kWhe 	 (void);
static void menu_disp_kVARhi (void);
static void menu_disp_kVARhe (void);
static void menu_disp_kWh	 (void);
static void menu_disp_kVARh	 (void);
#if 0
static void menu_disp_temp   (void);
#endif

typedef void (*MENU_FCN )(void);  /* definition menu functions data type      */


static MENU_FCN  menu_fcn[]=
{
		menu_disp_date,menu_disp_time,
		menu_disp_urms1,menu_disp_urms2,menu_disp_urms3,
		menu_disp_irms1,menu_disp_irms2,menu_disp_irms3,
		menu_disp_freq,
		menu_disp_kW1,menu_disp_kVAR1,menu_disp_kVA1,
		menu_disp_kW2,menu_disp_kVAR2,menu_disp_kVA2,
		menu_disp_kW3,menu_disp_kVAR3,menu_disp_kVA3,
		menu_disp_kWh, menu_disp_kWhi, menu_disp_kWhe,
		menu_disp_kVARh, menu_disp_kVARhi, menu_disp_kVARhe,
		/*menu_disp_temp,*/
};

static void menu_disp_date   (void)
{
    /* update clock data structure      */
	uint16_t  year;
	uint8_t month, day;
	Get_DateNS(&year, &month, &day);
    LCD_date(year, month, day);
}

static void menu_disp_time   (void)
{
    /* update clock data structure      */
	uint8_t hour, minute, seconds;
	Get_TimeNS(&hour, &minute, &seconds);
	LCD_time(hour, minute, seconds);
}

static void menu_disp_urms1  (void)
{
	double urms1;
	Metrology_Get_VoltageRMS_NS(&urms1, NULL, NULL);

	LCD_urms(urms1, LCD_L1);
}

static void menu_disp_urms2  (void)
{
	double urms2;

	Metrology_Get_VoltageRMS_NS(NULL, &urms2, NULL);
	LCD_urms(urms2, LCD_L2);
}

static void menu_disp_urms3  (void)
{
	double urms3;

	Metrology_Get_VoltageRMS_NS(NULL, NULL, &urms3);
	LCD_urms(urms3, LCD_L3);
}

static void menu_disp_irms1  (void)
{
	double irms1;

	Metrology_Get_CurrentRMS_NS(&irms1, NULL, NULL);
	LCD_irms(irms1, LCD_L1);
}

static void menu_disp_irms2  (void)
{
	double irms2;

	Metrology_Get_CurrentRMS_NS(NULL, &irms2, NULL);
	LCD_irms(irms2, LCD_L2);
}

static void menu_disp_irms3  (void)
{
	double irms3;

	Metrology_Get_CurrentRMS_NS(NULL, NULL, &irms3);
	LCD_irms(irms3, LCD_L3);
}

static void menu_disp_kW1    (void)
{
	double p1;

	Metrology_Get_ActivePower_NS(&p1, NULL, NULL);
	LCD_pwr(p1, LCD_PL1);
}

static void menu_disp_kVAR1  (void)
{
	double q1;

	Metrology_Get_ReactivePower_NS(&q1, NULL, NULL);
	LCD_pwr(q1, LCD_QL1);
}

static void menu_disp_kVA1   (void)
{
	double s1;

	Metrology_Get_ApparentPower_NS(&s1, NULL, NULL);
	LCD_pwr(s1, LCD_SL1);
}

static void menu_disp_kW2    (void)
{
	double p2;

	Metrology_Get_ActivePower_NS(NULL, &p2, NULL);
	LCD_pwr(p2, LCD_PL2);
}

static void menu_disp_kVAR2  (void)
{
	double q2;

	Metrology_Get_ReactivePower_NS(NULL, &q2, NULL);
	LCD_pwr(q2, LCD_QL2);
}

static void menu_disp_kVA2   (void)
{
	double s2;

	Metrology_Get_ApparentPower_NS(NULL, &s2, NULL);
	LCD_pwr(s2, LCD_SL2);
}

static void menu_disp_kW3    (void)
{
	double p3;

	Metrology_Get_ActivePower_NS(NULL, NULL, &p3);
	LCD_pwr(p3, LCD_PL3);
}

static void menu_disp_kVAR3  (void)
{
	double q3;
	Metrology_Get_ReactivePower_NS(NULL, NULL, &q3);
	LCD_pwr(q3, LCD_QL3);
}

static void menu_disp_kVA3   (void)
{
	double s3;

	Metrology_Get_ApparentPower_NS(NULL, NULL, &s3);
	LCD_pwr(s3, LCD_SL3);
}

static void menu_disp_freq   (void)
{
	double frequency;

	Metrology_Get_Frequency_NS(&frequency);
	LCD_frequency(frequency);
}


static void menu_disp_kWh(void)
{
	uint32_t wh;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyActiveTotal_NS(&wh);
	/* adjust for 999.999 LCD roll over */
	wh %= 1000000;
	LCD_Energy(wh, 0);
}

static void menu_disp_kWhi (void)
{
	uint32_t whi;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyActiveImport_NS(&whi);
	/* adjust for 999.999 LCD roll over */
	whi %= 1000000;
	LCD_Energy(whi, 1);
}

static void menu_disp_kWhe (void)
{
	uint32_t whe;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyActiveExport_NS(&whe);
	/* adjust for 999.999 LCD roll over */
	whe %= 1000000;
	LCD_Energy(whe, 2);
}

static void menu_disp_kVARh(void)
{
	uint32_t varh;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyReactiveTotal_NS(&varh);
	/* adjust for 999.999 LCD roll over */
	varh %= 1000000;
	LCD_Energy(varh, 3);
}

static void menu_disp_kVARhi (void)
{
	uint32_t varhi;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyReactiveImport_NS(&varhi);
	/* adjust for 999.999 LCD roll over */
	varhi %= 1000000;
	LCD_Energy(varhi, 4);
}

static void menu_disp_kVARhe(void)
{
	uint32_t varhe;

	/* read energy for with 3 decimal points */
	Metrology_Get_EnergyReactiveExport_NS(&varhe);
	/* adjust for 999.999 LCD roll over */
	varhe %= 1000000;
	LCD_Energy(varhe, 5);
}

#if 0
static void menu_disp_temp   (void)
{
	if(kStatus_Success == P3T1755_ReadTemperature(&p3t1755Handle, &temperature))
	{
		LCD_temparature(temperature);
	}
}
#endif

void LCD_NextDisplay(void)
{
	static uint8_t   menu_idx;   /* menu index */
	menu_fcn[menu_idx]();            /* store text string to buffer      */
	/* update menu index */
	if ((++menu_idx) >= DIM(menu_fcn)) { menu_idx = 0; }
}

