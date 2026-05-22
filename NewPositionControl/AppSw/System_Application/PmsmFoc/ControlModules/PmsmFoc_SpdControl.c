/*
 * @Author: qinXiong
 * @Date: 2025-09-05 09:46:39
 * @LastEditors: Qxiong&&2307975018@qq.com
 * @LastEditTime: 2026-04-03 11:37:47
 * @Description: 
 */
/*
 * PmsmFoc_SpdControl.c
 *
 *  Created on: 2023.12.3
 *      Author: zhaopinyong
 *  Modified:   Added flux weakening control with MTPA/FW/MTPV auto-switching
 */

#include "PmsmFoc_SpdControl.h"
#include "PmsmFoc_HFI_Pulse.h"
#include "PmsmFoc_FluxWeakening.h"

/* 1ms loop call  */
void PmsmFoc_SpdControl(MotorControl* const motorCtrl)
{
#if(POSITION_SENSOR_TYPE == TLE5012B)
	motorCtrl->pmsmFoc.speedControl.measSpeedRPM = motorCtrl->tle5012.RPM;
#elif (POSITION_SENSOR_TYPE == TAS2XXX)
	motorCtrl->pmsmFoc.speedControl.measSpeedRPM = motorCtrl->tas2143.angleTrk.speedRPM;
#elif (POSITION_SENSOR_TYPE == HFI)
	motorCtrl->pmsmFoc.speedControl.measSpeedRPM = HFI_Pulse.RPM;
#endif

	/*
	 * 1, Because of the measurement error, when the set value is equal to 0, the measurement value near 0 is equal to 0
	 * 2, Clear pi integral value
	 * 3, The error is zero, so the output is zero
	 */
	if(Ifx__checkrange(motorCtrl->pmsmFoc.speedControl.measSpeedRPM,-0.5,0.5))
	{
		if(motorCtrl->pmsmFoc.speedControl.refSpeedRPM == 0)
		{
			motorCtrl->pmsmFoc.speedControl.measSpeedRPM = 0;

			motorCtrl->pmsmFoc.piSpeed.ui = 0;
			motorCtrl->pmsmFoc.piSpeed.i1 = 0;
		}
	}

	Speed_Pid_Ideal_Calc(motorCtrl->pmsmFoc.speedControl.refSpeedRPM,
					motorCtrl->pmsmFoc.speedControl.measSpeedRPM,
					&motorCtrl->pmsmFoc.speedControl.RefIq,
					&motorCtrl->pmsmFoc.piSpeed);

	/* Apply flux weakening control with MTPA/FW/MTPV auto-switching
	 * This modifies idqRef.real (Id) and idqRef.imag (Iq) based on:
	 * - Current speed
	 * - DC bus voltage (13.8V)
	 * - Motor parameters
	 * - Voltage utilization
	 */
	#if(FLUX_WEAKENING_ENABLE)
		/* Only apply flux weakening when in closed loop FOC mode */
		if(motorCtrl->controlParameters.state == StateMachine_focClosedLoop)
		{
			/* Speed loop output is Iq reference */
			motorCtrl->pmsmFoc.idqRef.imag = motorCtrl->pmsmFoc.speedControl.RefIq;
			
			/* Apply flux weakening control - modifies both Id and Iq references */
			PmsmFoc_FluxWeakeningControl(&motorCtrl->fwControl, motorCtrl);
		}
		else
		{
			/* In other modes, use direct Iq reference without flux weakening */
			motorCtrl->pmsmFoc.idqRef.imag = motorCtrl->pmsmFoc.speedControl.RefIq;
			motorCtrl->pmsmFoc.idqRef.real = 0.0f;
		}
	#else
		/* Flux weakening disabled - use direct Iq reference */
		motorCtrl->pmsmFoc.idqRef.imag = motorCtrl->pmsmFoc.speedControl.RefIq;
		motorCtrl->pmsmFoc.idqRef.real = 0.0f;
	#endif
}

