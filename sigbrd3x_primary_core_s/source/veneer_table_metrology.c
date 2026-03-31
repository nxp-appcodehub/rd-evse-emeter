/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "veneer_table_metrology.h"
#include "tzm_api.h"
#include "metrology_app.h"
#include "meterconfig.h"
#include "app.h"
#include "fsl_common.h"
#include "fsl_gpio.h"

extern void check_addres_range(void *addr, uint32_t size);

#define ENERGY_SCALE_FACTOR (1e1)

TZM_IS_NOSECURE_ENTRY void Metrology_Get_VoltageRMS_NS(double *VL1, double *VL2, double *VL3)
{

	if (VL1)
	{
		check_addres_range(VL1, sizeof(double));
		*VL1 = urms1;
	}
	if (VL2)
	{
		check_addres_range(VL2, sizeof(double));
		*VL2 = urms2;
	}

	if (VL3)
	{
		check_addres_range(VL3, sizeof(double));
		*VL3 = urms3;
	}

}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_CurrentRMS_NS(double *IL1, double *IL2, double *IL3)
{
	if (IL1)
	{
		check_addres_range(IL1, sizeof(double));
		*IL1 = irms1;
	}

	if (IL2)
	{
		check_addres_range(IL2, sizeof(double));
		*IL2 = irms2;
	}

	if (IL3)
	{
		check_addres_range(IL3, sizeof(double));
		*IL3 = irms3;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_ActivePower_NS(double *P1, double *P2, double *P3)
{
	if (P1)
	{
		check_addres_range(P1, sizeof(double));
		*P1 = p1;
	}

	if (P2)
	{
		check_addres_range(P2, sizeof(double));
		*P2 = p2;
	}

	if (P3)
	{
		check_addres_range(P3, sizeof(double));
		*P3 = p3;
	}

}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_ApparentPower_NS(double *S1, double *S2, double *S3)
{
	if (S1)
	{
		check_addres_range(S1, sizeof(double));
		*S1 = s1;
	}

	if (S2)
	{
		check_addres_range(S2, sizeof(double));
		*S2 = s2;
	}

	if (S3)
	{
		check_addres_range(S3, sizeof(double));
		*S3 = s3;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_ReactivePower_NS(double *Q1, double *Q2, double *Q3)
{
	if (Q1)
	{
		check_addres_range(Q1, sizeof(double));
		*Q1 = q1;
	}

	if (Q2)
	{
		check_addres_range(Q2, sizeof(double));
		*Q2 = q2;
	}

	if (Q3)
	{
		check_addres_range(Q3, sizeof(double));
		*Q3 = q3;
	}

}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_PowerDirection_NS(power_direction_t  *power_direction)
{
	if(power_direction)
	{
		check_addres_range(power_direction, sizeof(power_direction_t));
		/* TODO */
		*power_direction = POWER_DIRECTION_GRID2_VEHICLE;
	}
}


TZM_IS_NOSECURE_ENTRY void Metrology_Get_Frequency_NS(double *p_freq)
{
	if (p_freq)
	{
		check_addres_range(p_freq, sizeof(double));
		*p_freq = frequency;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyActiveImport_NS(uint32_t *whi)
{
	/* return value in xxx.yyy sub-uints */
	if (whi)
	{
		check_addres_range(whi, sizeof(uint32_t));
		*whi = ramcnt.energy.wh_i/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyActiveExport_NS(uint32_t *whe)
{
	/* return value in xxx.yyy sub-uints */
	if (whe)
	{
		check_addres_range(whe, sizeof(uint32_t));
		*whe = ramcnt.energy.wh_e/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyReactiveImport_NS(uint32_t *varhi)
{
	/* return value in xxx.yyy sub-uints */
	if (varhi)
	{
		check_addres_range(varhi, sizeof(uint32_t));
		*varhi = ramcnt.energy.varh_i/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyReactiveExport_NS(uint32_t *varhe)
{
	/* return value in xxx.yyy sub-uints */
	if (varhe)
	{
		check_addres_range(varhe, sizeof(uint32_t));
		*varhe = ramcnt.energy.varh_e/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyActiveTotal_NS(uint32_t *wh)
{
	/* return value in xxx.yyy sub-uints */
	if (wh)
	{
		check_addres_range(wh, sizeof(uint32_t));
		*wh = ramcnt.energy.wh_t/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Metrology_Get_EnergyReactiveTotal_NS(uint32_t *varh)
{
	/* return value in xxx.yyy sub-uints */
	if (varh)
	{
		check_addres_range(varh, sizeof(uint32_t));
		*varh = ramcnt.energy.varh_t/ENERGY_SCALE_FACTOR;
	}
}

TZM_IS_NOSECURE_ENTRY void Update_ACMainsState_NS(bool ac_mains_on_detected)
{
#if 1
	/* Read AC_MAINS_ON pin state */
	g_ac_mains_on_detected = (bool)GPIO_PinRead(AC_MAINS_ON_GPIO, AC_MAINS_ON_PIN);
	g_relayClosedState = true;
#else
	/* TBD - check param integrity */
	g_ac_mains_on_detected = ac_mains_on_detected;
#endif
}

