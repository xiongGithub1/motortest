/*
 * File name: 	LinerSolenoidControl.c
 * Created on: 	2023��11��7��
 * Author: 		QX_WELL
 */

#include "LinerSolenoidControl.h"

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
FirstLinerSolenoidEnum firstLinerSolenoidE;

SecondLinerSolenoidEnum secondLinerSolenoidE;
/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
FirstLinerSolenoidStruct fisrtLinerSolenoidStructS;
SecondLinerSolenoidStruct secondLinerSolenoidStructS;

FirstLinerSolenoidPwmValue firstLinerSolenoidPwmValueG;
SecondLinerSolenoidPwmValue secondLinerSolenoidPwmValueG;

FirstLinerSolenoidPwmTempValue firstLinerSolenoidPwmtempValueG;
SecondLinerSolenoidPwmtempValue secondLinerSolenoidPwmtempValueG;

FirstLinerSolenoidPwmDutyValue FirstLinerSolenoidPwmDutyValueG;
SecondLinerSolenoidPwmDutyValue SecondLinerSolenoidPwmDutyValueG;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

void LinerSolenoidValueInitF(void)
{
	/*Initialization of PWM values for the first piece*/
	firstLinerSolenoidPwmValueG.InletValveFrontLeftValue_K = 0;
	firstLinerSolenoidPwmValueG.InletValveRearRightValue_L = 0;
	firstLinerSolenoidPwmValueG.MasterCylinderToWheelendRightValue_D = 0;
	firstLinerSolenoidPwmValueG.PedalSimulatedSolenoidValveValue_T = 0;
	/*Initialization of PWM values for the Second piece*/
	secondLinerSolenoidPwmValueG.InletValveFrontRightValue_M = 0;
	secondLinerSolenoidPwmValueG.InletValveRearLeftValue_N = 0;
	secondLinerSolenoidPwmValueG.MasterCylinderToWheelendLeftValue_E = 0;
	secondLinerSolenoidPwmValueG.diagnosticValveValue_A = 0;

	firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = 0;
	firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = 0;
	firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 0;
	firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = 0;

	secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = 0;
	secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = 0;
	secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 0;
	secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = 0;

	FirstLinerSolenoidPwmDutyValueG.InletValveFrontLeftValue_K = 0;
	FirstLinerSolenoidPwmDutyValueG.InletValveRearRightValue_L = 0;
	FirstLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendRightValue_D = 0;
	FirstLinerSolenoidPwmDutyValueG.PedalSimulatedSolenoidValveValue_T = 0;

	SecondLinerSolenoidPwmDutyValueG.InletValveFrontRightValue_M = 0;
	SecondLinerSolenoidPwmDutyValueG.InletValveRearLeftValue_N = 0;
	SecondLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendLeftValue_E = 0;
	SecondLinerSolenoidPwmDutyValueG.diagnosticValveValue_A = 0;
}

void LinerSolenoidStructInitF(void)
{
	fisrtLinerSolenoidStructS.MasterCylinderToWheelendRight_D.address[0] = 0x13;
	fisrtLinerSolenoidStructS.MasterCylinderToWheelendRight_D.address[1] = 0x14;
	fisrtLinerSolenoidStructS.PedalSimulatedSolenoidValve_T.address[0] = 0x15;
	fisrtLinerSolenoidStructS.PedalSimulatedSolenoidValve_T.address[1] = 0x16;

	fisrtLinerSolenoidStructS.InletValveRearRight_L.address[0] = 0x17;
	fisrtLinerSolenoidStructS.InletValveRearRight_L.address[1] = 0x18;
	fisrtLinerSolenoidStructS.InletValveFrontLeft_K.address[0] = 0x19;
	fisrtLinerSolenoidStructS.InletValveFrontLeft_K.address[1] = 0x1A;

	fisrtLinerSolenoidStructS.MasterCylinderToWheelendRight_D.Pwmdata.value16 = 0;
	fisrtLinerSolenoidStructS.PedalSimulatedSolenoidValve_T.Pwmdata.value16 = 0;
	fisrtLinerSolenoidStructS.InletValveRearRight_L.Pwmdata.value16 = 0;
	fisrtLinerSolenoidStructS.InletValveFrontLeft_K.Pwmdata.value16 = 0;
	fisrtLinerSolenoidStructS.ChangePwmValueCount = 0;

	secondLinerSolenoidStructS.InletValveFrontRight_M.address[0] = 0x13;
	secondLinerSolenoidStructS.InletValveFrontRight_M.address[1] = 0x14;
	secondLinerSolenoidStructS.diagnosticValve_A.address[0] = 0x15;
	secondLinerSolenoidStructS.diagnosticValve_A.address[1] = 0x16;
	secondLinerSolenoidStructS.MasterCylinderToWheelendLeft_E.address[0] = 0x17;
	secondLinerSolenoidStructS.MasterCylinderToWheelendLeft_E.address[1] = 0x18;
	secondLinerSolenoidStructS.InletValveRearLeft_N.address[0] = 0x19;
	secondLinerSolenoidStructS.InletValveRearLeft_N.address[1] = 0x1A;

	secondLinerSolenoidStructS.InletValveFrontRight_M.Pwmdata.value16 = 0;
	secondLinerSolenoidStructS.diagnosticValve_A.Pwmdata.value16 = 0;
	secondLinerSolenoidStructS.MasterCylinderToWheelendLeft_E.Pwmdata.value16 = 0;
	secondLinerSolenoidStructS.InletValveRearLeft_N.Pwmdata.value16 = 0;
	secondLinerSolenoidStructS.ChangePwmValueCount = 0;

}
/*Liner Solenoid Initialized */
void Tpic7218_LinerSolenoidInitF(void)
{
	/*liner Solenoid Pwm value initialize*/
	LinerSolenoidValueInitF();
	/*liner Solenoid Struct initialize*/
	LinerSolenoidStructInitF();

	/* Open first 7218 piece Liner Solenoid Ge_x bit*/
	tpic7218_write(address10, 0xF0, 0);
	/* Open Second 7218 piece Liner Solenoid Ge_x bit*/
	tpic7218_write(address10, 0xF0, 1);
}
void Tpic7218_IsNeedChangeLinerSolenoidPwmF(void)
{
//	dutyCycleValueConversionF();
	if (firstLinerSolenoidPwmValueG.MasterCylinderToWheelendRightValue_D == firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D)
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_D_ChangeFlag = 0;
	}
	else
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_D_ChangeFlag = 1;
		fisrtLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (firstLinerSolenoidPwmValueG.PedalSimulatedSolenoidValveValue_T == firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T)
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_T_ChangeFlag = 0;
	}
	else
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_T_ChangeFlag = 1;
		fisrtLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (firstLinerSolenoidPwmValueG.InletValveRearRightValue_L == firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L)
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_L_ChangeFlag = 0;
	}
	else
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_L_ChangeFlag = 1;
		fisrtLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (firstLinerSolenoidPwmValueG.InletValveFrontLeftValue_K == firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K)
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_K_ChangeFlag = 0;
	}
	else
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_K_ChangeFlag = 1;
		fisrtLinerSolenoidStructS.ChangePwmValueCount++;
	}

	if (secondLinerSolenoidPwmValueG.InletValveFrontRightValue_M == secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M)
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_M_ChangeFlag = 0;
	}
	else
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_M_ChangeFlag = 1;
		secondLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (secondLinerSolenoidPwmValueG.diagnosticValveValue_A == secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A)
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_A_ChangeFlag = 0;
	}
	else
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_A_ChangeFlag = 1;
		secondLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (secondLinerSolenoidPwmValueG.MasterCylinderToWheelendLeftValue_E == secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E)
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_E_ChangeFlag = 0;
	}
	else
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_E_ChangeFlag = 1;
		secondLinerSolenoidStructS.ChangePwmValueCount++;
	}
	if (secondLinerSolenoidPwmValueG.InletValveRearLeftValue_N == secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N)
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_N_ChangeFlag = 0;
	}
	else
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_N_ChangeFlag = 1;

		secondLinerSolenoidStructS.ChangePwmValueCount++;
	}
	Tpic7218_ChangeLinerSolenoidPwmF();

}
void Tpic7218_ChangeLinerSolenoidPwmF(void)
{
	/*first 7218 piece*/
	if (firstLinerSolenoidPwmValueG.LinerSolenoid_D_ChangeFlag == 1)
	{
		firstLinerSolenoidPwmValueG.LinerSolenoid_D_ChangeFlag = 0;
		firstLinerSolenoidPwmValueG.MasterCylinderToWheelendRightValue_D = firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D;
		Tpic7218_WriteLinerSolenoidPwmValueF(0, MasterCylinderToWheelendRightNum_D);
	}
	if (firstLinerSolenoidPwmValueG.LinerSolenoid_T_ChangeFlag == 1)
	{

		firstLinerSolenoidPwmValueG.LinerSolenoid_T_ChangeFlag = 0;
		firstLinerSolenoidPwmValueG.PedalSimulatedSolenoidValveValue_T = firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T;
		Tpic7218_WriteLinerSolenoidPwmValueF(0, PedalSimulatedSolenoidValveNum_T);
	}
	if (firstLinerSolenoidPwmValueG.LinerSolenoid_L_ChangeFlag == 1)
	{

		firstLinerSolenoidPwmValueG.LinerSolenoid_L_ChangeFlag = 0;
		firstLinerSolenoidPwmValueG.InletValveRearRightValue_L = firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L;
		Tpic7218_WriteLinerSolenoidPwmValueF(0, InletValveRearRightNum_L);
	}
	if (firstLinerSolenoidPwmValueG.LinerSolenoid_K_ChangeFlag == 1)
	{

		firstLinerSolenoidPwmValueG.LinerSolenoid_K_ChangeFlag = 0;
		firstLinerSolenoidPwmValueG.InletValveFrontLeftValue_K = firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K;
		Tpic7218_WriteLinerSolenoidPwmValueF(0, InletValveFrontLeftNum_K);
	}
	/*second 7218 piece liner solenoid*/
	if (secondLinerSolenoidPwmValueG.LinerSolenoid_M_ChangeFlag == 1)
	{

		secondLinerSolenoidPwmValueG.LinerSolenoid_M_ChangeFlag = 0;
		secondLinerSolenoidPwmValueG.InletValveFrontRightValue_M = secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M;
		Tpic7218_WriteLinerSolenoidPwmValueF(1, InletValveFrontRightNum_M);
	}
	if (secondLinerSolenoidPwmValueG.LinerSolenoid_A_ChangeFlag == 1)
	{
		secondLinerSolenoidPwmValueG.LinerSolenoid_A_ChangeFlag = 0;
		secondLinerSolenoidPwmValueG.diagnosticValveValue_A = secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A;
		Tpic7218_WriteLinerSolenoidPwmValueF(1, diagnosticValveNum_A);
	}
	if (secondLinerSolenoidPwmValueG.LinerSolenoid_E_ChangeFlag == 1)
	{

		secondLinerSolenoidPwmValueG.LinerSolenoid_E_ChangeFlag = 0;
		secondLinerSolenoidPwmValueG.MasterCylinderToWheelendLeftValue_E = secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E;
		Tpic7218_WriteLinerSolenoidPwmValueF(1, MasterCylinderToWheelendLeftNum_E);
	}
	if (secondLinerSolenoidPwmValueG.LinerSolenoid_N_ChangeFlag == 1)
	{

		secondLinerSolenoidPwmValueG.LinerSolenoid_N_ChangeFlag = 0;
		secondLinerSolenoidPwmValueG.InletValveRearLeftValue_N = secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N;
		Tpic7218_WriteLinerSolenoidPwmValueF(1, InletValveRearLeftNum_N);
	}

}

void Tpic7218_WriteLinerSolenoidSpiF(OneLinerSolenoidDataAndAddressS* LinerSolenoidDataInfo, boolean csn)
{
	if (csn == 0)
	{
		tpic7218_write_interrupt_CMD(LinerSolenoidDataInfo->address[0], LinerSolenoidDataInfo->Pwmdata.byte.L, 0, TRUE);
//		delay_us(20);
		while (!tpic7218_SPI_interrupt_finish())
			;
		tpic7218_write_interrupt_CMD(LinerSolenoidDataInfo->address[1], LinerSolenoidDataInfo->Pwmdata.byte.H, 0, TRUE);
		while (!tpic7218_SPI_interrupt_finish())
			;
	}
	else
	{
		tpic7218_write_interrupt_CMD(LinerSolenoidDataInfo->address[0], LinerSolenoidDataInfo->Pwmdata.byte.L, 1, TRUE);
//		delay_us(20);
		while (!tpic7218_SPI_interrupt_finish())
			;
		tpic7218_write_interrupt_CMD(LinerSolenoidDataInfo->address[1], LinerSolenoidDataInfo->Pwmdata.byte.H, 1, TRUE);
		while (!tpic7218_SPI_interrupt_finish())
			;
	}
}
/*brief used to  Configuring PWM for a solenoid valve*/
void Tpic7218_WriteLinerSolenoidPwmValueF(boolean csn, uint8 LinerSolenoidNum)
{
	if (csn == 0) //first tpic7218 piece liner solenoid
	{
		switch (LinerSolenoidNum)
		{
			case MasterCylinderToWheelendRightNum_D:
				fisrtLinerSolenoidStructS.MasterCylinderToWheelendRight_D.Pwmdata.value16 = firstLinerSolenoidPwmValueG.MasterCylinderToWheelendRightValue_D;
				Tpic7218_WriteLinerSolenoidSpiF(&fisrtLinerSolenoidStructS.MasterCylinderToWheelendRight_D, 0);
				break;
			case PedalSimulatedSolenoidValveNum_T:
				fisrtLinerSolenoidStructS.PedalSimulatedSolenoidValve_T.Pwmdata.value16 = firstLinerSolenoidPwmValueG.PedalSimulatedSolenoidValveValue_T;
				Tpic7218_WriteLinerSolenoidSpiF(&fisrtLinerSolenoidStructS.PedalSimulatedSolenoidValve_T, 0);
				break;
			case InletValveRearRightNum_L:
				fisrtLinerSolenoidStructS.InletValveRearRight_L.Pwmdata.value16 = firstLinerSolenoidPwmValueG.InletValveRearRightValue_L;
				Tpic7218_WriteLinerSolenoidSpiF(&fisrtLinerSolenoidStructS.InletValveRearRight_L, 0);
				break;
			case InletValveFrontLeftNum_K:
				fisrtLinerSolenoidStructS.InletValveFrontLeft_K.Pwmdata.value16 = firstLinerSolenoidPwmValueG.InletValveFrontLeftValue_K;
				Tpic7218_WriteLinerSolenoidSpiF(&fisrtLinerSolenoidStructS.InletValveFrontLeft_K, 0);
				break;
			default:
				break;
		}
	}
	else if (csn == 1)
	{
		switch (LinerSolenoidNum)
		{
			case InletValveFrontRightNum_M:
				secondLinerSolenoidStructS.InletValveFrontRight_M.Pwmdata.value16 = secondLinerSolenoidPwmValueG.InletValveFrontRightValue_M;
				Tpic7218_WriteLinerSolenoidSpiF(&secondLinerSolenoidStructS.InletValveFrontRight_M, 1);
				break;
			case diagnosticValveNum_A:
				secondLinerSolenoidStructS.diagnosticValve_A.Pwmdata.value16 = secondLinerSolenoidPwmValueG.diagnosticValveValue_A;
				Tpic7218_WriteLinerSolenoidSpiF(&secondLinerSolenoidStructS.diagnosticValve_A, 1);
				break;
			case MasterCylinderToWheelendLeftNum_E:
				secondLinerSolenoidStructS.MasterCylinderToWheelendLeft_E.Pwmdata.value16 = secondLinerSolenoidPwmValueG.MasterCylinderToWheelendLeftValue_E;
				Tpic7218_WriteLinerSolenoidSpiF(&secondLinerSolenoidStructS.MasterCylinderToWheelendLeft_E, 1);
				break;
			case InletValveRearLeftNum_N:
				secondLinerSolenoidStructS.InletValveRearLeft_N.Pwmdata.value16 = secondLinerSolenoidPwmValueG.InletValveRearLeftValue_N;
				Tpic7218_WriteLinerSolenoidSpiF(&secondLinerSolenoidStructS.InletValveRearLeft_N, 1);
				break;
			default:
				break;

		}
	}
}

void dutyCycleValueConversionF(void)
{
	firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = (uint16) (FirstLinerSolenoidPwmDutyValueG.InletValveFrontLeftValue_K * 10.23f);
	firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = (uint16) (FirstLinerSolenoidPwmDutyValueG.InletValveRearRightValue_L * 10.23f);
	firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = (uint16) (FirstLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendRightValue_D * 10.23f);
	firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = (uint16) (FirstLinerSolenoidPwmDutyValueG.PedalSimulatedSolenoidValveValue_T * 10.23f);

	secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = (uint16) (SecondLinerSolenoidPwmDutyValueG.InletValveFrontRightValue_M * 10.23f);
	secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = (uint16) (SecondLinerSolenoidPwmDutyValueG.InletValveRearLeftValue_N * 10.23f);
	secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = (uint16) (SecondLinerSolenoidPwmDutyValueG.MasterCylinderToWheelendLeftValue_E * 10.23f);
	secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = (uint16) (SecondLinerSolenoidPwmDutyValueG.diagnosticValveValue_A * 10.23f);

}
