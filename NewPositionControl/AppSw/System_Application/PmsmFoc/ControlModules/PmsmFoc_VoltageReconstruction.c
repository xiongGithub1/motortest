/*
 * PmsmFoc_VoltageReconstruction.c
 *
 *  Created on: 2023.12.9
 *      Author: zhaopinyong
 */
#include "Ifx_Types.h"
#include "PmsmFoc_Functions.h"
#include "Gtm_TimInit.h"
#include "PmsmFoc_VoltageReconstruction.h"

TLE9180_PFB tle9180pfb;

void TLE9180_PFB1Handler(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH1);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		tle9180pfb.PFB1.TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		tle9180pfb.PFB1.preiod      = gpr1.B.GPR1;
		tle9180pfb.PFB1.duty        = gpr0.B.GPR0;
		tle9180pfb.PFB1.CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;


		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		tle9180pfb.PFB1.NewDataCount ++;
	}
}

void TLE9180_PFB2Handler(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH2);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		tle9180pfb.PFB2.TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		tle9180pfb.PFB2.preiod      = gpr1.B.GPR1;
		tle9180pfb.PFB2.duty        = gpr0.B.GPR0;
		tle9180pfb.PFB2.CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;


		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		tle9180pfb.PFB2.NewDataCount ++;
	}
}

void TLE9180_PFB3Handler(void)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_9180PFB];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_9180PFB_CH3);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		tle9180pfb.PFB3.TimeoutCount++;
		GTM_TIM_CH->IRQ.NOTIFY.U = 0x1 << IFX_GTM_TIM_CH_IRQ_NOTIFY_TODET_OFF;
		return;
	}

	new_data_event = IfxGtm_Tim_Ch_isNewValueEvent(GTM_TIM_CH);

	if (new_data_event)
	{
		Ifx_GTM_TIM_CH_GPR0 gpr0;
		Ifx_GTM_TIM_CH_GPR1 gpr1;

		gpr0.U                  = GTM_TIM_CH->GPR0.U;
		gpr1.U                  = GTM_TIM_CH->GPR1.U;
		tle9180pfb.PFB3.preiod      = gpr1.B.GPR1;
		tle9180pfb.PFB3.duty        = gpr0.B.GPR0;
		tle9180pfb.PFB3.CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;


		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		tle9180pfb.PFB3.NewDataCount ++;
	}
}



