/*
 * Gtm_Tim_Init.h
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */

#ifndef GTM_TIM_INIT_H_
#define GTM_TIM_INIT_H_

#include "IfxGtm_Tim_In.h"

#define TIM_9180PFB   	IfxGtm_Tim_2
#define TIM_3930    	IfxGtm_Tim_2
#define TIM_WHEEL    	IfxGtm_Tim_1

#define TIM_3930_CH1    IfxGtm_Tim_Ch_4
#define TIM_3930_CH2    IfxGtm_Tim_Ch_5

#define TIM_WHEEL_CH1    IfxGtm_Tim_Ch_0
#define TIM_WHEEL_CH2    IfxGtm_Tim_Ch_1
#define TIM_WHEEL_CH3    IfxGtm_Tim_Ch_2
#define TIM_WHEEL_CH4    IfxGtm_Tim_Ch_3

#define TIM_9180PFB_CH1    IfxGtm_Tim_Ch_0
#define TIM_9180PFB_CH2    IfxGtm_Tim_Ch_1
#define TIM_9180PFB_CH3    IfxGtm_Tim_Ch_2

typedef struct
{
	uint32  preiod;
	uint32  duty;
    uint32  CurrentCount;
    uint32  NewDataCount;
    uint32  TimeoutCount;
    float32  duty_cycle;
}Result;

IFX_EXTERN void TIM_Init(void);

IFX_EXTERN void Tim_3930_Init(void);
IFX_EXTERN void Tim_3930_z_Init(void);
IFX_EXTERN void Tim_Wheel_Speed1_Init(void);
IFX_EXTERN void Tim_Wheel_Speed2_Init(void);
IFX_EXTERN void Tim_Wheel_Speed3_Init(void);
IFX_EXTERN void Tim_Wheel_Speed4_Init(void);
IFX_EXTERN void Tim_9180PFB1_Init(void);
IFX_EXTERN void Tim_9180PFB2_Init(void);
IFX_EXTERN void Tim_9180PFB3_Init(void);

#endif /* GTM_TIM_INIT_H_ */
