/*
 * display.c
 *
 *  Created on: 2023??7??28??
 *      Author: zhaopinyong
 */

#include "display.h"

#include "McmCanFunctions.h"
#include "Configuration.h"
#include "PmsmFoc_Functions.h"
#include "Gtm_Init.h"
#include "tle5012b.h"
#include "PmsmFoc_VoltageReconstruction.h"
#include "PmsmFoc_HFI_Pulse.h"
#include "DMA.h"
#include "math.h"
#include "UART.h"

sint32 txFd_Data[12];

/*
 * ?????????TLE9252 CAN???CANFD???????
 * ????????? ??
 * ????????? ??
 */

void CANFD_send_ID102(void)
{
//	if(CAN_SEND_FLAG)
	{
//		CAN_SEND_FLAG = 0;

		float id, iq, ia, ib, ic, iapha=0, ibeta=0, vd, vq, vapha=0, vbeta=0, temp1, temp2, temp3, bit32_1, bit32_2, bit32_3=1111, bit32_4=2222, bit32_5=3333;

//		iapha = HFI_Square_Sin.hfi_inj_cos_volt * (float)Q8;
//		ibeta = HFI_Square_Six.count * (float)Q8;

		id = g_motorControl.pmsmFoc.idqMeas.real * (float)Q8;
		iq = g_motorControl.pmsmFoc.idqMeas.imag * (float)Q8;

		vd = g_motorControl.pmsmFoc.vdqRef.real * (float)Q8;
		vq = g_motorControl.pmsmFoc.vdqRef.imag * (float)Q8;

//		vapha = HFI_Square_Sin.idq.real * (float)Q8;
//		vbeta = HFI_Square_Sin.idq.imag * (float)Q8;

		ia = g_motorControl.pmsmFoc.iPhaseMeas.u * (float)Q8;
		ib = g_motorControl.pmsmFoc.iPhaseMeas.v * (float)Q8;
		ic = g_motorControl.pmsmFoc.iPhaseMeas.w * (float)Q8;

//		ia = (float)g_motorControl.tas2143.angleTrk.angleEst * (float)Q8;
//		ib = (float)g_motorControl.tas2143.angleHandle.count * (float)Q8;
//		ic = (float)g_motorControl.tas2143.angleHandle.angleDiff * (float)Q8;

//		temp1 = (float)tle9180pfb.PFB1.duty;
//		temp2 = (float)tle9180pfb.PFB2.duty;
//		temp3 = (float)tle9180pfb.PFB3.duty;

		temp1 = (float)HFI_Pulse.rawPosition;
		temp2 = (float)g_motorControl.tas2143.angleTrk.base.rawPosition;
		temp3 = (float)g_motorControl.tle5012.Angle;

		bit32_1 = (float)g_motorControl.tas2143.angleHandle.angleTas2143;
		bit32_2 = (float)g_motorControl.tas2143.angleHandle.angleIntegral;
		bit32_3 = (float)g_motorControl.tas2143.angleHandle.angleOut;

		sint32 iapha_beta = (sint32)iapha + (((sint32 )ibeta<<16)&0xffff0000);
		sint32 idq = (sint32)id + (((sint32 )iq<<16)&0xffff0000);
		sint32 vdq = (sint32)vd + (((sint32 )vq<<16)&0xffff0000);
		sint32 vapha_beta = (sint32)vapha + (((sint32 )vbeta<<16)&0xffff0000);
		sint32 iab = (sint32)ia + (((sint32 )ib<<16)&0xffff0000);
		sint32 ic_temp1 = (sint32)ic + (((sint32 )temp1<<16)&0xffff0000);
		sint32 temp2_3 = (sint32)temp2 + (((sint32 )temp3<<16)&0xffff0000);

		txFd_Data[0] = iapha_beta;

//		txFd_Data[0] = (sint32)(g_motorControl.fptSense.curFPT183_ch1.PressureValue*1000);
//		txFd_Data[0] = (sint32)(g_motorControl.pmsmFoc.speedControl.measSpeedRPM*100);

		txFd_Data[1] = idq;
//		txFd_Data[1] = (sint32)(g_motorControl.fptSense.curFPT183_ch2.PressureValue*1000);
//		txFd_Data[1] = (sint32)(g_motorControl.motorSentPressure.pressureValue*1000);
		txFd_Data[2] = vdq;
//		txFd_Data[2] = (sint32)(g_motorControl.fptSense.curFPT183_ch3.PressureValue*1000);
		txFd_Data[3] = vapha_beta;
//		txFd_Data[3] = (sint32)(g_motorControl.fptSense.curFPT183_ch4.PressureValue*1000);
		txFd_Data[4] = iab;
//		txFd_Data[4] = (sint32)(g_motorControl.motorSentPressure.pressureValue*1000);
		txFd_Data[5] = ic_temp1;
//		txFd_Data[5] = (sint32)(g_motorControl.fptSense.curFPT183_ch2.tempValue*1000);
		txFd_Data[6] = temp2_3;

		txFd_Data[7] = bit32_1;
		txFd_Data[8] = bit32_2;
		txFd_Data[9] = bit32_3;
		txFd_Data[10] = bit32_4;
		txFd_Data[11] = bit32_5;

		CanTxBuffer(&g_CanBasic.drivers.canNode[0], &g_useCaseConf[3], (uint32 *)txFd_Data);
	}
}

sint32 txFd_Data_ID103[8];

static const canFdUseCaseConfigType useCaseConf_ID103 =
{
    0,
    0x103,
    IfxCan_MessageIdLength_standard,
    IfxCan_FrameMode_fdLongAndFast,
    IfxCan_DataLengthCode_32
};

void CANFD_send_ID103(void)
{
    float ia, ib, ic, id_ref, iq_ref, id_meas, iq_meas;
    sint32 angle_packed;

    ia     = g_motorControl.pmsmFoc.iPhaseMeas.u * (float)Q8;
    ib     = g_motorControl.pmsmFoc.iPhaseMeas.v * (float)Q8;
    ic     = g_motorControl.pmsmFoc.iPhaseMeas.w * (float)Q8;

    id_ref = g_motorControl.pmsmFoc.idqRef.real * (float)Q8;
    iq_ref = g_motorControl.pmsmFoc.idqRef.imag * (float)Q8;

    id_meas = g_motorControl.pmsmFoc.idqMeas.real * (float)Q8;
    iq_meas = g_motorControl.pmsmFoc.idqMeas.imag * (float)Q8;

    angle_packed = ((sint32)g_motorControl.pmsmFoc.angle.electricalAngle << 16)
                 | ((sint32)g_motorControl.tle5012.Angle & 0xFFFF);

    txFd_Data_ID103[0] = (sint32)ia;
    txFd_Data_ID103[1] = (sint32)ib;
    txFd_Data_ID103[2] = (sint32)ic;
    txFd_Data_ID103[3] = (sint32)id_ref;
    txFd_Data_ID103[4] = (sint32)iq_ref;
    txFd_Data_ID103[5] = (sint32)id_meas;
    txFd_Data_ID103[6] = (sint32)iq_meas;
    txFd_Data_ID103[7] = angle_packed;

    CanTxBuffer(&g_CanBasic.drivers.canNode[0], &useCaseConf_ID103, (uint32 *)txFd_Data_ID103);
}

float a1=0.1,b1,c1,d1,e1,f1;

void UART_send_matlab(void)
{
	sint16 count;
	static uint16 time_count;
	static uint32 temp[6];

	a1 = 0;
	a1 = (float)(g_motorControl.pmsmFoc.iPhaseMeas.u * (float)Q8);
//	a1 = g_motorControl.pmsmFoc.iPhaseMeas.u * 100;
//	b1 = (float)g_motorControl.tas2143.cosIn;
//	b1 = g_motorControl.pmsmFoc.iPhaseMeas.v * (float)Q8;
	b1 = (float)(g_motorControl.pmsmFoc.iPhaseMeas.v * (float)Q8);
//	c1 = (float)g_motorControl.pmsmFoc.speedControl.measSpeedRPM;
//	c1 = g_motorControl.pmsmFoc.iPhaseMeas.w * (float)Q8;
	c1 = (float)(g_motorControl.pmsmFoc.iPhaseMeas.w * (float)Q8);
	d1 = (float)g_motorControl.tas2143.angleHandle.angleOut;
//	e1 = (float)g_motorControl.tas2143.angleTrk.base.rawPosition;
	e1 = (float)g_motorControl.pmsmFoc.angle.electricalAngle;
	f1 = (float)g_motorControl.tle5012.Angle;


	temp[0] = *(uint32 *)&a1;
	temp[1] = *(uint32 *)&b1;
	temp[2] = *(uint32 *)&c1;
	temp[3] = *(uint32 *)&d1;
	temp[4] = *(uint32 *)&e1;
	temp[5] = *(uint32 *)&f1;

	g_txData[4] = (uint8)(temp[0]);
	g_txData[5] = (uint8)(temp[0]>>8);
	g_txData[6] = (uint8)(temp[0]>>16);
	g_txData[7] = (uint8)(temp[0]>>24);

	g_txData[8] = (uint8)(temp[1]);
	g_txData[9] = (uint8)(temp[1]>>8);
	g_txData[10] = (uint8)(temp[1]>>16);
	g_txData[11] = (uint8)(temp[1]>>24);

	g_txData[12] = (uint8)(temp[2]);
	g_txData[13] = (uint8)(temp[2]>>8);
	g_txData[14] = (uint8)(temp[2]>>16);
	g_txData[15] = (uint8)(temp[2]>>24);

	g_txData[16] = (uint8)(temp[3]);
	g_txData[17] = (uint8)(temp[3]>>8);
	g_txData[18] = (uint8)(temp[3]>>16);
	g_txData[19] = (uint8)(temp[3]>>24);

	g_txData[20] = (uint8)(temp[4]);
	g_txData[21] = (uint8)(temp[4]>>8);
	g_txData[22] = (uint8)(temp[4]>>16);
	g_txData[23] = (uint8)(temp[4]>>24);

	g_txData[24] = (uint8)(temp[5]);
	g_txData[25] = (uint8)(temp[5]>>8);
	g_txData[26] = (uint8)(temp[5]>>16);
	g_txData[27] = (uint8)(temp[5]>>24);

	if( time_count == 0)
	{
		time_count++;
		count = 7*4;

		UART_send_data(g_txData, &count);
	}
	else if( time_count == 999)
	{
		count = 7*4;
		UART_send_data(g_txData+4, &count);
		time_count = 0;
	}
	else
	{
		time_count++;
		count = 6*4;
		UART_send_data(g_txData+4, &count);
	}
}



