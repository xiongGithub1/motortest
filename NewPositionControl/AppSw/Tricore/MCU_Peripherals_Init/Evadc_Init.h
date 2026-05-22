/*
 * Evadc_Init.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef EVADC_INIT_H_
#define EVADC_INIT_H_

#include "IfxEvadc_Adc.h"
#include "PmsmFoc_UserConfig.h"
#include "PmsmFoc_Functions.h"

typedef struct
{
    IfxEvadc_Adc evadc; /* EVADC handle*/
    IfxEvadc_Adc_Group adcGroup0;
    IfxEvadc_Adc_Group adcGroup1;
    IfxEvadc_Adc_Group adcGroup2;
    IfxEvadc_Adc_Group adcGroup3;

    IfxEvadc_Adc_Group adcGroup8;
    IfxEvadc_Adc_Group adcGroup9;
} Adc_Evadc;

extern Adc_Evadc adcEvadc;

/******************************************************************************/
/*-------------------------Global Function Prototypes-------------------------*/
/******************************************************************************/
IFX_EXTERN void PmsmFoc_EvadcInitEvadc(MotorControl* const motorCtrl);


#endif /* EVADC_INIT_H_ */
