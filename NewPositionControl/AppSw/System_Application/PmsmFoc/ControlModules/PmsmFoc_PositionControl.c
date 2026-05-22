/*
 * PmsmFoc_PositionControl.c
 *
 *  Created on: 2023.9.1
 *      Author: zhaopinyong
 */

#include "PmsmFoc_PositionControl.h"
boolean OnceFlag = 0;
IFX_INLINE void electricalAngleFormTle5012(MotorControl* const motorCtrl)
{
	sint16 error;
	motorCtrl->pmsmFoc.angle.electricalAngle = motorCtrl->tle5012.Angle;
	error = motorCtrl->pmsmFoc.angle.electricalAngle - motorCtrl->pmsmFoc.angle.electricalAngleOld;
	motorCtrl->pmsmFoc.angle.electricalAngleOld = motorCtrl->pmsmFoc.angle.electricalAngle;
	if (error > 4096)
	{
		motorCtrl->pmsmFoc.angle.electricalAngleDiff = error - 8192;
		motorCtrl->pmsmFoc.positionControl.fbk_Turns--;
	}
	else if (error < -4096)
	{
		motorCtrl->pmsmFoc.angle.electricalAngleDiff = 8192 + error;
		motorCtrl->pmsmFoc.positionControl.fbk_Turns++;
	}
	else
	{
		motorCtrl->pmsmFoc.angle.electricalAngleDiff = error;
	}

	/* The speed ring does not care about the initial value of the integral, and does not add the initial Angle value  */
	motorCtrl->pmsmFoc.angle.electricalAngleIntergral += motorCtrl->pmsmFoc.angle.electricalAngleDiff; /* angle integral */
}

IFX_INLINE void electricalAngleFormTAS2143(MotorControl* const motorCtrl)
{
	/* The speed ring does not care about the initial value of the integral, and does not add the initial Angle value  */
	motorCtrl->pmsmFoc.angle.electricalAngle = (sint16) motorCtrl->tas2143.angleHandle.angleOut;
	motorCtrl->pmsmFoc.angle.electricalAngleIntergral = motorCtrl->tas2143.angleHandle.angleIntegral1 * 0.8; /* angle integral */
}

void PmsmFoc_PositionControl(MotorControl* const motorCtrl)
{
#if(POSITION_SENSOR_TYPE == TLE5012B)
	electricalAngleFormTle5012(motorCtrl);
#elif (POSITION_SENSOR_TYPE == TAS2XXX)
	electricalAngleFormTAS2143(motorCtrl);
#elif (POSITION_SENSOR_TYPE == HFI)

#endif
	static sint32 tempAngle =0.0f;
	if (motorCtrl->pmsmFoc.positionControl.enabled == 1)
	{
		if (OnceFlag == 0)
		{
			OnceFlag = 1;
			tempAngle = motorCtrl->pmsmFoc.angle.electricalAngleIntergral;
			motorCtrl->pmsmFoc.angle.electricalAngleNeedSum=0;
			motorCtrl->pmsmFoc.positionControl.fbk_Turns=0;
		}
		else{
			motorCtrl->pmsmFoc.positionControl.fbk_Turns=((float)(motorCtrl->pmsmFoc.angle.electricalAngleNeedSum-tempAngle)/8192.0f);
		}
		/* Set number of turns */
		if (motorCtrl->pmsmFoc.positionControl.startFlag == 0)
		{
			motorCtrl->pmsmFoc.positionControl.startFlag = 1;

			/*
			 * 1, The value of the Angle to be rotated
			 * 2, The full stroke of the cylinder is less than 170 cycles
			 * 3, The pressure value of 40 turns is 20Mpa
			 */
#if(POSITION_SENSOR_TYPE == TLE5012B)
			motorCtrl->pmsmFoc.angle.electricalAngleNeed = (sint32)(motorCtrl->pmsmFoc.positionControl.ref_Turns * 8192.0 + (float32)motorCtrl->pmsmFoc.angle.electricalAngle);
			motorCtrl->pmsmFoc.angle.electricalAngleIntergral = (sint32)motorCtrl->pmsmFoc.angle.electricalAngle;
			motorCtrl->pmsmFoc.angle.electricalAngleDiff = 0;
			motorCtrl->pmsmFoc.positionControl.fbk_Turns = 0;
#elif (POSITION_SENSOR_TYPE == TAS2XXX)
			motorCtrl->pmsmFoc.angle.electricalAngleNeed = (sint32) (motorCtrl->pmsmFoc.positionControl.ref_Turns * 8192.0 + (float32) motorCtrl->pmsmFoc.angle.electricalAngle);
			motorCtrl->pmsmFoc.angle.electricalAngleNeedSum+=motorCtrl->pmsmFoc.positionControl.ref_Turns * 8192.0;
			motorCtrl->tas2143.angleHandle.angleIntegral1 = (sint32) motorCtrl->pmsmFoc.angle.electricalAngle;
			motorCtrl->pmsmFoc.angle.electricalAngleIntergral = motorCtrl->tas2143.angleHandle.angleIntegral1;
			motorCtrl->tas2143.angleHandle.angleDiff = 0;
//			motorCtrl->pmsmFoc.positionControl.fbk_Turns = 0;
#elif (POSITION_SENSOR_TYPE == HFI)

#endif
		}
		Position_Pid_Ideal_Calc(
				(float) motorCtrl->pmsmFoc.angle.electricalAngleNeed,
				(float32) motorCtrl->pmsmFoc.angle.electricalAngleIntergral,
				&motorCtrl->pmsmFoc.speedControl.refSpeedRPM,
				&motorCtrl->pmsmFoc.piPosition);

		/* Speed compensation,to improve response  */
#if(POSITION_SENSOR_TYPE == TLE5012B)
		motorCtrl->pmsmFoc.speedControl.refSpeedRPM += (motorCtrl->pmsmFoc.angle.electricalAngleDiff * 0.1);
#elif (POSITION_SENSOR_TYPE == TAS2XXX)
		motorCtrl->pmsmFoc.speedControl.refSpeedRPM += (motorCtrl->tas2143.angleHandle.angleDiff * 0.1);
#elif (POSITION_SENSOR_TYPE == HFI)

#endif

		/* The number ¡À25 represents 0.55 mechanical Angle error */
		if (Ifx__checkrange(motorCtrl->pmsmFoc.angle.electricalAngleNeed, (motorCtrl->pmsmFoc.angle.electricalAngleIntergral - 25), (motorCtrl->pmsmFoc.angle.electricalAngleIntergral + 25)))
		{
			motorCtrl->pmsmFoc.speedControl.refSpeedRPM = 0;
			motorCtrl->pmsmFoc.piPosition.ui = 0;
			motorCtrl->pmsmFoc.piPosition.i1 = 0;
		}
	}
}
