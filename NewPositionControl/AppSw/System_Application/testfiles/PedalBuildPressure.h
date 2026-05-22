/**********************************************************************************************************************
 * \file PedalBuildPressure.h
 * \date 2023濡ょ姷鍎戦幏锟�11闂佸搫鐗為幏锟�26闂佸搫鍠涢幏锟�
 * \author 婵犮垹鐖㈡惔锝呭福闁跨噦鎷�
 * \copyright Copyright (C) 
 * 
 
 *********************************************************************************************************************/

#ifndef APPSW_TESTFILES_PEDALBUILDPRESSURE_H_
#define APPSW_TESTFILES_PEDALBUILDPRESSURE_H_

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "hal3930.h"
#include "LinerSolenoidControl.h"
#include "PmsmFoc_Functions.h"
#include "Cpu0_Main.h"
#include "fpt183.h"
#include "switchValve.h"
#include "IfxCpu_IntrinsicsTasking.h"
#include "PWMIn_Control.h"
#include "PmsmFoc_Functions.h"
#include "PmsmFoc_VariablesInit.h"
#include "Configuration.h"

/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
typedef enum{
    closeSolenoid=0,
    OpenDTESolenoid,
    KeepDTESolenoid,
	closeDTESolenoid,
	exhaustSolenoid,
	openHJsolenoid,
	closeHJSolenoid
}pedalBuildSolenoidEnum;
/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
typedef struct{
		boolean TimerStartFlag;
		uint32 TimerCount;
}pedalBuildPressureTime;

typedef struct{
		boolean firstCheck;
		boolean secondCheck;
		boolean thirdCheck;
		uint16 firstTime;
		uint16 secondTime;
		uint16 thirdTime;
}CheckPressure;
typedef struct{
		uint16 TimerCount;
}CheckMotorTurnTime;
typedef struct{
		boolean MotorTurnFaulty;
		boolean BuildPressureFaulty;
}MotorBuildPressureFaulty;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
extern pedalBuildPressureTime pedalBuildPressureTimeS;
extern boolean motorExitFlagG;
extern boolean DTEstate;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/
float pedalBuildPressurecalculateF(uint32 curDuty);

extern void MotorBuildPressureJudgeStartF (void);

void pedalBuildPressureSolenoidControlF (uint8 caseEnum);
extern void DTESolenoidControlF(void);
void PedalBuildPressureRunF (void);
void pedalBuildPressureStopF(void);
void CheckPressureRefandFeedbackValueF();
void CheckMotorTurnF();
void CheckBuildPressureRunStateF();
/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:qinxiong
 @ Date:2023濡ょ姷鍎戦幏锟�11闂佸搫鐗為幏锟�26闂佸搫鍠涢幏锟�
 ============================================================================
 */


#endif /* APPSW_TESTFILES_PEDALBUILDPRESSURE_H_ */
