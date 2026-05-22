/*
 * Gpt12.c
 *
 *  Created on: 2023Äê7ÔÂ27ÈÕ
 *      Author: zhaopinyong
 */

#include "Gpt12.h"
#include <stdio.h>
#include "Ifx_Assert.h"
#include "IfxPort.h"
#include "Bsp.h"
#include "Cpu0_Main.h"
#include "LED.h"


void Gpt12_T2_init(void)
{

	/* Initialize global clocks */
	/* FIXME Global prescaller should not be set by the driver as they are global resources */
	boolean interruptState = IfxCpu_disableInterrupts();

	IfxGpt12_enableModule(&MODULE_GPT120);

	/* fGPT/4 maximum resolution     100/4=25M     400ns */
	IfxGpt12_setGpt1BlockPrescaler(&MODULE_GPT120, IfxGpt12_Gpt2BlockPrescaler_2);
	IfxGpt12_T2_setDirectionSource(&MODULE_GPT120, IfxGpt12_TimerDirectionSource_internal);	//set GPT12 is internal source
	IfxGpt12_T2_setMode(&MODULE_GPT120, IfxGpt12_Mode_timer);								//set timer mode of GPT12 T2 is Timer mode
	IfxGpt12_T2_setTimerPrescaler(&MODULE_GPT120, IfxGpt12_TimerInputPrescaler_1);			//set GPT12 input timer prescaler
	IfxGpt12_T2_setRemoteControl(&MODULE_GPT120, IfxGpt12_TimerRemoteControl_off);			//set GPT12 T2 is controlled by its own run bit T2R
	IfxGpt12_T2_setTimerDirection(&MODULE_GPT120, IfxGpt12_TimerDirection_down);				//set GPT12 T2 direction of counts is up
	IfxGpt12_T2_setTimerValue(&MODULE_GPT120, 5);		//set GPT12_T2 timer

	IfxGpt12_T2_setInterruptEnable(&MODULE_GPT120, TRUE);	//enabled of T2 Interrupt

	/* setup interrupt */
	volatile Ifx_SRC_SRCR *src = IfxGpt12_T2_getSrc(&MODULE_GPT120);
	IfxSrc_init(src, 0, ISR_PRIORITY_GPT12_T2);
	IfxSrc_enable(src);

	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);

//    IfxGpt12_T2_run(&MODULE_GPT120, IfxGpt12_TimerRun_start);		//Start GPT12 T2
}

void initGpt12_T4_Timer(void)
{
	/* Initialize the GPT12 module */
	boolean interruptState = IfxCpu_disableInterrupts();

	IfxGpt12_enableModule(&MODULE_GPT120); /* Enable the GPT12 module      */
	IfxGpt12_setGpt1BlockPrescaler(&MODULE_GPT120, IfxGpt12_Gpt2BlockPrescaler_2); /* Set GPT1 block prescaler     */

	/* Initialize the Timer T3 */
	IfxGpt12_T3_setMode(&MODULE_GPT120, IfxGpt12_Mode_timer); /* Set T3 to timer mode         */
	IfxGpt12_T3_setTimerDirection(&MODULE_GPT120, IfxGpt12_TimerDirection_down); /* Set T3 count direction       */
	IfxGpt12_T3_setTimerPrescaler(&MODULE_GPT120, IfxGpt12_TimerInputPrescaler_1); /* Set T3 input prescaler       */
	IfxGpt12_T3_setTimerValue(&MODULE_GPT120, GPT12_T4_TIMER); /* Set T3 start value           */

	/* Initialize the Timer T2 */
	IfxGpt12_T4_setMode(&MODULE_GPT120, IfxGpt12_Mode_reload); /* Set T2 to reload mode        */
	IfxGpt12_T4_setReloadInputMode(&MODULE_GPT120, IfxGpt12_ReloadInputMode_bothEdgesTxOTL); /* Set reload trigger  */
	IfxGpt12_T4_setTimerValue(&MODULE_GPT120, GPT12_T4_TIMER); /* Set T2 reload value          */

	/* Initialize the interrupt */
	volatile Ifx_SRC_SRCR *src = IfxGpt12_T3_getSrc(&MODULE_GPT120); /* Get the interrupt address    */
	IfxSrc_init(src, 0, ISR_PRIORITY_GPT12_T3); /* Initialize service request   */
	IfxSrc_enable(src); /* Enable GPT12 interrupt       */

	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);
	IfxGpt12_T3_run(&MODULE_GPT120, IfxGpt12_TimerRun_start); /*  */
}

/*   1ms  */
void Gpt12_T6_init(void)
{

	Ifx_GPT12 *gpt12 = &MODULE_GPT120;
	boolean interruptState = IfxCpu_disableInterrupts();

	IfxGpt12_enableModule(gpt12);

	IfxGpt12_setGpt2BlockPrescaler(gpt12, IfxGpt12_Gpt2BlockPrescaler_2);
	IfxGpt12_T6_setMode(gpt12, IfxGpt12_Mode_timer);
	IfxGpt12_T6_setReloadMode(gpt12, IfxGpt12_TimerReloadMode_enable);
	gpt12->CAPREL.B.CAPREL = GPT12_T6_TIMER;
	IfxGpt12_T6_setDirectionSource(gpt12, IfxGpt12_TimerDirectionSource_internal);
	IfxGpt12_T6_setMode(gpt12, IfxGpt12_Mode_timer);
	IfxGpt12_T6_setTimerPrescaler(gpt12, IfxGpt12_TimerInputPrescaler_2);

	IfxGpt12_T6_setTimerDirection(gpt12, IfxGpt12_TimerDirection_down);
	IfxGpt12_T6_setTimerValue(gpt12, GPT12_T6_TIMER);

	volatile Ifx_SRC_SRCR *src = IfxGpt12_T6_getSrc(&MODULE_GPT120);
	IfxSrc_init(src, 0, ISR_PRIORITY_GPT12_T6);
	IfxSrc_enable(src);

	/* enable interrupts again */
	IfxCpu_restoreInterrupts(interruptState);

	IfxGpt12_T6_run(gpt12, IfxGpt12_TimerRun_start);
}

/*     */
//void Gpt12_T5_init(void)
//{
//
//	Ifx_GPT12 *gpt12 = &MODULE_GPT120;
//	boolean interruptState = IfxCpu_disableInterrupts();
//
//	IfxGpt12_enableModule(gpt12);
//
//	IfxGpt12_setGpt2BlockPrescaler(gpt12, IfxGpt12_Gpt2BlockPrescaler_2);
////	IfxGpt12_T5_setMode(gpt12, IfxGpt12_Mode_timer);
////	IfxGpt12_T5_setReloadMode(gpt12, IfxGpt12_TimerReloadMode_enable);
////	gpt12->CAPREL.B.CAPREL = GPT12_T5_TIMER;
////	IfxGpt12_T5_setDirectionSource(gpt12, IfxGpt12_TimerDirectionSource_internal);
//	IfxGpt12_T5_setMode(gpt12, IfxGpt12_Mode_timer);
//	IfxGpt12_T5_setTimerPrescaler(gpt12, IfxGpt12_TimerInputPrescaler_1);
//
//	IfxGpt12_T5_setTimerDirection(gpt12, IfxGpt12_TimerDirection_down);
//	IfxGpt12_T5_setTimerValue(gpt12, GPT12_T5_TIMER1);
//
//	volatile Ifx_SRC_SRCR *src = IfxGpt12_T5_getSrc(&MODULE_GPT120);
//	IfxSrc_init(src, 0, ISR_PRIORITY_GPT12_T5);
//	IfxSrc_enable(src);
//
//	/* enable interrupts again */
//	IfxCpu_restoreInterrupts(interruptState);
//
////	IfxGpt12_T5_run(gpt12, IfxGpt12_TimerRun_start);
//}
