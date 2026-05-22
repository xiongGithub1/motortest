/*
 * monitorInterrupts.c
 *
 *  Created on: 2023.11.22
 *      Author: zhaopinyong
 */

#include "monitorInterrupts.h"

/* Macro to define Interrupt Service Routine */
IFX_INTERRUPT(ISR_SMU0, 0, ISR_PRIORITY_SMU_INT0);
IFX_INTERRUPT(ISR_SMU1, 0, ISR_PRIORITY_SMU_INT1);



uint32 faultCodeIqcs0[10];
uint32 faultCodeIqcs1[10];

/* SMU igcs0 */
void ISR_SMU0(void)
{
	IfxPort_togglePin(LED1);

	if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_DTS_Temperature_Overflow))
	{
		faultCodeIqcs0[0]++;
		MODULE_PMS.DTSLIM.B.UOF = 0;
		IfxSmu_clearAlarmStatus(IfxSmu_Alarm_DTS_Temperature_Overflow); /* Clear alarm status flag   */
		IfxSmu_clearAlarmExecutedStatus(IfxSmu_AlarmExecutionStatus_irq0);  /* Clear Alarm Execution Status register bit*/

		if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_DTS_Temperature_Overflow) == 0)faultCodeIqcs0[1]++;
	}
	if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_SCU_OS_CClockFrequencyOutOfRange))
	{
		faultCodeIqcs0[2]++;
		IfxSmu_clearAlarmStatus(IfxSmu_Alarm_SCU_OS_CClockFrequencyOutOfRange); /* Clear alarm status flag   */
		IfxSmu_clearAlarmExecutedStatus(IfxSmu_AlarmExecutionStatus_irq0);  /* Clear Alarm Execution Status register bit*/
		if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_SCU_OS_CClockFrequencyOutOfRange) == 0)faultCodeIqcs0[3]++;
	}


	IfxSmu_clearAlarmExecutedStatus(IfxSmu_AlarmExecutionStatus_irq0);  /* Clear Alarm Execution Status register bit*/
}

/* SMU igcs1 */
void ISR_SMU1(void)
{
	IfxPort_togglePin(LED1);

	if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_DTS_core_Over_TemperatureAlarm))
	{
		faultCodeIqcs1[0]++;
		SCU_DTSCLIM.B.UOF = 0;
		IfxSmu_clearAlarmStatus(IfxSmu_Alarm_DTS_core_Over_TemperatureAlarm); /* Clear alarm status flag   */
		IfxSmu_clearAlarmExecutedStatus(IfxSmu_AlarmExecutionStatus_irq1);  /* Clear Alarm Execution Status register bit*/

		if(IfxSmu_getAlarmStatus(IfxSmu_Alarm_DTS_core_Over_TemperatureAlarm) == 0)faultCodeIqcs1[1]++;
	}
    IfxSmu_clearAlarmExecutedStatus(IfxSmu_AlarmExecutionStatus_irq1);  /* Clear Alarm Execution Status register bit*/
}

/* NMI  */

int kkk;
void NmiProcess(void)
{

	kkk++;
	/*  ESR1 Trap */
	if(SCU_TRAPSTAT.B.ESR1T == 1)
	{
		SCU_TRAPCLR.B.ESR1T = 1;

	}


}



