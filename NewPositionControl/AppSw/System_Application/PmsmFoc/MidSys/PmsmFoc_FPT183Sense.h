/*
 * PmsmFoc_FPT183Sense.h
 *
 *  Created on: 2023骞�鏈�0鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_FPT183SENSE_H_
#define PMSMFOC_FPT183SENSE_H_

#include "PmsmFoc_SensorAdc.h"

typedef struct
{
    sint32 curCH1;                      /**< \brief CH1 raw sum */
    sint32 curCH2;                      /**< \brief CH2 raw sum */
    sint32 curCH3;                      /**< \brief CH3 raw sum */
    sint32 curCH4;                      /**< \brief CH4 raw sum */
} FPT183_Calibration;

typedef struct
{
    PmsmFoc_SensorAdc               curFPT183_ch1;
    PmsmFoc_SensorAdc               curFPT183_ch2;
    PmsmFoc_SensorAdc               curFPT183_ch3;
    PmsmFoc_SensorAdc               curFPT183_ch4;
    FPT183_Calibration              calibration;
} FPT183Sense;

/** /brief
 *
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_PFT183_ADC_Trigger(void);
IFX_EXTERN void PmsmFoc_getRawFPT183Values(FPT183Sense* const fpt183Sense);
void temperatureAndPressureSeparationF(PmsmFoc_SensorAdc *Fpt183chx);
#endif /* PMSMFOC_FPT183SENSE_H_ */
