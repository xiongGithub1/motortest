/*
 * fpt183.h
 *
 *  Created on: 2023Äê9ÔÂ1ÈÕ
 *      Author: zhaopinyong
 */

#ifndef FPT183_H_
#define FPT183_H_

#include "Ifx_Types.h"

typedef struct
{
    float Oil_pressure;
    float Oil_pressure_1;
    float Foot_pressure;
    float Foot_Pressure_1;

    float RefOil_pressure;
    float measOil_pressure;

    float RefFoot_pressure;
    float measFoot_pressure;
}Fpt183;

#endif /* FPT183_H_ */
