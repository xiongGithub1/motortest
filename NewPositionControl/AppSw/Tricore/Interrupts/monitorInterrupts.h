/*
 * monitorInterrupts.h
 *
 *  Created on: 2023.11.22
 *      Author: zhaopinyong
 */

#ifndef MONITORINTERRUPTS_H_
#define MONITORINTERRUPTS_H_

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxSmu.h"
#include "IfxSrc.h"
#include "Core_DTS.h"
#include "Configuration.h"
#include "ConfigurationIsr.h"

extern void NmiProcess(void);

#endif /* MONITORINTERRUPTS_H_ */
