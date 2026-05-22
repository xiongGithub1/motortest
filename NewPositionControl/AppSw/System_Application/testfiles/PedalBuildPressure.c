/**********************************************************************************************************************
 * \file PedalBuildPressure.c
 *
 * \date:2023骞�11鏈�26鏃�
 * \author:QinXiong
 * \copyright Copyright (C)Chongqing Hetian Electronic Technology Company.
 * 
 *
 *********************************************************************************************************************/

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "PedalBuildPressure.h"

/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/
//pwm dutyValue:22-72  10 Mpa angle:-8192 -464467
//pwm Value:720-220=500  (-8192-(-464467))/500=912.55
#define FirstpedalPwmToadRefPressureParameter 912.55
#define StartPwmValue 22
#define TurnsRange 5
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
pedalBuildPressureTime pedalBuildPressureTimeS;
CheckPressure CheckPressureS = { 0 };
CheckMotorTurnTime checkMotorTurnTimeS = { 0 };
MotorBuildPressureFaulty motorBuildPressureFaultyS = { 0 };
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
float dutyValueG = 0;
boolean RunFlagG = 0;
boolean OnceFlag1 = 0;
boolean HJSolenoidFlag = 0;
boolean DTEstate = 0;
float refOilFilter = 0.0f;
int ChecktimeG = 1500;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:
 @ schedule period:
 @ Author:qinxiong
 @ Date:2023骞�11鏈�25鏃�
 ============================================================================
 */

void MotorBuildPressureJudgeStartF(void)
{
	hal3930_1Handler(&g_motorControl.hal3930);
	if (g_motorControl.hal3930.result[0].duty_cycle >= 21.8 && OnceFlag1 == 0)
	{
		OnceFlag1 = 1;
		DTEstate = 1;

		pedalBuildPressureSolenoidControlF(KeepDTESolenoid);

	}
	if (g_motorControl.hal3930.result[0].duty_cycle >= 22)
	{
//		CheckBuildPressureRunStateF();
		HJSolenoidFlag = 1;
		PedalBuildPressureRunF();
	}
	else if (g_motorControl.hal3930.result[0].duty_cycle < 22)
	{
		pedalBuildPressureStopF();

		OnceFlag1 = 0;
	}

}

/*min:16.5 max 67.5

 ============================================================================
 @ Parameters Description:

 @ Returns Description: need return refPressure voltage

 @ schedule period:
 @ Author:qinxiong
 @ Date:2023骞�11鏈�25鏃�
 ============================================================================
 */

float pedalBuildPressurecalculateF(uint32 curDuty)
{
	if (curDuty < (220))
	{
		dutyValueG = 8192;
	}
	else if (curDuty > 900)
	{
		curDuty = 900;
	}
	else
	{
		curDuty -= 220;
		dutyValueG = (8192) + (curDuty * FirstpedalPwmToadRefPressureParameter);
	}
	return (float) dutyValueG;
}
/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description: need return refPressure voltage

 @ schedule period:
 @ Author:qinxiong
 @ Date:2023骞�11鏈�25鏃�
 ============================================================================
 */
void pedalBuildPressureSolenoidControlF(uint8 caseEnum)
{
	switch (caseEnum)
	{
		case closeSolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 0;
			firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = 0;
			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 0;
			firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = 0;

			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 0;
			secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = 0;
			secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = 0;
			secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = 0;

			switchValveG[MotorToWheelEndLeft_H].state = 0;
			switchValveG[OutletValveFrontLeft_O].state = 0;
			switchValveG[OutletValveRearRight_P].state = 0;
			switchValveG[OutletValveRearLeft_R].state = 0;
			switchValveG[OutletValveFrontRight_Q].state = 0;
			switchValveG[MotorToWheelEndRight_J].state = 0;

			break;
		case OpenDTESolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 1023;
			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 1023;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 1023;
			switchValveG[MotorToWheelEndLeft_H].state = 1;
			switchValveG[MotorToWheelEndRight_J].state = 1;
			break;
		case KeepDTESolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 600;
			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 600;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 600;
			switchValveG[MotorToWheelEndLeft_H].state = 1;
			switchValveG[MotorToWheelEndRight_J].state = 1;
			break;
		case closeDTESolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 0;
			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 0;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 0;
			switchValveG[MotorToWheelEndLeft_H].state = 0;
			switchValveG[MotorToWheelEndRight_J].state = 0;
			break;
		case exhaustSolenoid:
			switchValveG[OutletValveFrontLeft_O].state = 1;
			switchValveG[OutletValveRearRight_P].state = 1;
			switchValveG[OutletValveRearLeft_R].state = 1;
			switchValveG[OutletValveFrontRight_Q].state = 1;
			break;
		case openHJsolenoid:
			switchValveG[MotorToWheelEndLeft_H].state = 1;
			switchValveG[MotorToWheelEndRight_J].state = 1;

			break;
		case closeHJSolenoid:
			switchValveG[MotorToWheelEndLeft_H].state = 0;
			switchValveG[MotorToWheelEndRight_J].state = 0;
			break;
		default:
			break;
	}
}
void CheckPressureRefandFeedbackValueF()
{
	/*3Mpa*/
	if (g_motorControl.pmsmFoc.angle.electricalAngleNeed < -247280)
	{
		if (CheckPressureS.firstTime <= 300)
		{
			CheckPressureS.firstTime++;
		}
		if ((g_motorControl.motorSentPressure.pressureValue) < 2.0f && (CheckPressureS.firstTime == 300))
		{
			CheckPressureS.firstCheck = 1;
		}
	}
	else
	{
		CheckPressureS.firstTime = 0;
	}
	/*4Mpa*/
	if (g_motorControl.pmsmFoc.angle.electricalAngleNeed < -270093)
	{
		if (CheckPressureS.secondTime <= 300)
		{
			CheckPressureS.secondTime++;
		}
		if ((g_motorControl.motorSentPressure.pressureValue) < 2.0f && (CheckPressureS.secondTime == 300))
		{
			CheckPressureS.secondCheck = 1;
		}
	}
	else
	{
		CheckPressureS.secondTime = 0;
	}
	/*5MPa*/
	if (g_motorControl.pmsmFoc.angle.electricalAngleNeed < -409485)
	{
		if (CheckPressureS.thirdTime <= 300)
		{
			CheckPressureS.thirdTime++;
		}
		if ((g_motorControl.motorSentPressure.pressureValue) < 2.0f && (CheckPressureS.thirdTime == 300))
		{
			CheckPressureS.thirdCheck = 1;
		}
	}
	else
	{
		CheckPressureS.thirdTime = 0;
	}
	if ((CheckPressureS.firstCheck == 1) && (CheckPressureS.secondCheck == 1) && (CheckPressureS.thirdCheck == 1))
	{
		motorBuildPressureFaultyS.BuildPressureFaulty = 1;
	}
	else
	{
		CheckPressureS.firstCheck = 0;
		CheckPressureS.secondCheck = 0;
		CheckPressureS.thirdCheck = 0;

	}

}

void CheckMotorTurnF()
{
	if (!Ifx__checkrange(g_motorControl.pmsmFoc.angle.electricalAngleIntergral, g_motorControl.pmsmFoc.angle.electricalAngleNeed - 8192, g_motorControl.pmsmFoc.angle.electricalAngleNeed + 8192))
	{
		checkMotorTurnTimeS.TimerCount++;
		/*If the angle is not reached in 1s, it is regarded as faulty */
		if (checkMotorTurnTimeS.TimerCount >= ChecktimeG)
		{
			motorBuildPressureFaultyS.MotorTurnFaulty = 1;

		}
	}
	else
	{
		checkMotorTurnTimeS.TimerCount = 0;
	}
}

/*Check for proper build pressure*/
void CheckBuildPressureRunStateF()
{
	CheckMotorTurnF();
	CheckPressureRefandFeedbackValueF();
	if ((motorBuildPressureFaultyS.MotorTurnFaulty == 1) || (motorBuildPressureFaultyS.BuildPressureFaulty == 1))
	{
		/*Motor turn Faulty*/
		/*****close solenoid valve*****/
		pedalBuildPressureSolenoidControlF(closeSolenoid);
		IfxPort_setPinState(TPIC7218_HSMC1, IfxPort_State_low);
		IfxPort_setPinState(TPIC7218_HSMC2, IfxPort_State_low);
		tpic7218_write(address11, 0x00, 0);
		tpic7218_write(address11, 0x00, 1);
		/**********/

		/*****motor stop*****/
//		IfxPort_setPinState(TLE9180_MOTORSTOP, IfxPort_State_low);
		/**********/
	}
}
void PedalBuildPressureRunF(void)
{

	if (RunFlagG == 1)
	{
		RunFlagG = 0;

		g_motorControl.pmsmFoc.angle.electricalAngleNeed = (pedalBuildPressurecalculateF(g_motorControl.hal3930.result[0].duty));
		g_motorControl.controlParameters.state = 1;
		g_motorControl.pmsmFoc.positionControl.enabled = 1;
	}
	else
	{
		g_motorControl.pmsmFoc.angle.electricalAngleNeed = (pedalBuildPressurecalculateF(g_motorControl.hal3930.result[0].duty));
//		if (g_motorControl.motorSentPressure.pressureValue >= 9.0f)
//		{
//			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 0;
//		}
//		else
//		{
//			firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 600;
//		}
	}
}
void DTESolenoidControlF(void)
{
	/*Realization of solenoid valve switching hold state after 50ms*/
	if (DTEstate == 1)
	{
		if (pedalBuildPressureTimeS.TimerCount == 0)
		{
			pedalBuildPressureSolenoidControlF(OpenDTESolenoid);
		}
		else if (pedalBuildPressureTimeS.TimerCount == 1000)
		{
			pedalBuildPressureSolenoidControlF(KeepDTESolenoid);
		}
		if (pedalBuildPressureTimeS.TimerCount <= 1000)
		{
			pedalBuildPressureTimeS.TimerCount++;
		}
	}
	else
	{
		pedalBuildPressureTimeS.TimerCount = 0;
		pedalBuildPressureSolenoidControlF(closeDTESolenoid);
	}

}
void pedalBuildPressureStopF(void)
{
	RunFlagG = 1;
	/*clear motor turn timing*/
	checkMotorTurnTimeS.TimerCount = 0;
	if (g_motorControl.pmsmFoc.angle.electricalAngleNeed != (8192))
	{
		g_motorControl.pmsmFoc.angle.electricalAngleNeed = 8192;
	}
	if (Ifx__checkrange(g_motorControl.pmsmFoc.angle.electricalAngleIntergral, 8180, 8260) && HJSolenoidFlag == 1)
	{
		HJSolenoidFlag = 0;
		DTEstate = 0;
		pedalBuildPressureSolenoidControlF(closeSolenoid);
	}

}
