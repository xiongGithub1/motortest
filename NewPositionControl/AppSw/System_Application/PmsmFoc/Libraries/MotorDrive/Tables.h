/*
 * Table.h
 *
 *  Created on: 2023Äê6ÔÂ17ÈÕ
 *      Author: zhaopinyong
 */

#ifndef TABLES_H_
#define TABLES_H_

#include "Cpu/Std/IfxCpu_Intrinsics.h"
#include "Arith_StdReal.h"
#include "StdReal.h"
//---------------------------------------------------------------------------


// ================================================================
//	define lookup table
//
//
//	OneOverSqrt3=1/sqrt(3)
//
//	SinCosVector
//	Look up table for Sqrt(3)/pi*SIN((k-1)*pi/3) and Sqrt(3)/pi*Cos((k-1)*pi/3)   k=0..6
//
//	SinTable
//  	Look up table for sin(k*pi*2/COSSIN_TABLE_SIZE)   k=0..COSSIN_TABLE_SIZE+COSSIN_TABLE_SIZE/4
//
//
// ================================================================

#ifndef CONST_LOOKUP_TABLES
#define CONST_LOOKUP_TABLES   (1)       /**< @brief Default lookup tables are generated and stored in RAM */
#endif

#if (CONST_LOOKUP_TABLES != 0)
#define LOOKUP_TABLE const
#else
#define LOOKUP_TABLE
#endif

extern StdReal sinCosVector[14];

/** @brief Resolution of cosinus and sinus lookup table in bits */
#define COSSIN_TABLE_RESOLUTION (13)

/** @brief Size of the cosinus & sinus lookup table */
#define COSSIN_TABLE_SIZE       (1<<COSSIN_TABLE_RESOLUTION)

extern LOOKUP_TABLE StdReal sinCosTable[COSSIN_TABLE_SIZE + (COSSIN_TABLE_SIZE / 4)];
extern LOOKUP_TABLE StdReal* cosTable;

#define INDEX_PI   (COSSIN_TABLE_SIZE / 2)

#ifndef OBJECT_NO_INIT
void LookUp_Init(void);
#endif

IFX_INLINE StdReal LookUp_Sinus(sint16 index)
{
    index &= COSSIN_TABLE_SIZE - 1;
    return sinCosTable[index];
}

IFX_INLINE StdReal LookUp_Cosinus(sint16 index)
{
    index &= (COSSIN_TABLE_SIZE - 1);
    return cosTable[index];
}

IFX_INLINE CplxStdReal LookUp_CosinusSinus(sint16 index)
{
    CplxStdReal result;
    index &= COSSIN_TABLE_SIZE - 1;
    result.imag = sinCosTable[index];
    result.real = cosTable[index];
    return result;
}


#define ARCTAN_TABLE_LOW_SIZE    (512)
#define ARCTAN_TABLE_HIGH_SIZE   (512)

#define ARCTAN_LIMIT_LOW         (4)
#define ARCTAN_LIMIT_HIGH        (64)


extern LOOKUP_TABLE sint16 arctanTableLow[ARCTAN_TABLE_LOW_SIZE];
extern LOOKUP_TABLE sint16 arctanTableHigh[ARCTAN_TABLE_HIGH_SIZE];
sint16 LookUp_Arctan(StdReal x, StdReal y);



#endif /* TABLE_H_ */
