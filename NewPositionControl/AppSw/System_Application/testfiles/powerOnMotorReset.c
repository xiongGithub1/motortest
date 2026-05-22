/*
 * File name: 	powerOnMotorReset.c
 * Created on: 	2024年4月3日
 * Author: 		Administrator
 */

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "powerOnMotorReset.h"
/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
boolean MotorResetFlag = 0;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description: This function is used for motor reset.

 @ Returns Description:

 @ schedule period: It takes about 100ms to reset the motor after execution.
 @ Author:qinxiong
 @ Date:2024年4月3日
 ============================================================================
 */
void MotorResetF(void)
{

	static uint8 MotorResetStep = 0;

	if (MotorResetFlag == 1)
	{
		if (MotorResetStep == 0) //first :Starting position and pressure rings
		{
//			DetaTime.MotorReset.time1 = Stm_GetSystemClock();
			g_motorControl.pmsmFoc.positionControl.enabled = 1;
			g_motorControl.pmsmFoc.pressureControl.enabled = 1;
			g_motorControl.fpt183.RefOil_pressure = 409; // motor build pressure value :1Mpa
			MotorResetStep++;
		}
		else if (MotorResetStep == 1) //second :P ressure value is set to 0 after the building pressure reaches about 0.9mpa.
		{
			if (g_motorControl.motorSentPressure.pressureValue >= 2.0f)
			{
				g_motorControl.fpt183.RefOil_pressure = 0;
				MotorResetStep++;
			}
		}
		else if (MotorResetStep == 2) //third: Then the motor backs off 10 turns as the motor zero position.
		{
			if (g_motorControl.motorSentPressure.pressureValue < 0.021f)
			{
				g_motorControl.pmsmFoc.pressureControl.enabled = 0;
				g_motorControl.pmsmFoc.angle.electricalAngleNeed -= 40960; //Motor backed off 8 turns
				MotorResetStep++;
//				DetaTime.MotorReset.time2 = Stm_GetSystemClock();
//				DetaTime.MotorReset.detatime = DetaTime.MotorReset.time2 - DetaTime.MotorReset.time1;  //This statement is used to measure the time
			}
		}
	}

}
