#ifndef FILTER_H_
#define FILTER_H_

#include <stddef.h>
#include "Ifx_Types.h"

/*
#define CUT_OFF_50HZ_10K           	(float)(50.0f)													//截止频率
#define RUN_FRE_10KHZ		        (float)0.0001f													//滤波器运行频率
#define FEEDBACK_50HZ_10K	       	(float)(1.0f / (1+M_TWOPI*CUT_OFF_50HZ_10K*RUN_FRE_10KHZ))		//前馈参数
#define FEEDWARD_50HZ_10K			(float)(1.0f-FEEDBACK_50HZ_10K)									//反馈参数


#define CUT_OFF_400HZ_10K           (float)(400.0f)													//截止频率
#define RUN_FRE_10KHZ			    (float)0.0001f													//滤波器运行频率
#define FEEDBACK_400HZ_10K	       	(float)(1.0f / (1+M_TWOPI*CUT_OFF_400HZ_10K*RUN_FRE_10KHZ))		//前馈参数
#define FEEDWARD_400HZ_10K			(float)(1.0f-FEEDBACK_400HZ_10K)								//反馈参数
*/

#define FEEDBACK_10HZ_200HZ			0.7609F
#define FEEDWARD_10HZ_200HZ		 	0.2391F

#define FEEDBACK_50HZ_1K			0.7610F
#define FEEDWARD_50HZ_1K		 	0.2390F

#define FEEDBACK_20HZ_1K			0.8884F
#define FEEDWARD_20HZ_1K			0.1116F

#define FEEDBACK_5HZ_1K				0.9696F
#define FEEDWARD_5HZ_1K				0.0304F

#define FEEDBACK_5HZ_100HZ			0.7610F
#define FEEDWARD_5HZ_100HZ			0.2390F

#define FEEDBACK_50HZ_10K			0.9696F
#define FEEDWARD_50HZ_10K			0.0304F

#define FEEDBACK_400HZ_10K			0.8884F
#define FEEDWARD_400HZ_10K			0.1116F

#define FEEDBACK_1KHZ_10K			0.6143F
#define FEEDWARD_1KHZ_10K			0.3857F


//1Hz高通滤波器 系数
#define FEEDWARD_HILL_1HZ			(float)0.999685939389359568
#define FEEDBACK_HILL_1HZ			(float)-0.999371878778719136


IFX_INLINE void filter_simple(float input, float *output, float feedward, float feedback)
{
	float output_old;

	output_old = *output;
	*output = feedback*output_old + input*feedward;
}


IFX_INLINE void filter_hill_simple(float input, float *output, float feedward, float feedback)
{
	static float a, a_old;

	input *= feedward;
	a_old = a;
	a = input - a_old * feedback;
	*output = a - a_old;
}


#endif /* FILTER_H_ */
