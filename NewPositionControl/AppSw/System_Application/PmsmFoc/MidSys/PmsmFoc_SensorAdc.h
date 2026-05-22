/*
 * PmsmFoc_SensorAdc.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_SENSORADC_H_
#define PMSMFOC_SENSORADC_H_

#include "IfxEvadc_Adc.h"


typedef struct
{
    IfxEvadc_Adc_Channel        adcChannel;
    uint32                      rawvalue;
    float32                     gain;
    float32                     offset;
    float32                     value;
    float32    					PressureValue;
    float32    					tempValue;
} PmsmFoc_SensorAdc;



#endif /* PMSMFOC_SENSORADC_H_ */
