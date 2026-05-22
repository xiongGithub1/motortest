/*
 * hal3930.c
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */
#include "hal3930.h"

#include "IfxGtm_Tim.h"
#include "Gtm_TimInit.h"

void hal3930_1Handler(Hal3930* hal3930)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_3930];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_3930_CH1);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		hal3930->result[0].TimeoutCount++;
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
		hal3930->result[0].preiod      = gpr1.B.GPR1;
		hal3930->result[0].duty        = gpr0.B.GPR0;
		hal3930->result[0].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;
		hal3930->result[0].duty_cycle =(float)(((float)hal3930->result[0].duty/(float)hal3930->result[0].preiod)*100.0f);
		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		hal3930->result[0].NewDataCount ++;
	}
}

void hal3930_2Handler(Hal3930* hal3930)
{
	Ifx_GTM_TIM* GTM_TIM = &MODULE_GTM.TIM[TIM_3930];
	Ifx_GTM_TIM_CH* GTM_TIM_CH;
	uint8 new_data_event, timeout_event;

	GTM_TIM_CH	= IfxGtm_Tim_getChannel(GTM_TIM, TIM_3930_CH2);

	timeout_event = GTM_TIM_CH->IRQ.NOTIFY.B.TODET;

	if(timeout_event)
	{
		hal3930->result[1].TimeoutCount++;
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
		hal3930->result[1].preiod      = gpr1.B.GPR1;
		hal3930->result[1].duty        = gpr0.B.GPR0;
		hal3930->result[1].CurrentCount = GTM_TIM_CH->ECNT.B.ECNT;
		hal3930->result[1].duty_cycle =(float)(((float)hal3930->result[1].duty/(float)hal3930->result[1].preiod)*100.0f);
		IfxGtm_Tim_Ch_clearNewValueEvent(GTM_TIM_CH);
		hal3930->result[1].NewDataCount ++;
	}
}
