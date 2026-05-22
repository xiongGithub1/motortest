/*
 * PmsmFoc_OtherSense.h
 *
 *  Created on: 2023骞�鏈�0鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_OTHERSENSE_H_
#define PMSMFOC_OTHERSENSE_H_


#include "PmsmFoc_SensorAdc.h"


typedef struct
{
    sint32 curCH1;                      /**< \brief CH1 raw sum */
    sint32 curCH2;                      /**< \brief CH2 raw sum */
    sint32 curCH3;                      /**< \brief CH3 raw sum */
    sint32 curCH4;                      /**< \brief CH4 raw sum */
} TempBattery_Calibration;

typedef struct
{
    PmsmFoc_SensorAdc               TemperatureMos;
    PmsmFoc_SensorAdc               TemperaturePower;
    PmsmFoc_SensorAdc               VoltageBattery;
    TempBattery_Calibration         calibration;
} TempBatterySense;

IFX_EXTERN void PmsmFoc_TempPower_ADC_Trigger(void);
IFX_EXTERN void PmsmFoc_TempMos_BattVolt_ADC_Trigger(void);
IFX_EXTERN void PmsmFoc_getRawTempPowerValues(TempBatterySense* const tempBatterySense);
IFX_EXTERN void PmsmFoc_getRawBattVlotValues(TempBatterySense* const tempBatterySense);


#endif /* PMSMFOC_OTHERSENSE_H_ */
