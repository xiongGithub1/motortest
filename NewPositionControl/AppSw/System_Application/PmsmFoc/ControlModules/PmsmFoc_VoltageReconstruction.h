/*
 * PmsmFoc_VoltageReconstruction.h
 *
 *  Created on: 2023.12.9
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_VOLTAGERECONSTRUCTION_H_
#define PMSMFOC_VOLTAGERECONSTRUCTION_H_

typedef struct
{
	uint32  preiod;
	uint32  duty;
    uint32  CurrentCount;
    uint32  NewDataCount;
    uint32  TimeoutCount;
    float32  duty_cycle;
}TIM;


typedef struct
{
	TIM PFB1;
	TIM PFB2;
	TIM PFB3;
}TLE9180_PFB;

extern TLE9180_PFB tle9180pfb;

extern void TLE9180_PFB1Handler(void);
extern void TLE9180_PFB2Handler(void);
extern void TLE9180_PFB3Handler(void);


#endif /* PMSMFOC_VOLTAGERECONSTRUCTION_H_ */
