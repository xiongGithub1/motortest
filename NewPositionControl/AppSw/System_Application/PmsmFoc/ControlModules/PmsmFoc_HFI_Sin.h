/*
 * PmsmFoc_HFI_Sin.h
 *
 *  Created on: 2024年2月6日
 *      Author: Administrator
 */

#ifndef PMSMFOC_HFI_SIN_H_
#define PMSMFOC_HFI_SIN_H_

#include "PmsmFoc_Functions.h"
#include "rtwtypes.h"



#define FOC_FREQ 	10000
#define HFI_INJ_FREQ 200		//PWM频率10K，输出500hz信号

#define HFI_CNT_FLAG FOC_FREQ/HFI_INJ_FREQ

#define HFI_TO_FLUX_UP_HZ       15.0f
#define HFI_TO_FLUX_DOWN_HZ     12.0f
#define HFI_TO_FLUX_UP_FLAG     HFI_TO_FLUX_UP_HZ*2.0f*PI
#define HFI_TO_FLUX_DOWN_FLAG   HFI_TO_FLUX_DOWN_HZ*2.0f*PI


typedef struct
{
	float hfi_inj_cos_volt;				//高频注入电压值
	float hfi_inj_sin_volt;				//高频余弦电压值
	uint8 hfi_direction_finish_flag;
	uint8 d_direction;
	uint8 d_direction_step1;
	float theta;
	float injVolt;

	CplxStdReal idq;
	uint8 		count;

}HFI_SQUARE_SIN_DEF;
extern HFI_SQUARE_SIN_DEF HFI_Square_Sin;


typedef struct
{
	float states0;
	float states1;
	float b0;
	float b1;
	float b2;
	float a0;
	float a1;
	float a2;
	float gain0;
	float gain1;
}IIR_BUTTERWORTH_DEF;

typedef struct
{
	IIR_BUTTERWORTH_DEF WE_IIR_LPF_Par;
	IIR_BUTTERWORTH_DEF D_IIR_LPF_Par;
	IIR_BUTTERWORTH_DEF Q_IIR_LPF_Par;
	IIR_BUTTERWORTH_DEF Q_IIR_BPF_Par;
	IIR_BUTTERWORTH_DEF ERR_IIR_LPF_Par;
}FILTER;

extern FILTER filter;

extern uint8_T d_direction_ok;
extern uint8_T d_direction_flag;
extern uint16 hfi_to_flux_cnt;

extern float filter1, filter2, filter3, filter4, filter5;

extern void HFI_Init(HFI_SQUARE_SIN_DEF* HFI_Square_Sin);
extern void IIR_Butterworth(float in,float* out,IIR_BUTTERWORTH_DEF* iir_butterworth_temp);
extern void d_direction_process(PmsmFoc* foc, HFI_SQUARE_SIN_DEF* HFI_Square_Sin);
void HFI_Process(PmsmFoc* foc, HFI_SQUARE_SIN_DEF* HFI_Square_Sin);
extern float out_out;


#endif /* PMSMFOC_HFI_SIN_H_ */
