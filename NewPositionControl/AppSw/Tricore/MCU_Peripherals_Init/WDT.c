/**
 * \file ScuClockDemo.c
 * \brief Scu PLL and Clock Demo
 *
 * \version iLLD_Demos_1_0_0_7_0
 * \copyright Copyright (c) 2014 Infineon Technologies AG. All rights reserved.
 *
 *
 *                                 IMPORTANT NOTICE
 *
 *
 * Infineon Technologies AG (Infineon) is supplying this file for use
 * exclusively with Infineon's microcontroller products. This file can be freely
 * distributed within development tools that are supporting such microcontroller
 * products.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS".  NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * INFINEON SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include "WDT.h"
#include <stdio.h>
#include "Cpu/Std/IfxCpu.h"

void IfxWdt_init(void)
{
	Ifx_SCU_WDTCPU *cpuWdt; // pointer to CPU WDT object
	Ifx_SCU_WDTS *sWdt; // pointer to Safety WDT object
	/* Select CPU Watchdog based on Core Id */
	uint8 coreId = IfxCpu_getCoreId();

	IfxScuWdt_Config CPU0_Wdt =
	{
		0x3CU,
	    50000,		 //2.55 second //0;//59433;
	    IfxScu_WDTCON1_IR_divBy16384,
		TRUE,
	    FALSE,
	    FALSE,
	    FALSE,
	    FALSE,
	    FALSE,
	};
	cpuWdt = &MODULE_SCU.WDTCPU[coreId];


	IfxScuWdt_Config Safety_Wdt =
	{
		0x3CU,
	    50000,			//2.55 second		((65536-reload)*divider)/Fspb = ?(second)
	    IfxScu_WDTCON1_IR_divBy16384,
	    TRUE,
	    FALSE,
	    FALSE,
	    FALSE,
	    FALSE,
	    FALSE,
	};
	sWdt = &MODULE_SCU.WDTS;

	/* Initialize CPU Watchdog with parameters from IfxScuWdt_Config structure */
	IfxScuWdt_initCpuWatchdog(cpuWdt, &CPU0_Wdt);
	IfxScuWdt_initSafetyWatchdog(sWdt, &Safety_Wdt);

	IfxScuWdt_enableCpuWatchdog(IfxScuWdt_getCpuWatchdogPassword());
}





