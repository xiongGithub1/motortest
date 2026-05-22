/*
 * hal3930.h
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */

#ifndef HAL3930_H_
#define HAL3930_H_

#include "Ifx_Types.h"
#include "Gtm_TimInit.h"

typedef struct
{
    Result result[2];

}Hal3930;

IFX_EXTERN void hal3930_1Handler(Hal3930 *hal3930);
IFX_EXTERN void hal3930_2Handler(Hal3930 *hal3930);


#endif /* HAL3930_H_ */
