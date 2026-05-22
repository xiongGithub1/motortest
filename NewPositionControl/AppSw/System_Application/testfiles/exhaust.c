/*
 * File name: 	exhaust.c
 * Created on: 	2023年12月14日
 * Author: 		QX_WELL
 */

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "exhaust.h"
/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
typedef enum
{
	closeSolenoid = 0,
	OpenSolenoid
} exhaustSolenoidEnum;

exhaustSolenoidEnum exhaustSolenoidE;
/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
exhaustTime exhaustTimeS;

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
uint32 TuiTime = 6000;
uint32 JinTime = 12000;
float TuiValue = -1.5;
float JinValue = 10;
boolean Runflag = 0;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:qinxiong
 @ Date:2023年12月14日
 ============================================================================
 */
void exhaustSolenoidControlF(uint8 caseEnum)
{
	switch (caseEnum)
	{
		case closeSolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 0;
//			firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = 0;
//			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 0;
//			firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = 0;

			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 0;
//			secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = 0;
//			secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = 0;
//			secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = 0;

			switchValveG[MotorToWheelEndLeft_H].state = 0;
//			switchValveG[OutletValveFrontLeft_O].state = 0;
//			switchValveG[OutletValveRearRight_P].state = 0;
//			switchValveG[OutletValveRearLeft_R].state = 0;
//			switchValveG[OutletValveFrontRight_Q].state = 0;
			switchValveG[MotorToWheelEndRight_J].state = 0;

			break;
		case OpenSolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 512;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 512;


//			secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = 0;
//			secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = 0;
//			firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = 0;
//			firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = 0;
			switchValveG[MotorToWheelEndLeft_H].state = 1;
			switchValveG[MotorToWheelEndRight_J].state = 1;

//			switchValveG[OutletValveFrontLeft_O].state = 0;
//			switchValveG[OutletValveRearRight_P].state = 0;
//			switchValveG[OutletValveRearLeft_R].state = 0;
//			switchValveG[OutletValveFrontRight_Q].state = 0;
			break;
		default:
			break;
	}
}
void exhaustControlF(void)   //need 50us Call
{
	if (Runflag == 1)
	{
		if (exhaustTimeS.TimerCount == 0)
		{
			exhaustTimeS.TimerStartFlag = 1;

		}
		else if (exhaustTimeS.TimerCount <= 100)
		{
			exhaustSolenoidControlF(closeSolenoid);
		}

		else if (exhaustTimeS.TimerCount <= TuiTime)
		{
			/* Exhaust Use*/
			g_motorControl.controlParameters.state = 4;
			g_motorControl.pmsmFoc.idqRef.imag = TuiValue;
		}
		else if (exhaustTimeS.TimerCount == TuiTime + 2)
		{
			exhaustSolenoidControlF(OpenSolenoid);
		}
		else if (exhaustTimeS.TimerCount <= TuiTime + 300)
		{
		}
		else if (exhaustTimeS.TimerCount <= JinTime)
		{
			/* Exhaust Use*/
			g_motorControl.controlParameters.state = 4;
			g_motorControl.pmsmFoc.idqRef.imag = JinValue;
		}
		else
		{
			exhaustTimeS.TimerCount = 0;
		}
		exhaustTimeS.TimerCount++;
	}
	else
	{
		if (exhaustTimeS.TimerStartFlag == 1)
		{
			exhaustTimeS.TimerStartFlag = 0;
			exhaustTimeS.TimerCount = 0;
			g_motorControl.controlParameters.state = 7;
			exhaustSolenoidControlF(closeSolenoid);
			switchValveG[MotorToWheelEndRight_J].state = 0;
			switchValveG[MotorToWheelEndLeft_H].state = 0;
			switchValveG[OutletValveFrontLeft_O].state = 0;
			switchValveG[OutletValveRearRight_P].state = 0;
			switchValveG[OutletValveRearLeft_R].state = 0;
			switchValveG[OutletValveFrontRight_Q].state = 0;
		}
	}
}
