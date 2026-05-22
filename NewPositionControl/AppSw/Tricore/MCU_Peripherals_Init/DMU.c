/*
 * DMU.c
 *
 *  Created on: 2023.11.30
 *      Author: zhaopinyong
 */
#include "Ifx_reg.h"
#include "IfxCpu.h"

void DMU_TIME_Init(void)
{
	uint32 coreIndex   = IfxCpu_getCoreIndex();
	uint16 wdtPassword = IfxScuWdt_getCpuWatchdogPasswordInline(&MODULE_SCU.WDTCPU[coreIndex]);

    /* Clear Safety ENDINIT protection to allow register modification */
	IfxScuWdt_clearCpuEndinitInline(&MODULE_SCU.WDTCPU[coreIndex], wdtPassword);

    /* program flash maximum access delay  */
    DMU_HF_PWAIT.B.RFLASH = 0xa;  	/* 30ns  30*300Mhz -1   */
    DMU_HF_PWAIT.B.RECC = 0x4;		/* 10ns  10*300Mhz -1   */

	/* Set Safety ENDINIT protection to allow register modification */
    IfxScuWdt_setCpuEndinitInline(&MODULE_SCU.WDTCPU[coreIndex], wdtPassword);
}
