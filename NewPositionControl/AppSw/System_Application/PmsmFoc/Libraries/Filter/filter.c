#include "filter.h"

/*
1,一阶RC低通滤波器  H(S)=Uo/Ui=1/(RCS+1)   截止频率ωc=1/(RC)
2，后项差分法：用(1-z^1)/Ts替代S 得Uo(n)=[1/(1+ωcTs)]Uo(n-1) + [(ωcTs)/(1+ωcTs)]Ui(n)
3，假设10k的滤波器执行周期，截止频率100Hz
   FEEDBACK:  1/(1+ωcTs)=(1/(1+100*6.28*1e-4)) = 0.9409
   FEEDWARD: (ωcTs)/(1+ωcTs)=1-0.9409 = 0.0591

      得：Uo(n)=0.9409Uo(n-1)+0.0591Ui(n)
*/

//void filter_simple(float input, float *output, float feedward, float feedback)
//{
//	float output_old;
//
//	output_old = *output;
//	*output = feedback*output_old + input*feedward;
//}

/*	MATLAB Butterworth 高通滤波器  1阶
 *
 *  输入变量  Input
 *           output
 *           feedward    前馈系数
 *           feedback    反馈系数
 *
 */
//void filter_hill_simple(float input, float *output, float feedward, float feedback)
//{
//	static float a, a_old;
//
//	input *= feedward;
//	a_old = a;
//	a = input - a_old * feedback;
//	*output = a - a_old;
//}
