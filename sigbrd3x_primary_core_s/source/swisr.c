/*
 * Copyright 2019, 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "swisr.h"
#include "board.h"
#include "metrology_app.h"

/******************************************************************************
 * data type definitions                                                      *
 ******************************************************************************/
static SWISR_CALLBACK pCallback_swisr[4];
uint16 swisrcnt[] = {0,0,0, 0};

void NVIC_SetIsr(IRQn_Type src,uint32_t ip)
{
	NVIC_ClearPendingIRQ(src);
	NVIC_EnableIRQ(src);
	NVIC_SetPriority(src,ip);
}

void NVIC_CallIsr(IRQn_Type src)
{
	NVIC_SetPendingIRQ(src);
}

/******************************************************************************
 * public function definitions                                                *
 ******************************************************************************/
void ChangeIRQHandler (IRQn_Type irq, uint16_t ip, SWISR_CALLBACK pCallback)
{
	if (pCallback)
	{
		if (irq == USB0_FS_IRQn)
		{
			pCallback_swisr[0] = pCallback;
		}
		else if (irq == USB0_DCD_IRQn)
		{
			pCallback_swisr[1] = pCallback;
		}
		else if (irq == ETHERNET_IRQn)
		{
			pCallback_swisr[2] = pCallback;
		}
		else if (irq == ETHERNET_PMT_IRQn)
		{
			pCallback_swisr[3] = pCallback;
		}
		NVIC_SetIsr(irq, ip);
	}
}
/******************************************************************************
 * interrupt function definitions                                             *
 ******************************************************************************/
void USB0_FS_IRQHandler            	(void) { pCallback_swisr[0](); }
void USB0_DCD_IRQHandler    		(void) { pCallback_swisr[1](); }
void ETHERNET_IRQHandler    		(void) { pCallback_swisr[2](); }
void ETHERNET_PMT_IRQHandler		(void) { pCallback_swisr[3](); }
/******************************************************************************
 * End of module                                                              *
 ******************************************************************************/
