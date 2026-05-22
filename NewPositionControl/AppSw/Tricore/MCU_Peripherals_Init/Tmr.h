/*
 * Tmr.h
 *
 *  Created on: 2023年6月15日
 *      Author: zhaopinyong
 */

#ifndef TMR_H_
#define TMR_H_

#include "Bsp.h"

/*
 * Timer
 */

#define     TMR_BSP                 10
extern      Ifx_TickTime            bspTime;

IFX_EXTERN void TMR_init(void);
IFX_EXTERN int TMR_getAndSetFlag(Ifx_TickTime *cnt,  uint32 tmr, uint32 mode);



#endif /* TMR_H_ */
