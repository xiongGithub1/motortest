/*
 * PmsmFoc_HFI_Sin.c
 *
 *  Created on: 2024.2.6
 *      Author: Administrator
 */


#include "PmsmFoc_HFI_Sin.h"
#include "math.h"

FILTER filter;

HFI_SQUARE_SIN_DEF HFI_Square_Sin;


float HFI_inj_volt_amp_temp;
uint8_T HFI_inj_volt_amp_ok;
uint16_T HFI_inj_volt_amp_ok_cnt;
uint8_T id_index;
float id_max;
float id_min;
uint16_T d_direction_ok_cnt1;
uint16_T d_direction_ok_cnt2;

uint16 temp1;
uint16 temp2;

void IIR_Butterworth_Coefficient_Init(float temp[8],IIR_BUTTERWORTH_DEF* iir_butterworth_temp)
{
  iir_butterworth_temp->b0 = temp[0];
  iir_butterworth_temp->b1 = temp[1];
  iir_butterworth_temp->b2 = temp[2];
  iir_butterworth_temp->a0 = temp[3];
  iir_butterworth_temp->a1 = temp[4];
  iir_butterworth_temp->a2 = temp[5];
  iir_butterworth_temp->gain0 = temp[6];
  iir_butterworth_temp->gain1 = temp[7];
  iir_butterworth_temp->states0 = 0.0f;
  iir_butterworth_temp->states1 = 0.0f;
}

void IIR_Butterworth(float in,float* out,IIR_BUTTERWORTH_DEF* iir_butterworth_temp)
{
  float temp;

  /*temp      	w[n]
   * states0    w[n-1]
   * states1    w[n-2]
   * in         x[n]
   * out        y[n]
   */
  temp =((iir_butterworth_temp->gain0 * in)
		  - (iir_butterworth_temp->a1 * iir_butterworth_temp->states0))
			- ((iir_butterworth_temp->a2) * iir_butterworth_temp->states1);

  *out = (((iir_butterworth_temp->b0 * temp)
		  + (iir_butterworth_temp->b1 * iir_butterworth_temp->states0))
		  	  + (iir_butterworth_temp->b2 * iir_butterworth_temp->states1))*iir_butterworth_temp->gain1;


  iir_butterworth_temp->states1 = iir_butterworth_temp->states0;
  iir_butterworth_temp->states0 = temp;
}

void HFI_Init(HFI_SQUARE_SIN_DEF* HFI_Square_Sin)
{
	float D_IIR_LPF_Coeff[8]={1.0f,1.0f,0.0f,1.0f,-0.969067417193793301f,0.0f,0.0154662914031034,1.0f};
	float Q_IIR_LPF_Coeff[8]={1.0f,1.0f,0.0f,1.0f,-0.969067417193793301f,0.0f,0.0154662914031034,1.0f};

	IIR_Butterworth_Coefficient_Init(D_IIR_LPF_Coeff,&filter.D_IIR_LPF_Par);
	IIR_Butterworth_Coefficient_Init(Q_IIR_LPF_Coeff,&filter.Q_IIR_LPF_Par);

	HFI_Square_Sin->count = 0;
	HFI_Square_Sin->injVolt = 1.5f;
	HFI_Square_Sin->d_direction_step1 = 0;
	HFI_inj_volt_amp_ok = 0;
	id_index = 0;
}

void inject_high_freqyency(HFI_SQUARE_SIN_DEF* HFI_Square_Sin)
{
	float hfi_cos, hfi_sin;
	float temp1, temp2;

	if(HFI_Square_Sin->count >= HFI_CNT_FLAG)	//高频注入200hz
	{
		HFI_Square_Sin->count = 0;
	}
	temp1 = (float)HFI_Square_Sin->count;
	temp2 = HFI_CNT_FLAG;
	hfi_cos = cos((temp1/temp2)*6.283185307179584);
	hfi_sin = sin((temp1/temp2)*6.283185307179584);

	if(HFI_inj_volt_amp_ok == 0)
	{
		if(HFI_inj_volt_amp_temp < HFI_Square_Sin->injVolt)
		{
			HFI_inj_volt_amp_temp += 0.01f;
		}
		else
		{
			if(HFI_inj_volt_amp_ok_cnt>200)	//待注入幅值稳定后，再延时0.02秒后认为是幅值OK，可以开始极性判断
			{
				HFI_inj_volt_amp_ok = 1;
			}
			else
			{
				HFI_inj_volt_amp_ok_cnt++;
			}
		}
	}
	else
	{
		HFI_inj_volt_amp_temp = HFI_Square_Sin->injVolt;
	}

	HFI_Square_Sin->hfi_inj_cos_volt = hfi_cos * HFI_inj_volt_amp_temp;	//cos * 电压赋值 = 注入的高频电压幅值
	HFI_Square_Sin->hfi_inj_sin_volt = hfi_sin;


	HFI_Square_Sin->count++;
}

void HFI_Process(PmsmFoc* foc, HFI_SQUARE_SIN_DEF* HFI_Square_Sin)
{
	inject_high_freqyency(HFI_Square_Sin);

	IIR_Butterworth(foc->idqMeas.real, &HFI_Square_Sin->idq.real, &filter.D_IIR_LPF_Par);			//Id的低通滤波，滤除高频信号，给PID电流环使用
	IIR_Butterworth(foc->idqMeas.imag, &HFI_Square_Sin->idq.imag, &filter.Q_IIR_LPF_Par);			//Iq的低通滤波，滤除高频信号，给PID电流环使用
}

/* 函数功能：D轴正角度辨识
 *
 * 输入参数1：in_temp      Id电流
 *
 */
float id_min1;
void d_direction_process(PmsmFoc* foc, HFI_SQUARE_SIN_DEF* HFI_Square_Sin)
{

	if(HFI_inj_volt_amp_ok == 1)
	{
		if(HFI_Square_Sin->hfi_direction_finish_flag == 0)
		{
			if(id_index<(HFI_CNT_FLAG))
			{
				if(foc->idqMeas.real > id_max)
				{
					id_max = foc->idqMeas.real;
				}
				if(foc->idqMeas.real < id_min)
				{
					id_min = foc->idqMeas.real;
				}
				id_index++;
			}
			else
			{
				if(id_min == 0 || id_max == 0)
				{
					id_index = 0;
				}
				else
				{
					id_min = id_min>0 ? id_min : -id_min;

					id_min1 = id_min + 2;

					if(id_max > id_min1)
					{
						if(d_direction_ok_cnt1>2)		//Test it several times
						{
							HFI_Square_Sin->d_direction = 1;
							HFI_Square_Sin->hfi_direction_finish_flag = 1;

						}
						d_direction_ok_cnt2 = 0;
						d_direction_ok_cnt1 ++;
					}
					else if(id_max < id_min1)
					{
						if(d_direction_ok_cnt2>2)
						{
							HFI_Square_Sin->d_direction = 2;
							HFI_Square_Sin->hfi_direction_finish_flag = 1;
						}
						d_direction_ok_cnt1 = 0;
						d_direction_ok_cnt2 ++;
					}
					id_max = 0.0f;
					id_min = 0.0f;
				}

			}
		}
	}
}



