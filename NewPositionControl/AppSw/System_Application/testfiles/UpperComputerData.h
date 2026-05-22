/*
 * File name: 	UpperComputerData.h
 * Created on: 	2024Äê4ÔÂ7ÈÕ
 * Author: 		Administrator
 */

#ifndef APPSW_SYSTEM_APPLICATION_TESTFILES_UPPERCOMPUTERDATA_H_
#define APPSW_SYSTEM_APPLICATION_TESTFILES_UPPERCOMPUTERDATA_H_

/******************************************************************************/
/*--------------------------------Includes------------------------------------*/
/******************************************************************************/
#include "LinerSolenoidControl.h"
#include "switchValve.h"
#include "McmCanFunctions.h"
#include "PmsmFoc_Functions.h"
#include "CloseloopPressure.h"
#include "Gpt12.h"
/******************************************************************************/
/*---------------------------------Macros-------------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------------Enumerations---------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Data Structures-------------------------------*/
/******************************************************************************/
typedef struct
{
	/* can Send Message Time Count
	 * Time = MsgSendCount *1ms;
	 * */
	uint32 MsgSendCount;
	uint32 MsgSendTime; //can Send Message Time
	/*Solenoid Valve Selection Number 1-8
	 * 1: solenoid Valve K
	 * 2: solenoid Valve L
	 * 3: solenoid Value D
	 * 4: solenoid Value T
	 * 5: solenoid Value M
	 * 6: solenoid Value N
	 * 7: solenoid Value E
	 * 8: solenoid Value A
	 * */
	uint8 SolenoidNumber;
	uint8 SolenoidLastNumber; //Used to determine whether to switch solenoid variables
	boolean index;  //Array subscripts for implementing two duty cycle toggles
	boolean NumberDifferentFlag; //Used to determine whether to switch solenoid
	/*
	 * Solenoid valve Pwm Duty cycle switching time
	 * Time =ValvePwmSwitchTime *62.5us
	 * */
	uint16 ValvePwmSwitchTime;
	uint16 ValvePwmSwitchCount;             //Solenoid valve Pwm Duty cycle switching time Count
	uint16 ValveSwitchPwmData[2];         //used to store Valve  pwm values
	float WheelEndPressure[4];    //Storage of 4 wheel-end pressure values
	uint8 LinearValvePwmFrequency; //Linear valve pwm frequency switching control variable
	boolean PwmFrequencyFlag;
	boolean MotorOverCurrentProtect;
} UpperComputerData;

extern UpperComputerData upperComputerDataS;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
extern uint32 * UpperComputer_rxFd_Data;
extern uint32 * captureCardData1;
extern uint32 * captureCardData2;
/******************************************************************************/
/*-----------------------------Function Prototypes----------------------------*/
/******************************************************************************/
extern void UpperComputerCANFD_sendF(void);
extern void captureCardParseDataeF(uint32 * PressureData1);
extern void captureCardParseDataeF(uint32 * PressureData2);
extern void UpperComputerCANFD_receiveF(void);
extern void parsingDataF(void);
extern void solenoidPwmValueSwitchControlF(UpperComputerData * upperComputerDataS);
extern void UpperComputerDataInitF(void);
extern void ChangeLinearValuePwmF(uint8 FrequentNum);

#endif /* APPSW_SYSTEM_APPLICATION_TESTFILES_UPPERCOMPUTERDATA_H_ */
