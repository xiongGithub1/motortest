/*
 * McmCAN.h
 *
 *  Created on: 2023Äê6ÔÂ19ÈÕ
 *      Author: zhaopinyong
 */

#ifndef MCMCAN_H_
#define MCMCAN_H_

/*********************************************************************************************************************/
/*-----------------------------------------------------Includes------------------------------------------------------*/
/*********************************************************************************************************************/
#include <stdio.h>
#include <string.h>
#include "Ifx_Types.h"
#include "IfxCan_Can.h"
#include "IfxCan.h"
#include "IfxCpu_Irq.h"
#include "IfxPort.h"
#include "configuration.h"
#include "Configuration.h"


#define NUMBER_OF_STND_ID_FILTERS   8

typedef struct
{
	struct
	{
		IfxCan_Can        can[1];          /**< \brief CAN driver handle */
		IfxCan_Can_Node   canNode[2];      /**< \brief CAN Source Node */

		IfxCan_Message canRxMsgObj[2][NUMBER_OF_STND_ID_FILTERS]; /**< \brief CAN Destination Message object */
		IfxCan_Message canTxMsgObj[2]; /**< \brief CAN Source Message object */
	}drivers;

	struct
	{
		uint32 canNode0MsgData[NUMBER_OF_STND_ID_FILTERS][8];
		uint32 canNode1MsgData[NUMBER_OF_STND_ID_FILTERS][8];
	}Data;

	boolean	CAN_Rx_flag;

} App_McmCanBasic;

extern App_McmCanBasic g_CanBasic;




IFX_INLINE void Tle9252PortModeSet(void)
{
	//EN
	IfxPort_setPinModeOutput(TLE9252_EN,IfxPort_OutputMode_pushPull,IfxPort_OutputIdx_general);
	//NSTB
	IfxPort_setPinModeOutput(TLE9252_NSTB,IfxPort_OutputMode_pushPull,IfxPort_OutputIdx_general);
	//NERR
	IfxPort_setPinModeInput(TLE9252_NERR, IfxPort_InputMode_pullUp);
}

IFX_INLINE void Tle9252EnterSleepMode(void)
{
	//NSTB
	IfxPort_setPinLow(TLE9252_NSTB);
}

IFX_INLINE void Tle9252EnterNormalMode(void)
{
	//EN
	IfxPort_setPinHigh(TLE9252_EN);
	//NSTB
	IfxPort_setPinHigh(TLE9252_NSTB);
}

IFX_INLINE void Tle9252EnterReceiveOnlyMode(void)
{
	//EN
	IfxPort_setPinLow(TLE9252_EN);
	//NSTB
	IfxPort_setPinHigh(TLE9252_NSTB);
}

IFX_INLINE void Tle9252EnterStandbyMode(void)
{
	//EN
	IfxPort_setPinLow(TLE9252_EN);
	//NSTB
	IfxPort_setPinLow(TLE9252_NSTB);
}

IFX_INLINE boolean Tle9252_getErrorState(void)
{
	if(IfxPort_getPinState(TLE9252_NSTB))
		return FALSE;
	else
		return TRUE;
}

IFX_INLINE void Tle9251EnterNormalMode(void)
{
	IfxPort_setPinModeOutput(TLE9251_STB,IfxPort_OutputMode_pushPull,IfxPort_OutputIdx_general);
	//STB
	IfxPort_setPinLow(TLE9251_STB);
}

/*********************************************************************************************************************/
/*-----------------------------------------------Function Prototypes-------------------------------------------------*/
/*********************************************************************************************************************/
IFX_EXTERN void initMcmcan(void);
IFX_EXTERN void Mcmcan_deinit(void);
IFX_STATIC void initMcmcan0Node0_tle9252(void);
IFX_STATIC void initMcmcan0Node1_tle9251(void);
#endif /* MCMCAN_H_ */
