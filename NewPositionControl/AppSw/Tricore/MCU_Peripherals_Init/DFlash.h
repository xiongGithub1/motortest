/*
 * DFlash.h
 *
 *  Created on: 2023Äê8ÔÂ23ÈÕ
 *      Author: zhaopinyong
 */

#ifndef DFLASH_H_
#define DFLASH_H_

#include <string.h>
#include "Ifx_Types.h"
#include "IfxFlash.h"
#include "IfxCpu.h"
#include "PmsmFoc_Functions.h"


extern void DFlashReadData(uint32 addressOffsetPage, MotorControl* const motorCtrl);
extern void DFlashWriteData(uint32 addressOffsetPage, MotorControl* const motorCtrl);


#endif /* DFLASH_H_ */
