/*
 * Arith_FixPoint.h
 *
 *  Created on: 2023Äê6ÔÂ17ÈÕ
 *      Author: zhaopinyong
 */

#ifndef ARITH_FIXPOINT_H_
#define ARITH_FIXPOINT_H_

/**
 * \file Arith.FixPoint.h
 *
 * $Revision: $1084.1
 * $Date: $2013-06-26 20:12:46 GMT
 *
 * \defgroup fixpoint_arithmetics Fix-point arithmetics
 *
 * This module implements Fix-point arithmetics.
 *
 * Function naming:
 * __[m][add|sub][m][s]_r(result format)_i(Parameter 1 Format)[_i(...)[_i(Paramter n format)]]
 *     - (result format) : format of the result in the form xQy. for example Q1.15 => 1Q15
 *     - (Parameter n Format) : format of the parameter in the form xQy. for example Q1.15 => 1Q15
 *     - (Parameter n Format) : format of the parameter in the form xI. for example 16 bit value => 16I
 *
 * \note The 1Q15 value must be passed in the upper 16 bits of the data: Value[0..15] = ignored, Value[16..31] = data
 * \note The 16I value must be passed in the lower 16 bits of the data: Value[0..15] = data, Value[16..31] = must contain the extended sign bit
 * \ingroup mod_cpu_arithmetics
 *
 */
#include "Convert.h"
#include "Arith_FixPoint_Tasking.h"


#endif /* ARITH_FIXPOINT_H_ */
