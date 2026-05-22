/*
 * Core_DTS.h
 *
 *  Created on: 2023骞�鏈�1鏃�
 *      Author: zhaopinyong
 */

#ifndef CORE_DTS_H_
#define CORE_DTS_H_


#include "ConfigurationIsr.h"
#include "IfxDts_Dts.h"
#include "PmsmFoc_Functions.h"
#include "Monitoring_Main.h"

IFX_EXTERN void DtsBasic_init(void);
IFX_EXTERN void DtsGet_Value(TemperatureMCU* const TemperaMCU);

#endif /* CORE_DTS_H_ */
