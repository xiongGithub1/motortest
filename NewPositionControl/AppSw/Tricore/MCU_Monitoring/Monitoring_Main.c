/*
 * MonitoringMain.c
 *
 *  Created on: 2023.11.19.
 *      Author: zhaopinyong
 */
#include "SMU_Reset_Alarm.h"
#include "Oscillator_Watchdog.h"
#include "Core_DTS.h"
#include "ESR1_NMI.h"


MonitorParam MoParam;

void MoniHardware_init(void)
{/*  */
	/* SMU alarm Driver  */
	SMU_nmi_init();
	/* ESR1 NMI Driver  */
	Esr1NmiInit();
	/* Initialize Oscillator Watchdog Driver */
	Oscillator_Watchdog_init();
	/* Initialize DTS Driver */
	DtsBasic_init();
}
