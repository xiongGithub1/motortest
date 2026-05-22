/*
 * File name: 	LinerSolenoidControl.h
 * Created on: 	2023��11��7��
 * Author: 		QX_WELL
 */

#ifndef APPSW_SOLENOIDCONTROL_LINERSOLENOIDCONTROL_H_
#define APPSW_SOLENOIDCONTROL_LINERSOLENOIDCONTROL_H_

#include "Ifx_Types.h"
#include "TPIC7218.h"
#include "IfxGpt12_regdef.h"
#include "IfxGpt12.h"

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
typedef enum
{
	MasterCylinderToWheelendRightNum_D = 0,
	PedalSimulatedSolenoidValveNum_T,
	InletValveRearRightNum_L,
	InletValveFrontLeftNum_K
} FirstLinerSolenoidEnum;
typedef enum
{
	InletValveFrontRightNum_M = 0,
	diagnosticValveNum_A,
	MasterCylinderToWheelendLeftNum_E,
	InletValveRearLeftNum_N
} SecondLinerSolenoidEnum;

typedef union
{
	uint16 value16;
	struct
	{
		uint16 L :8;
		uint16 H :8;
	} byte;

} OneLinerSolenoidDataU;

typedef struct
{
	OneLinerSolenoidDataU Pwmdata;
	uint8 address[2];
} OneLinerSolenoidDataAndAddressS;
typedef struct
{
	OneLinerSolenoidDataAndAddressS MasterCylinderToWheelendRight_D;
	OneLinerSolenoidDataAndAddressS PedalSimulatedSolenoidValve_T;
	OneLinerSolenoidDataAndAddressS InletValveFrontLeft_K;
	OneLinerSolenoidDataAndAddressS InletValveRearRight_L;
	uint8 ChangePwmValueCount;
} FirstLinerSolenoidStruct;
typedef struct
{
	OneLinerSolenoidDataAndAddressS InletValveFrontRight_M;
	OneLinerSolenoidDataAndAddressS diagnosticValve_A;
	OneLinerSolenoidDataAndAddressS MasterCylinderToWheelendLeft_E;
	OneLinerSolenoidDataAndAddressS InletValveRearLeft_N;
	uint8 ChangePwmValueCount;
} SecondLinerSolenoidStruct;

/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
typedef struct
{
	uint16 MasterCylinderToWheelendRightValue_D;
	uint16 PedalSimulatedSolenoidValveValue_T;
	uint16 InletValveFrontLeftValue_K;
	uint16 InletValveRearRightValue_L;
	boolean LinerSolenoid_D_ChangeFlag;
	boolean LinerSolenoid_T_ChangeFlag;
	boolean LinerSolenoid_K_ChangeFlag;
	boolean LinerSolenoid_L_ChangeFlag;
} FirstLinerSolenoidPwmValue;

typedef struct
{
	uint16 InletValveFrontRightValue_M;
	uint16 diagnosticValveValue_A;
	uint16 MasterCylinderToWheelendLeftValue_E;
	uint16 InletValveRearLeftValue_N;
	boolean LinerSolenoid_M_ChangeFlag;
	boolean LinerSolenoid_A_ChangeFlag;
	boolean LinerSolenoid_E_ChangeFlag;
	boolean LinerSolenoid_N_ChangeFlag;
} SecondLinerSolenoidPwmValue;
typedef struct
{
	uint8 MasterCylinderToWheelendRightValue_D;
	uint8 PedalSimulatedSolenoidValveValue_T;
	uint8 InletValveFrontLeftValue_K;
	uint8 InletValveRearRightValue_L;
} FirstLinerSolenoidPwmDutyValue;
typedef struct
{
	uint8 InletValveFrontRightValue_M;
	uint8 diagnosticValveValue_A;
	uint8 MasterCylinderToWheelendLeftValue_E;
	uint8 InletValveRearLeftValue_N;
} SecondLinerSolenoidPwmDutyValue;
typedef struct
{
	uint16 MasterCylinderToWheelendRightValue_D;
	uint16 PedalSimulatedSolenoidValveValue_T;
	uint16 InletValveFrontLeftValue_K;
	uint16 InletValveRearRightValue_L;
} FirstLinerSolenoidPwmTempValue;

typedef struct
{
	uint16 InletValveFrontRightValue_M;
	uint16 diagnosticValveValue_A;
	uint16 MasterCylinderToWheelendLeftValue_E;
	uint16 InletValveRearLeftValue_N;
} SecondLinerSolenoidPwmtempValue;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
extern FirstLinerSolenoidPwmValue firstLinerSolenoidPwmValueG;
extern SecondLinerSolenoidPwmValue secondLinerSolenoidPwmValueG;

extern FirstLinerSolenoidPwmTempValue firstLinerSolenoidPwmtempValueG;
extern SecondLinerSolenoidPwmtempValue secondLinerSolenoidPwmtempValueG;

extern FirstLinerSolenoidPwmDutyValue FirstLinerSolenoidPwmDutyValueG;
extern SecondLinerSolenoidPwmDutyValue SecondLinerSolenoidPwmDutyValueG;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

void Tpic7218_WriteLinerSolenoidPwmValueF(boolean csn, uint8 LinerSolenoidNum);


void Tpic7218_WriteLinerSolenoidSpiF(OneLinerSolenoidDataAndAddressS* LinerSolenoidDataInfo, boolean csn);

extern void Tpic7218_IsNeedChangeLinerSolenoidPwmF(void);

extern void Tpic7218_LinerSolenoidInitF(void);

void Tpic7218_ChangeLinerSolenoidPwmF(void);
void LinerSolenoidValueInitF(void);
void LinerSolenoidStructInitF(void);

void dutyCycleValueConversionF(void);
#endif /* APPSW_SOLENOIDCONTROL_LINERSOLENOIDCONTROL_H_ */
