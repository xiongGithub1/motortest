/*
 * PmsmFoc_FPT183Sense.c
 *
 *  Created on: 2023éªžï¿½éˆï¿½0éƒï¿½
 *      Author: zhaopinyong
 */

#include "Evadc_Init.h"
#include "PmsmFoc_FPT183Sense.h"
#include "Main_Program.h"
#include "stm.h"

/*
 * trigger ADC transition to get pressure value with FPT183
 */
void PmsmFoc_PFT183_ADC_Trigger(void)
{
//	if(MODULE_EVADC.G[3].ARBCFG.B.BUSY == 0)
	{
		MODULE_EVADC.G[3].Q[1].QMR.B.TREV = 1;
	}
}

/*
 * to get ADC transition value with TEMP2
 *
 * how to the call:  PmsmFoc_getRawFPT183Values(&g_motorControl.inverter.fptSense);
 */
/*
 * parameter: 25Mpa/4v=6.25, 5V/4096=0.001220703125 165¡æ/4=41.25
 * */
void PmsmFoc_getRawFPT183Values(FPT183Sense* const fpt183Sense)
{
	if (MODULE_EVADC.G[3].RESD[3].B.VF) /* Determine whether the value is valid  */
	{
		MODULE_EVADC.G[3].RESD[3].B.VF = 0;

		fpt183Sense->curFPT183_ch1.rawvalue = IfxEvadc_Adc_getResult(&fpt183Sense->curFPT183_ch1.adcChannel).B.RESULT;
		fpt183Sense->curFPT183_ch2.rawvalue = IfxEvadc_Adc_getResult(&fpt183Sense->curFPT183_ch2.adcChannel).B.RESULT;
		fpt183Sense->curFPT183_ch3.rawvalue = IfxEvadc_Adc_getResult(&fpt183Sense->curFPT183_ch3.adcChannel).B.RESULT;
		fpt183Sense->curFPT183_ch4.rawvalue = IfxEvadc_Adc_getResult(&fpt183Sense->curFPT183_ch4.adcChannel).B.RESULT;

		fpt183Sense->curFPT183_ch1.value = fpt183Sense->curFPT183_ch1.rawvalue * 0.0012207;
//		fpt183Sense->curFPT183_ch1.PressureValue = (fpt183Sense->curFPT183_ch1.value - 4.4f) * 6.25;
		fpt183Sense->curFPT183_ch1.PressureValue = (fpt183Sense->curFPT183_ch1.value - 0.52f) * 6.25;

		fpt183Sense->curFPT183_ch2.value = fpt183Sense->curFPT183_ch2.rawvalue * 0.0012207;
//		temperatureAndPressureSeparationF(&fpt183Sense->curFPT183_ch2);
		fpt183Sense->curFPT183_ch2.PressureValue = (fpt183Sense->curFPT183_ch2.value - 0.50f) * 6.25;



		fpt183Sense->curFPT183_ch3.value = fpt183Sense->curFPT183_ch3.rawvalue * 0.0012207;
		fpt183Sense->curFPT183_ch3.PressureValue = (fpt183Sense->curFPT183_ch3.value - 0.51f) * 6.25;
//		fpt183Sense->curFPT183_ch3.PressureValue = (fpt183Sense->curFPT183_ch3.value) * 4;


		fpt183Sense->curFPT183_ch4.value = fpt183Sense->curFPT183_ch4.rawvalue * 0.0012207;
//		fpt183Sense->curFPT183_ch4.PressureValue = (fpt183Sense->curFPT183_ch4.value) * 4;
		fpt183Sense->curFPT183_ch4.PressureValue = (fpt183Sense->curFPT183_ch4.value - 0.51f) * 6.25;
//		temperatureAndPressureSeparationF(&fpt183Sense->curFPT183_ch4);
	}
}
void temperatureAndPressureSeparationF(PmsmFoc_SensorAdc *Fpt183chx)
{
	static uint16 timeCount = 0;
	static uint8 Step = 0;
//	IfxPort_setPinMode(&MODULE_P00, 8, IfxPort_Mode_outputPushPullGeneral);

	if (Fpt183chx->value > 4.8 && Step == 0) //HRFB
	{
		if (timeCount == 0)
		{
			DetaTime.FPtSense.time1 = Stm_GetSystemClock();
//			IfxPort_setPinState(&MODULE_P00, 8, IfxPort_State_low);
		}

		timeCount++;
		if (timeCount > 30)
		{
			Step++;
			timeCount = 0;

//			IfxPort_setPinState(&MODULE_P00, 8, IfxPort_State_high);
		}
	}
	else if (Fpt183chx->value < 0.3 && Step == 1) //LRFB
	{

		timeCount++;
		if (timeCount > 30)
		{
			Step++;
			timeCount = 0;
		}
	}
	else if (Step == 2) //get temperature value
	{

		if (Fpt183chx->value > 0.45 && Fpt183chx->value < 4.65)
		{
			if (timeCount == 0)
			{
				DetaTime.FPtSense.time1 = Stm_GetSystemClock();
				//			IfxPort_setPinState(&MODULE_P00, 8, IfxPort_State_low);
			}

			timeCount++;
//			Fpt183chx->tempValue = ((4.47f - Fpt183chx->value) * 41.25f - 40.0f);
			if (timeCount < 25)
			{
				Fpt183chx->tempValue = ((4.47f - Fpt183chx->value) * 41.25f - 40.0f);
//				Fpt183chx->tempValue = Fpt183chx->value;
			}
			else if(timeCount>45)
			{
				Step++;
				timeCount = 0;
				DetaTime.FPtSense.time2 = Stm_GetSystemClock();
				DetaTime.FPtSense.detatime = (DetaTime.FPtSense.time2 - DetaTime.FPtSense.time1);
			}

		}
	}
	else if (Step == 3) //get Pressure value
	{

		if (Fpt183chx->value > 0.51 && Fpt183chx->value < 4.55)
		{
			Fpt183chx->PressureValue = (4.47f - Fpt183chx->value) * 6.25;
//			Fpt183chx->PressureValue = Fpt183chx->value;
			timeCount++;
			if (timeCount > 100)
			{
				Step = 0;
				timeCount = 0;
			}
		}
	}
}
