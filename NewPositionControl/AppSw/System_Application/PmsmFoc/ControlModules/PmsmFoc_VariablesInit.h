/*
 * PmsmFoc_VariablesInit.h
 *
 *  Created on: 2023Äê11ÔÂ23ÈÕ
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_VARIABLESINIT_H_
#define PMSMFOC_VARIABLESINIT_H_

#include "Ifx_Types.h"

IFX_EXTERN void CurrentPi_D_init(MotorControl* const motorCtrl);
IFX_EXTERN void CurrentPi_Q_init(MotorControl* const motorCtrl);
IFX_EXTERN void SpeedPi_init(PmsmFoc* pmsmFoc);
IFX_EXTERN void PositionPi_init(PmsmFoc* pmsmFoc);
IFX_EXTERN void PressurePi_init(PmsmFoc* pmsmFoc);
IFX_INLINE void tas2143Variable_init(TAS2143* tas2143);
IFX_INLINE void PressureVariable_init(Fpt183* fpt183);
IFX_INLINE void motorParameter_init(MotorParameters* motor);
IFX_INLINE void TLE5012RunVariable_init(MotorControl* motorCtrl);
IFX_INLINE void PmsmFocVariable_init(MotorControl* motorCtrl);
IFX_INLINE void PmsmFocControlParameter_init(MotorControl* motorCtrl);
IFX_INLINE void PmsmFocMonitoring_init(PmsmFoc* pmsmFoc);

IFX_EXTERN void PmsmFoc_initControlVariables(MotorControl* const motorCtrl);


#endif /* PMSMFOC_VARIABLESINIT_H_ */
