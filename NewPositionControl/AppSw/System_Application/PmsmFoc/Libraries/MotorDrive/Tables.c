/*
 * Tables.c
 *
 *  Created on: 2023Äê6ÔÂ17ÈÕ
 *      Author: zhaopinyong
 */

#include "Tables.h"
#include "Math.h"


StdReal sinCosVector[14];

#if CONST_LOOKUP_TABLES == 0
#if STD_REAL_TYPE == STD_REAL_FIX_POINT_16
LOOKUP_TABLE uint16 sinCosTable[COSSIN_TABLE_SIZE + (COSSIN_TABLE_SIZE / 4)];
#elif STD_REAL_TYPE == STD_REAL_FIX_POINT_32
LOOKUP_TABLE uint32 sinCosTable[COSSIN_TABLE_SIZE + (COSSIN_TABLE_SIZE / 4)];
#else
LOOKUP_TABLE StdReal sinCosTable[COSSIN_TABLE_SIZE + (COSSIN_TABLE_SIZE / 4)];
#endif
#endif

LOOKUP_TABLE StdReal* cosTable = &(sinCosTable[COSSIN_TABLE_SIZE / 4]);

/*
ArctanTableLow[0..512[  = atan(x) for x = [0, 4[, step = 8 / 512. Factor x=128
ArctanTableHigh[0..512[ = atan(x) for x = [0, 64[, step = 64 / 512. Factor x= 8
*/


#if STD_REAL_TYPE == STD_REAL_FLOAT_32
#define ARCTAN_LIMIT_LOW_SR         ((StdRealLong)ARCTAN_LIMIT_LOW)
#define ARCTAN_LIMIT_HIGH_SR        ((StdRealLong)ARCTAN_LIMIT_HIGH)
#else
#define ARCTAN_LIMIT_LOW_SR         ((StdRealLong)(FORMAT_INT_TO_FIXPOINT32(ARCTAN_LIMIT_LOW / 65536)))    // Format Q16.16
#define ARCTAN_LIMIT_HIGH_SR        ((StdRealLong)(FORMAT_INT_TO_FIXPOINT32(ARCTAN_LIMIT_HIGH / 65536)))    // Format Q16.16

#endif

#if CONST_LOOKUP_TABLES == 0
sint16 arctanTableLow[ARCTAN_TABLE_LOW_SIZE];
sint16 arctanTableHigh[ARCTAN_TABLE_HIGH_SIZE];
#endif

#ifndef OBJECT_NO_INIT
void LookUp_Init(void)
{
    sint32 k;

    for (k = 1; k <= 6; k++)
    {
        sinCosVector[((k-1)*2)]   = FLOAT32_TO_STD_REAL((sqrt(3)/PI)*sin(((k-1)*PI)/3), STD_REAL_SHIFT_Q1_y);
        sinCosVector[((k-1)*2)+1] = FLOAT32_TO_STD_REAL((sqrt(3)/PI)*cos(((k-1)*PI)/3), STD_REAL_SHIFT_Q1_y);
    }
    sinCosVector[12] = FLOAT32_TO_STD_REAL((sqrt(3)/PI)*sin(((1-1)*PI)/3), STD_REAL_SHIFT_Q1_y);
    sinCosVector[13] = FLOAT32_TO_STD_REAL((sqrt(3)/PI)*cos(((1-1)*PI)/3), STD_REAL_SHIFT_Q1_y);

    cosTable = (LOOKUP_TABLE StdReal*) &sinCosTable[COSSIN_TABLE_SIZE / 4];

#if CONST_LOOKUP_TABLES == 0
    for (k = 0; k < (COSSIN_TABLE_SIZE + (COSSIN_TABLE_SIZE / 4)); k++)
    {
        sinCosTable[k] = FLOAT32_TO_STD_REAL(sin((k * 2 * PI) / COSSIN_TABLE_SIZE), STD_REAL_SHIFT_Q1_y);
    }
    {
        float32 Step;
        Step = ARCTAN_LIMIT_LOW / ARCTAN_TABLE_LOW_SIZE;
        for (k = 0; k < ARCTAN_TABLE_LOW_SIZE; k++)
        {
            arctanTableLow[k] = (sint16)(( (atan(k * Step) / (2.0 * PI)) * (2 * INDEX_PI)));
        }

        Step = ARCTAN_LIMIT_HIGH / ARCTAN_TABLE_HIGH_SIZE;
        for (k = 0; k < ARCTAN_TABLE_HIGH_SIZE; k++)
        {
            arctanTableHigh[k] = (sint16)(( (atan(k * Step) / (2.0 * PI)) * (2 * INDEX_PI)));
        }

    }
#endif
}
#endif

