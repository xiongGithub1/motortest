/*
 * PLL.c
 *
 *  Created on: 2024Äê2ÔÂ5ÈÕ
 *      Author: Administrator
 */


#include "PLL.h"
#include <math.h>
#include "rtwtypes.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Model step function */
void QPLL_step(void)
{

	  real_T rtb_Integrator;
	  real_T rtb_Sum1;

	  /* Outport: '<Root>/ThetaEst' incorporates:
	   *  UnitDelay: '<S3>/Unit Delay'
	   */
	  rtY.ThetaEst = rtDW.UnitDelay_DSTATE;

	  /* Sum: '<S1>/Sum5' incorporates:
	   *  Inport: '<Root>/alpha'
	   *  Inport: '<Root>/beta'
	   *  Product: '<S1>/Product'
	   *  Product: '<S1>/Product1'
	   *  Trigonometry: '<S1>/Cos'
	   *  Trigonometry: '<S1>/Sin'
	   *  UnitDelay: '<S3>/Unit Delay'
	   */
	  rtb_Integrator = cos(rtDW.UnitDelay_DSTATE) * rtU.MulHighCurBeta -
	    rtU.MulHighCurAlpha * sin(rtDW.UnitDelay_DSTATE);

	  /* Sum: '<S3>/Sum1' incorporates:
	   *  DiscreteIntegrator: '<S35>/Integrator'
	   *  Gain: '<S3>/Ts'
	   *  Gain: '<S40>/Proportional Gain'
	   *  Sum: '<S44>/Sum'
	   *  UnitDelay: '<S3>/Unit Delay'
	   */
	  rtb_Sum1 = (255 * rtb_Integrator + rtDW.Integrator_DSTATE) * 0.0001 +
	    rtDW.UnitDelay_DSTATE;

	  /* If: '<S52>/If' incorporates:
	   *  Constant: '<S52>/Constant'
	   *  Constant: '<S52>/Constant1'
	   *  RelationalOperator: '<S52>/Relational Operator'
	   *  RelationalOperator: '<S52>/Relational Operator1'
	   */
	  if (rtb_Sum1 > 6.2831853071795862) {
	    /* Outputs for IfAction SubSystem: '<S52>/If Action Subsystem1' incorporates:
	     *  ActionPort: '<S54>/Action Port'
	     */
	    /* Update for UnitDelay: '<S3>/Unit Delay' incorporates:
	     *  Constant: '<S54>/Constant'
	     *  Sum: '<S54>/Sum'
	     */
	    rtDW.UnitDelay_DSTATE = rtb_Sum1 - 6.2831853071795862;

	    /* End of Outputs for SubSystem: '<S52>/If Action Subsystem1' */
	  } else if (rtb_Sum1 < 0.0) {
	    /* Outputs for IfAction SubSystem: '<S52>/If Action Subsystem' incorporates:
	     *  ActionPort: '<S53>/Action Port'
	     */
	    /* Update for UnitDelay: '<S3>/Unit Delay' incorporates:
	     *  Constant: '<S53>/Constant'
	     *  Sum: '<S53>/Sum'
	     */
	    rtDW.UnitDelay_DSTATE = rtb_Sum1 + 6.2831853071795862;

	    /* End of Outputs for SubSystem: '<S52>/If Action Subsystem' */
	  } else {
	    /* Outputs for IfAction SubSystem: '<S52>/If Action Subsystem2' incorporates:
	     *  ActionPort: '<S55>/Action Port'
	     */
	    /* Update for UnitDelay: '<S3>/Unit Delay' incorporates:
	     *  SignalConversion generated from: '<S55>/In1'
	     */
	    rtDW.UnitDelay_DSTATE = rtb_Sum1;

	    /* End of Outputs for SubSystem: '<S52>/If Action Subsystem2' */
	  }

	  /* End of If: '<S52>/If' */

	  /* Update for DiscreteIntegrator: '<S35>/Integrator' incorporates:
	   *  Gain: '<S32>/Integral Gain'
	   */
	  rtDW.Integrator_DSTATE += 15000 * rtb_Integrator * 0.0001;
}

