/*
 * PmsmFoc_OtherSense.c
 *
 *  Created on: 2023骞�鏈�0鏃�
 *      Author: zhaopinyong
 */

#include "PmsmFoc_TempBatterySense.h"
#include "IfxEvadc_Adc.h"

/*
 * trigger ADC transition to get Temp Power value with TEMP2
 */
void PmsmFoc_TempPower_ADC_Trigger(void)
{
	/*  trigger TEMP_2  */
    MODULE_EVADC.G[1].Q[0].QMR.B.TREV = 1;
}

/*
 * trigger ADC transition to get Temp mosfet and battery voltage value with TEMP_2 and CH3/BATTERY
 */
void PmsmFoc_TempMos_BattVolt_ADC_Trigger(void)
{
	/*  trigger TEMP_1 and battery  */
    MODULE_EVADC.G[8].Q[0].QMR.B.TREV = 1;
}

/*
 * to get ADC transition value with TEMP1
 * how to the call:  PmsmFoc_getRawTempPowerValues(&g_motorControl.inverter.tempBatterySense);
 */
void PmsmFoc_getRawTempPowerValues(TempBatterySense* const tempBatterySense)
{
	if(MODULE_EVADC.G[1].RESD[3].B.VF)  /* Determine whether the value is valid  */
	{
		MODULE_EVADC.G[1].RESD[3].B.VF = 0;

		tempBatterySense->TemperaturePower.rawvalue = IfxEvadc_Adc_getResult(&tempBatterySense->TemperaturePower.adcChannel).B.RESULT;
	}
}

/*
 * to get ADC transition value with TEMP_1 and BATTERY
 * how to the call:  PmsmFoc_getRawBattVlotValues(&g_motorControl.inverter.tempBatterySense);
 */
void PmsmFoc_getRawBattVlotValues(TempBatterySense* const tempBatterySense)
{
	if(MODULE_EVADC.G[8].RESD[3].B.VF)  /* Determine whether the value is valid  */
	{
		MODULE_EVADC.G[8].RESD[3].B.VF = 0;

		tempBatterySense->TemperatureMos.rawvalue = IfxEvadc_Adc_getResult(&tempBatterySense->TemperatureMos.adcChannel).B.RESULT;
		tempBatterySense->VoltageBattery.rawvalue = IfxEvadc_Adc_getResult(&tempBatterySense->VoltageBattery.adcChannel).B.RESULT;
	}
}


