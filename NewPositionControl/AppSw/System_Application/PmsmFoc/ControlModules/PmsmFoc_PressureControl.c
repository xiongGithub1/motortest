/*
 * PmsmFoc_PressureControl.c
 *
 *  Created on: 2023.12.3
 *      Author: zhaopinyong
 */
#include "PmsmFoc_PressureControl.h"
#include "PmsmFoc_Functions.h"
#include "PID.h"

#define SENT_USER		0

float measOilFilter;
float angleNeed;

float angelFbk = 0.0f;
void PmsmFoc_PressureControl(MotorControl* const motorCtrl)
{

	if (motorCtrl->pmsmFoc.pressureControl.enabled == 1)
	{
#if	(SENT_USER == 0)

//		motorCtrl->fpt183.measOil_pressure = (float) motorCtrl->motorSentPressure.sentPressureData; /* precision 4096 */
		if( g_motorControl.fptSense.curFPT183_ch4.PressureValue<0.1)
			motorCtrl->fpt183.measOil_pressure=0;
		else
		{
			motorCtrl->fpt183.measOil_pressure = (float)( g_motorControl.fptSense.curFPT183_ch4.PressureValue-0.1) * 204.8; /* precision 4096 */
		}
		filter_simple(motorCtrl->fpt183.measOil_pressure, &measOilFilter, FEEDWARD_20HZ_1K, FEEDBACK_20HZ_1K);
#else
		/*   add sent message  */
#endif
		Pressure_Pid_Ideal_Calc(motorCtrl->fpt183.RefOil_pressure,
								measOilFilter,
								&angleNeed,
								&motorCtrl->pmsmFoc.piPressure);
		motorCtrl->pmsmFoc.angle.electricalAngleNeed = (sint32)angleNeed;
		angelFbk=(angleNeed/8192.0f);

//		motorCtrl->pmsmFoc.angle.electricalAngleNeed = measOilFilter * 32;
	}
}
