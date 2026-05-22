/*
 * File name: 	MotorTurnsAndPressure.c
 * Created on: 	2024年4月2日
 * Author: 		Administrator
 */

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include <testfiles/MotorTurnsAndPressure.h>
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
} MotorTurnsSolenoidEnum;

MotorTurnsSolenoidEnum MotorTurnsSolenoidE;
/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
boolean SolenoidOpenFlag = 0;
boolean SolenoidRun=0;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:qinxiong
 @ Date:2024年4月2日
 ============================================================================
 */
void SolenoidControlF(uint8 caseEnum)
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
		case OpenSolenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 512;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 512;
			switchValveG[MotorToWheelEndLeft_H].state = 1;
			switchValveG[MotorToWheelEndRight_J].state = 1;
			switchValveG[OutletValveFrontLeft_O].state = 0;
			switchValveG[OutletValveRearRight_P].state = 0;
			switchValveG[OutletValveRearLeft_R].state = 0;
			switchValveG[OutletValveFrontRight_Q].state = 0;
			break;
		default:
			break;
	}
}
void MotorTurnsPressureControlF(void)
{
	if (SolenoidRun == 1)
	{
		if (SolenoidOpenFlag == 1)
		{
			SolenoidControlF(OpenSolenoid);
			SolenoidOpenFlag=0;
		}

	}
	else{
		if(SolenoidOpenFlag==0){
			SolenoidControlF(closeSolenoid);
			SolenoidOpenFlag=1;
		}
	}

}

