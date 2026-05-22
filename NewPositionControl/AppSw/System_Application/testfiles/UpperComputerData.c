/*
 * File name: 	UpperComputerData.c
 * Created on: 	2024年4月7日
 * Author: 		Administrator
 */

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "UpperComputerData.h"
/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/
#define IsUseCaptureCardFlag   TRUE
#define CaptureCardPressureConversionFactor 250.0f
/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/
typedef enum
{
	K_Solenoid = 1,
	L_Solenoid,
	D_Solenoid,
	T_Solenoid,
	M_Solenoid,
	N_Solenoid,
	E_Solenoid,
	A_Solenoid
} solenoidEnum;
/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
UpperComputerData upperComputerDataS;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
uint32 UpperComputer_txFd_Data[12] = { 0 };
uint32 * UpperComputer_rxFd_Data;
uint32 * captureCardData1 = NULL;
uint32 * captureCardData2 = NULL;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/

/*
 ============================================================================
 @ Parameters Description:

 @ Returns Description:

 @ schedule period:
 @ Author:qinxiong
 @ Date:2024年4月7日
 ============================================================================
 */

/* Upper Computer Data initilize*/
void UpperComputerDataInitF(void)
{
	upperComputerDataS.MsgSendCount = 0;
	upperComputerDataS.MsgSendTime = 1; //Default 1ms send
	upperComputerDataS.ValvePwmSwitchTime = 0; //Time =upperComputerDataS.ValvePwmSwitchTime *62.5us
	upperComputerDataS.ValvePwmSwitchCount = 0;

	upperComputerDataS.SolenoidNumber = 0;
	upperComputerDataS.SolenoidLastNumber = 0;
	upperComputerDataS.index = 0;
	upperComputerDataS.NumberDifferentFlag = 0;
	for (int i = 0; i < 2; i++)
	{
		upperComputerDataS.ValveSwitchPwmData[i] = 0;
	}
	for (int i = 0; i < 4; i++)
	{
		upperComputerDataS.WheelEndPressure[i] = 0;
	}
	upperComputerDataS.LinearValvePwmFrequency = 2;
	upperComputerDataS.PwmFrequencyFlag = 0;
	upperComputerDataS.MotorOverCurrentProtect = 0;

}

void UpperComputerCANFD_sendF(void)
{
	if (upperComputerDataS.MsgSendCount >= upperComputerDataS.MsgSendTime)
	{
		upperComputerDataS.MsgSendCount = 0;
		uint32 tempValue1, tempValue2, tempValue3, tempValue4;
		//MotorPressureValue
		tempValue1 = (uint32) (g_motorControl.motorSentPressure.pressureValue * 100.0f);
		tempValue2 = (uint32) (g_motorControl.displacementSentPressure.pressureValue * 100.0f);

		UpperComputer_txFd_Data[0] = tempValue1 + (tempValue2 << 16);

		//Displacement Sensor Displacement Signal
		tempValue1 = (uint32) (g_motorControl.hal3930.result[0].duty_cycle * 100.0f);
		tempValue2 = (uint32) (g_motorControl.hal3930.result[1].duty_cycle * 100.0f);
		UpperComputer_txFd_Data[1] = tempValue1 + (tempValue2 << 16);

		//Solenoid duty value display
		tempValue1 = firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K;
		tempValue2 = firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L;

		UpperComputer_txFd_Data[2] = tempValue1 + (tempValue2 << 16);
		tempValue3 = firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D;
		tempValue4 = firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T;
		UpperComputer_txFd_Data[3] = (tempValue3) + (tempValue4 << 16);

		tempValue1 = secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M;
		tempValue2 = secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N;

		UpperComputer_txFd_Data[4] = tempValue1 + (tempValue2 << 16);
		tempValue3 = secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E;
		tempValue4 = secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A;
		UpperComputer_txFd_Data[5] = (tempValue3) + (tempValue4 << 16);

		tempValue1 = switchValveG[MotorToWheelEndLeft_H].dutyKeep;
		tempValue2 = switchValveG[OutletValveFrontLeft_O].dutyKeep;
		tempValue3 = switchValveG[OutletValveRearRight_P].dutyKeep;
		tempValue4 = switchValveG[OutletValveRearLeft_R].dutyKeep;
		UpperComputer_txFd_Data[6] = (tempValue1 + (tempValue2 << 8) + (tempValue3 << 16) + (tempValue4 << 24));

		tempValue1 = switchValveG[OutletValveFrontRight_Q].dutyKeep;
		tempValue2 = switchValveG[MotorToWheelEndRight_J].dutyKeep;
		UpperComputer_txFd_Data[7] = (tempValue1 + (tempValue2 << 8));
		//Switch Solenoid Valve State Send
		tempValue1 = switchValveG[MotorToWheelEndLeft_H].state;
		tempValue2 = switchValveG[OutletValveFrontLeft_O].state;
		tempValue3 = switchValveG[OutletValveRearRight_P].state;
		tempValue4 = switchValveG[OutletValveRearLeft_R].state;
		UpperComputer_txFd_Data[7] = (UpperComputer_txFd_Data[7] + (tempValue1 << 16) + (tempValue2 << 20) + (tempValue3 << 24) + (tempValue4 << 28));
		tempValue3 = switchValveG[OutletValveFrontRight_Q].state;
		tempValue4 = switchValveG[MotorToWheelEndRight_J].state;
		UpperComputer_txFd_Data[8] = tempValue3 + (tempValue4 << 4);
		//send msgSend Time
		tempValue1 = upperComputerDataS.MsgSendTime;
		UpperComputer_txFd_Data[8] = UpperComputer_txFd_Data[8] + (tempValue1 << 8);

#if(IsUseCaptureCardFlag==False)
		{
			//fpt183 Pressure Value
			tempValue1 = g_motorControl.fptSense.curFPT183_ch1.PressureValue * 100.0f;
			tempValue2 = g_motorControl.fptSense.curFPT183_ch2.PressureValue * 100.0f;
			tempValue3 = g_motorControl.fptSense.curFPT183_ch3.PressureValue * 100.0f;
			tempValue4 = g_motorControl.fptSense.curFPT183_ch4.PressureValue * 100.0f;

			UpperComputer_txFd_Data[7] = tempValue1 + (tempValue2 << 16);
			UpperComputer_txFd_Data[8] = tempValue3 + (tempValue4 << 16);
		}
#else
		{
			//captureCard Pressure Data
			if (captureCardData1 != NULL || captureCardData2 != NULL)
			{
				captureCardParseDataeF(captureCardData1);
				captureCardParseDataeF(captureCardData2);
			}
			tempValue1 = (uint32) (upperComputerDataS.WheelEndPressure[0] * 100.0f);
			tempValue2 = (uint32) (upperComputerDataS.WheelEndPressure[1] * 100.0f);
			UpperComputer_txFd_Data[9] = tempValue1 + (tempValue2 << 16);
			tempValue1 = (uint32) (upperComputerDataS.WheelEndPressure[2] * 100.0f);
			tempValue2 = (uint32) (upperComputerDataS.WheelEndPressure[3] * 100.0f);
			UpperComputer_txFd_Data[10] = tempValue1 + (tempValue2 << 16);
		}
#endif
		tempValue1 = upperComputerDataS.LinearValvePwmFrequency;
		UpperComputer_txFd_Data[11] = tempValue1;
		tempValue1 = upperComputerDataS.MotorOverCurrentProtect;
		UpperComputer_txFd_Data[11] = UpperComputer_txFd_Data[11] + (tempValue1 << 8);
//		CanTxBuffer(&g_CanBasic.drivers.canNode[0], &g_useCaseConf[3], UpperComputer_txFd_Data);
	}
	upperComputerDataS.MsgSendCount++;
}

void parsingDataF(void)
{
	uint32 tempValue1 = 0, tempValue2 = 0, tempValue3 = 0, tempValue4 = 0;
	uint32 tempValue5 = 5;
	//Master Cylinder Pressure (MPa)
	tempValue1 = (UpperComputer_rxFd_Data[0] & 0x000000FF);
	if (tempValue1 > 0)
	{
		closeLoopPressureRunFlagG = 1;
		g_motorControl.fpt183.RefOil_pressure = (float) ((float) tempValue1 * 204.8f);
	}
	else
	{
		closeLoopPressureRunFlagG = 0;
	}
	//time interval (ms)
	tempValue2 = (UpperComputer_rxFd_Data[0] & 0xFFFFFF00) >> 8;
	upperComputerDataS.MsgSendTime = tempValue2;
	// Solenoid K Pwm Value
	tempValue3 = (UpperComputer_rxFd_Data[1] & 0x0000FFFF);
	firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = (uint16) tempValue3;
	// Solenoid L Pwm Value
	tempValue4 = (UpperComputer_rxFd_Data[1] & 0xFFFF0000) >> 16;
	firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = (uint16) tempValue4;
	//Solenoid D Pwm Value
	tempValue1 = (UpperComputer_rxFd_Data[2] & 0x0000FFFF);
	firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = (uint16) tempValue1;
	//Solenoid T Pwm Value
	tempValue2 = (UpperComputer_rxFd_Data[2] & 0xFFFF0000) >> 16;
	firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = (uint16) tempValue2;
	//Solenoid M Pwm Value
	tempValue3 = (UpperComputer_rxFd_Data[3] & 0x0000FFFF);
	secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = (uint16) tempValue3;
	//Solenoid N Pwm Value
	tempValue4 = (UpperComputer_rxFd_Data[3] & 0xFFFF0000) >> 16;
	secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = (uint16) tempValue4;
	//Solenoid E Pwm Value
	tempValue1 = (UpperComputer_rxFd_Data[4] & 0x0000FFFF);
	secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = (uint16) tempValue1;
	//Solenoid A Pwm Value
	tempValue2 = (UpperComputer_rxFd_Data[4] & 0xFFFF0000) >> 16;
	secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = (uint16) tempValue2;

	//Solenoid H  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[5] & 0x000000FF);
	switchValveG[MotorToWheelEndLeft_H].dutyKeep = (uint8) tempValue1;
	//Solenoid O  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[5] & 0x0000FF00) >> 8;
	switchValveG[OutletValveFrontLeft_O].dutyKeep = (uint8) tempValue1;
	//Solenoid P  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[5] & 0x00FF0000) >> 16;
	switchValveG[OutletValveRearRight_P].dutyKeep = (uint8) tempValue1;
	//Solenoid R  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[5] & 0xFF000000) >> 24;
	switchValveG[OutletValveRearLeft_R].dutyKeep = (uint8) tempValue1;
	//Solenoid Q  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x000000FF);
	switchValveG[OutletValveFrontRight_Q].dutyKeep = (uint8) tempValue1;
	//Solenoid J  Pwm value
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x0000FF00) >> 8;
	switchValveG[MotorToWheelEndRight_J].dutyKeep = (uint8) tempValue1;

	//Solenoid H  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00010000) >> 16;
	switchValveG[MotorToWheelEndLeft_H].state = (uint8) tempValue1;
	//Solenoid O  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00020000) >> 17;
	switchValveG[OutletValveFrontLeft_O].state = (uint8) tempValue1;
	//Solenoid P  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00040000) >> 18;
	switchValveG[OutletValveRearRight_P].state = (uint8) tempValue1;
	//Solenoid R  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00080000) >> 19;
	switchValveG[OutletValveRearLeft_R].state = (uint8) tempValue1;
	//Solenoid Q  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00100000) >> 20;
	switchValveG[OutletValveFrontRight_Q].state = (uint8) tempValue1;
	//Solenoid J  State
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0x00200000) >> 21;
	switchValveG[MotorToWheelEndRight_J].state = (uint8) tempValue1;

	//Switching Solenoid Pwm Duty Cycle Value 1
	tempValue1 = (UpperComputer_rxFd_Data[6] & 0xFF000000) >> 24;
	//Switching Solenoid Pwm Duty Cycle Value 1
	tempValue2 = (UpperComputer_rxFd_Data[7] & 0x000000FF);
	upperComputerDataS.ValveSwitchPwmData[0] = (uint16) (tempValue1 + (tempValue2 << 8));
	//Switching Solenoid Pwm Duty Cycle Value 2
	tempValue1 = (UpperComputer_rxFd_Data[7] & 0x00FFFF00) >> 8;
	upperComputerDataS.ValveSwitchPwmData[1] = (uint16) tempValue1;
	//Switching Solenoid Pwm Duty Cycle Time
	tempValue1 = (UpperComputer_rxFd_Data[7] & 0xFF000000) >> 24;
	tempValue2 = (UpperComputer_rxFd_Data[8] & 0x000000FF);
	upperComputerDataS.ValvePwmSwitchTime = (uint16) (tempValue1 + (tempValue2 << 8));
	//Switching solenoid valve serial number
	tempValue2 = (UpperComputer_rxFd_Data[8] & 0x00000F00) >> 8;
	if (tempValue2 != upperComputerDataS.SolenoidLastNumber) //Determine whether to switch
	{
		upperComputerDataS.NumberDifferentFlag = 1;
		upperComputerDataS.ValvePwmSwitchCount = 0;

		upperComputerDataS.index = 0;
	}
	else
	{
		upperComputerDataS.NumberDifferentFlag = 0;
	}
	upperComputerDataS.SolenoidNumber = (uint8) tempValue2;
	upperComputerDataS.SolenoidLastNumber = upperComputerDataS.SolenoidNumber;
	// pwm fequency
	tempValue1 = (UpperComputer_rxFd_Data[8] & 0x0000F000) >> 12;

	if (tempValue1 != tempValue5)
	{
		upperComputerDataS.PwmFrequencyFlag = 0;
//		tpic7218_write(address10, 0x00, 0);
//		tpic7218_write(address10, 0x00, 1);
		switch (tempValue1)
		{
			case 0:  //2k
				upperComputerDataS.ValvePwmSwitchTime *= 8;
				break;
			case 1: //4k
				upperComputerDataS.ValvePwmSwitchTime *= 4;
				break;
			case 2: //8k
				upperComputerDataS.ValvePwmSwitchTime *= 2;
				break;
			case 3: //16k
				break;
			default:
				break;
		}
	}
	tempValue5 = tempValue1;
	upperComputerDataS.LinearValvePwmFrequency = (uint8) tempValue1;

	ChangeLinearValuePwmF(upperComputerDataS.LinearValvePwmFrequency);

}
void ChangeLinearValuePwmF(uint8 FrequentNum)
{
	switch (FrequentNum)
	{
		case 0: //2K  0 0
			upperComputerDataS.LinearValvePwmFrequency = 2;
			/*{configure pwm  frequency*********/

			tpic7218_write(address10, 0x00, 0);
			delay_us(210);
			tpic7218_write(address12, 0x00, 0);
			tpic7218_write(address10, 0xF0, 0);
//			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 1);
			delay_us(210);
			tpic7218_write(address12, 0x00, 1);
			tpic7218_write(address10, 0xF0, 1);
			upperComputerDataS.PwmFrequencyFlag = 1;
			break;
		case 1: //4k  1 0
			upperComputerDataS.LinearValvePwmFrequency = 4;
//			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 0);
			delay_us(210);
			tpic7218_write(address12, 0x08, 0);
			tpic7218_write(address10, 0xF0, 0);

//			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 1);
			delay_us(210);
			tpic7218_write(address12, 0x08, 1);
			tpic7218_write(address10, 0xF0, 1);
			upperComputerDataS.PwmFrequencyFlag = 1;
			break;
		case 2: //8k  0 1
			upperComputerDataS.LinearValvePwmFrequency = 8;
			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 0);
			delay_us(210);
			tpic7218_write(address12, 0x04, 0);
			tpic7218_write(address10, 0xF0, 0);

			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 1);
			delay_us(210);
			tpic7218_write(address12, 0x04, 1);
			tpic7218_write(address10, 0xF0, 1);
			upperComputerDataS.PwmFrequencyFlag = 1;
			break;
		case 3: //16k 1 1
			upperComputerDataS.LinearValvePwmFrequency = 16;
			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 0);
			delay_us(210);
			tpic7218_write(address12, 0x0C, 0);
			tpic7218_write(address10, 0xF0, 0);

			/*{configure pwm  frequency*********/
			tpic7218_write(address10, 0x00, 1);
			delay_us(210);
			tpic7218_write(address12, 0x0C, 1);
			tpic7218_write(address10, 0xF0, 1);
			upperComputerDataS.PwmFrequencyFlag = 1;
			break;
		default:
			break;
	}

}

void solenoidPwmValueSwitchControlF(UpperComputerData * upperComputerDataS)
{

	switch (upperComputerDataS->SolenoidNumber)
	{
		case K_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				firstLinerSolenoidPwmtempValueG.InletValveFrontLeftValue_K = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= (upperComputerDataS->ValvePwmSwitchTime))
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case L_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				firstLinerSolenoidPwmtempValueG.InletValveRearRightValue_L = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= (upperComputerDataS->ValvePwmSwitchTime))
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case D_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= (upperComputerDataS->ValvePwmSwitchTime))
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case T_Solenoid:
			firstLinerSolenoidPwmtempValueG.MasterCylinderToWheelendRightValue_D = 400;
			secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = 400;
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount == upperComputerDataS->ValvePwmSwitchTime)
			{
				upperComputerDataS->index = !(upperComputerDataS->index);
				firstLinerSolenoidPwmtempValueG.PedalSimulatedSolenoidValveValue_T = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if(upperComputerDataS->ValvePwmSwitchCount >=4800)//1.3200*62.5=200ms；2.4800*62.5=300ms
			{
				upperComputerDataS->ValvePwmSwitchCount=0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case M_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				secondLinerSolenoidPwmtempValueG.InletValveFrontRightValue_M = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= upperComputerDataS->ValvePwmSwitchTime)
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case N_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				secondLinerSolenoidPwmtempValueG.InletValveRearLeftValue_N = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= upperComputerDataS->ValvePwmSwitchTime)
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case E_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				secondLinerSolenoidPwmtempValueG.MasterCylinderToWheelendLeftValue_E = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= upperComputerDataS->ValvePwmSwitchTime)
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case A_Solenoid:
			if (upperComputerDataS->ValvePwmSwitchCount == 1)
			{
				secondLinerSolenoidPwmtempValueG.diagnosticValveValue_A = upperComputerDataS->ValveSwitchPwmData[upperComputerDataS->index];
			}
			else if (upperComputerDataS->ValvePwmSwitchCount >= upperComputerDataS->ValvePwmSwitchTime)
			{
				upperComputerDataS->ValvePwmSwitchCount = 0;
				upperComputerDataS->index = !(upperComputerDataS->index);
			}
			upperComputerDataS->ValvePwmSwitchCount++;
			//Modified according to the received linear valve duty cycle
//			dutyCycleValueConversionF();
			break;
		case 0:
			break;
		default:
			break;
	}
}

void captureCardParseDataeF(uint32 * PressureData1)
{
	upperComputerDataS.WheelEndPressure[0] = (float) PressureData1[0] / CaptureCardPressureConversionFactor;
	upperComputerDataS.WheelEndPressure[1] = (float) PressureData1[1] / CaptureCardPressureConversionFactor;
//	upperComputerDataS.WheelEndPressure[2] = (float) PressureData2[0] / CaptureCardPressureConversionFactor;
//	upperComputerDataS.WheelEndPressure[3] = (float) PressureData2[1] / CaptureCardPressureConversionFactor;
}
void captureCardParseDataeF2(uint32 * PressureData2)
{
//	upperComputerDataS.WheelEndPressure[0] = (float) PressureData1[0] / CaptureCardPressureConversionFactor;
//	upperComputerDataS.WheelEndPressure[1] = (float) PressureData1[1] / CaptureCardPressureConversionFactor;
	upperComputerDataS.WheelEndPressure[2] = (float) PressureData2[0] / CaptureCardPressureConversionFactor;
	upperComputerDataS.WheelEndPressure[3] = (float) PressureData2[1] / CaptureCardPressureConversionFactor;
}
