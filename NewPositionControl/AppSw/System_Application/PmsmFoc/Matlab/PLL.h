/*
 * PLL.h
 *
 *  Created on: 2024Äê2ÔÂ5ÈÕ
 *      Author: Administrator
 */

#ifndef APPSW_SYSTEM_APPLICATION_PMSMFOC_CONTROLMODULES_PLL_H_
#define APPSW_SYSTEM_APPLICATION_PMSMFOC_CONTROLMODULES_PLL_H_

#include "rtwtypes.h"

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  real_T UnitDelay_DSTATE;             /* '<S3>/Unit Delay' */
  real_T Integrator_DSTATE;            /* '<S35>/Integrator' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T MulHighCurAlpha;              /* '<Root>/alpha' */
  real_T MulHighCurBeta;               /* '<Root>/beta' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T ThetaEst;                     /* '<Root>/ThetaEst' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Model entry point functions */
extern void QPLL_initialize(void);
extern void QPLL_step(void);

#endif
