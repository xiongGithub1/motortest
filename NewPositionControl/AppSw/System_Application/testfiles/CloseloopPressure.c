/*
 * File name: 	CloseloopPressure.c
 * Created on: 	2024年4月23日
 * Author: 		Administrator
 */

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "CloseloopPressure.h"

/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
closeLoopPressureTime closeLoopPressureTimeS;
closeLoopPressureTime MotorExitTimeS;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
boolean closeLoopPressureRunFlagG = 0;
uint16 pressureValue = 100;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:qinxiong
 @ Date:2024年4月12日
 ============================================================================
 */
void closeLoopPressureF(void)
{
	static boolean TimeCountFlag = 0;
	if (closeLoopPressureRunFlagG == 1)  //start pressre close loop control
	{
		if (closeLoopPressureTimeS.TimerCount == 0) //open close loop state
		{
			closeLoopPressureTimeS.TimerStartFlag = 1;
			g_motorControl.controlParameters.state = 1;
			MotorExitTimeS.TimerStartFlag = 1;
//			FirstLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendRightValue_D=40;
//			SecondLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendLeftValue_E=40;
		}
		else if (closeLoopPressureTimeS.TimerCount == 2) //open  motor position control loop enable
		{
			g_motorControl.pmsmFoc.positionControl.enabled = 1;
		}
		else if (closeLoopPressureTimeS.TimerCount == 3) //open motor pressure control loop enable
		{
			g_motorControl.pmsmFoc.pressureControl.enabled = 1;
		}
		else  //set ref pressure value
		{
//			g_motorControl.fpt183.RefOil_pressure = pressureValue;
		}
		closeLoopPressureTimeS.TimerCount++;
	}
	else
	{
		if (closeLoopPressureTimeS.TimerStartFlag == 1)
		{
			closeLoopPressureTimeS.TimerCount = 0;
			g_motorControl.fpt183.RefOil_pressure = 0;
			closeLoopPressureTimeS.TimerStartFlag = 0;
		}
		if (g_motorControl.fpt183.measOil_pressure <= 8)
		{
			if (MotorExitTimeS.TimerCount == 0 && (MotorExitTimeS.TimerStartFlag == 1))
			{
				TimeCountFlag = 1;
				MotorExitTimeS.TimerStartFlag = 0;
				g_motorControl.controlParameters.state = 4;
				g_motorControl.pmsmFoc.idqRef.imag = -1.5f;
				switchValveG[OutletValveFrontLeft_O].state = 1;
				switchValveG[OutletValveFrontRight_Q].state = 1;
			}
			else if (MotorExitTimeS.TimerCount >= 2000)
			{
				TimeCountFlag = 0;
				g_motorControl.controlParameters.state = 7;
				g_motorControl.pmsmFoc.idqRef.imag = 0;
				switchValveG[OutletValveFrontLeft_O].state = 0;
				switchValveG[OutletValveFrontRight_Q].state = 0;
				MotorExitTimeS.TimerCount = 0;

			}
			if (TimeCountFlag == 1)
			{
				MotorExitTimeS.TimerCount++;
			}
		}
	}
}

