/*
 * PmsmFoc_CurrentThreeShuntSense.c
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#include "Ifx_Types.h"
#include "PmsmFoc_CurrentThreeshuntSense.h"
#include "PmsmFoc_UserConfig.h"
#include "PmsmFoc_Inverter.h"
#include "TLE9180.h"
#include "PmsmFoc_Functions.h"

void PmsmFoc_PhaseCurrentSense_init(PhaseCurrentSense * const phaseCurrentSense)
{
	//TODO: actually this code could be removed and moved to reset cal status function


	switch(ifxTLE9180.receiveBuffer[0x20].B.DATA & 0x7)
	{
	case 0:
		phaseCurrentSense->curVO1.gain = 15.71;
		phaseCurrentSense->curVO2.gain = 15.71;
		phaseCurrentSense->curVO3.gain = 15.71;
		break;
	case 1:
		phaseCurrentSense->curVO1.gain = 19.56;
		phaseCurrentSense->curVO2.gain = 19.56;
		phaseCurrentSense->curVO3.gain = 19.56;
		break;
	case 2:
		phaseCurrentSense->curVO1.gain = 23.35;
		phaseCurrentSense->curVO2.gain = 23.35;
		phaseCurrentSense->curVO3.gain = 23.35;
		break;
	case 3:
		phaseCurrentSense->curVO1.gain = 26.90;
		phaseCurrentSense->curVO2.gain = 26.90;
		phaseCurrentSense->curVO3.gain = 26.90;
		break;
	case 4:
		phaseCurrentSense->curVO1.gain = 30.81;
		phaseCurrentSense->curVO2.gain = 30.81;
		phaseCurrentSense->curVO3.gain = 30.81;
		break;
	case 5:
		phaseCurrentSense->curVO1.gain = 34.45;
		phaseCurrentSense->curVO2.gain = 34.45;
		phaseCurrentSense->curVO3.gain = 34.45;
		break;
	case 6:
		phaseCurrentSense->curVO1.gain = 38.13;
		phaseCurrentSense->curVO2.gain = 38.13;
		phaseCurrentSense->curVO3.gain = 38.13;
		break;
	case 7:
		phaseCurrentSense->curVO1.gain = 83.19;
		phaseCurrentSense->curVO2.gain = 83.19;
		phaseCurrentSense->curVO3.gain = 83.19;
		break;
	}

	switch(ifxTLE9180.receiveBuffer[0x23].B.DATA & 0xC0)
	{
	case 0:
		phaseCurrentSense->curVO1.offset= 0.5;
		phaseCurrentSense->curVO2.offset= 0.5;
		phaseCurrentSense->curVO3.offset= 0.5;
		phaseCurrentSense->curVRO.offset= 0.5;
		break;
	case 0x40:
		phaseCurrentSense->curVO1.offset= 1.65;
		phaseCurrentSense->curVO2.offset= 1.65;
		phaseCurrentSense->curVO3.offset= 1.65;
		phaseCurrentSense->curVRO.offset= 1.65;
		break;
	case 0x80:
		phaseCurrentSense->curVO1.offset= 2.5;
		phaseCurrentSense->curVO2.offset= 2.5;
		phaseCurrentSense->curVO3.offset= 2.5;
		phaseCurrentSense->curVRO.offset= 2.5;
		break;
	}
	phaseCurrentSense->curVRO.gain = 1.0;
	phaseCurrentSense->curINV.gain = 1.0;
	phaseCurrentSense->curINV.offset = 0.0;
}

void PmsmFoc_PhaseCurrentSense_getRawPhaseCurrentValues(PhaseCurrentSense* const phaseCurrentSense)
{
	if(MODULE_EVADC.G[0].RESD[1].B.VF) /* Determine whether the value is valid  */
	{
		MODULE_EVADC.G[0].RESD[1].B.VF = 0;

		double sample_curr_con_factor;

		phaseCurrentSense->curVRO.rawvalue = IfxEvadc_Adc_getResult(&phaseCurrentSense->curVRO.adcChannel).B.RESULT;
		phaseCurrentSense->curVO1.rawvalue = IfxEvadc_Adc_getResult(&phaseCurrentSense->curVO1.adcChannel).B.RESULT;
		phaseCurrentSense->curVO2.rawvalue = IfxEvadc_Adc_getResult(&phaseCurrentSense->curVO2.adcChannel).B.RESULT;
		phaseCurrentSense->curVO3.rawvalue = IfxEvadc_Adc_getResult(&phaseCurrentSense->curVO3.adcChannel).B.RESULT;

		phaseCurrentSense->curINV.rawvalue = IfxEvadc_Adc_getResult(&phaseCurrentSense->curINV.adcChannel).B.RESULT;
		phaseCurrentSense->curINV.value = phaseCurrentSense->curINV.rawvalue * VBUS_CONVERSION_FACTOR;

		sample_curr_con_factor = SAMPLE_CURR_CON_FACTOR;
		phaseCurrentSense->curVO1.value = ((float)phaseCurrentSense->curVRO.rawvalue - (float)phaseCurrentSense->curVO1.rawvalue) * sample_curr_con_factor;
		phaseCurrentSense->curVO2.value = ((float)phaseCurrentSense->curVRO.rawvalue - (float)phaseCurrentSense->curVO2.rawvalue) * sample_curr_con_factor;
		phaseCurrentSense->curVO3.value = ((float)phaseCurrentSense->curVRO.rawvalue - (float)phaseCurrentSense->curVO3.rawvalue) * sample_curr_con_factor;
		phaseCurrentSense->curVRO.value = (float)phaseCurrentSense->curVRO.rawvalue/(float)4095 * 5.0f;
	}
}

void PmsmFoc_CurrentThreeShunt_Software_Trigger(void)
{
//	if(MODULE_EVADC.G[3].ARBCFG.B.BUSY == 0)
	{
    	MODULE_EVADC.G[0].Q[0].QMR.B.TREV = 1;
    	MODULE_EVADC.G[2].Q[0].QMR.B.TREV = 1;
    	MODULE_EVADC.G[3].Q[0].QMR.B.TREV = 1;
	}
}




