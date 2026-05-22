/*
 * Gpt12.h
 *
 *  Created on: 2023Äê7ÔÂ27ÈÕ
 *      Author: zhaopinyong
 */

#ifndef GPT12_H_
#define GPT12_H_

#include <Ifx_Types.h>
#include "ConfigurationIsr.h"
#include "IfxGpt12_reg.h"
#include "IfxGpt12.h"


#define GPT12_T2_TIMER		50


//#define GPT12_T4_TIMER      5000 //50hz
//#define GPT12_T4_TIMER      2500//100hz
//#define GPT12_T4_TIMER		930 //250hz
#define GPT12_T4_TIMER 		1600//150hz

#define GPT12_T2_TIMER1		50
#define GPT12_T2_TIMER2		1

#define GPT12_T6_TIMER 		25000
#define GPT12_T5_TIMER1      80
#define GPT12_T5_TIMER2      3

IFX_EXTERN void Gpt12_T2_init(void);
IFX_EXTERN void Gpt12_T6_init(void);
IFX_EXTERN void initGpt12_T4_Timer(void);
extern void Gpt12_T5_init(void);
#endif /* GPT12_H_ */
