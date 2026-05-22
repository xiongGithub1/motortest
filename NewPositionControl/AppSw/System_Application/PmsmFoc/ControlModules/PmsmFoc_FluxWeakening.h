/*
 * PmsmFoc_FluxWeakening.h
 *
 *  Created on: 2026?4?2?
 *      Author: Qxiong
 *  Description: Flux Weakening Control for PMSM with MTPA and MTPV
 *              
 *  System Specifications:
 *  - DC Bus Voltage: 13.8V
 *  - Base Speed: 2200 r/min
 *  - Motor: IPMSM with Ld=42.35uH, Lq=46.27uH, psiM=0.018Wb
 *  - Control Strategy: MTPA -> FW -> MTPV automatic switching
 */

#ifndef PMSMFOC_FLUXWEAKENING_H_
#define PMSMFOC_FLUXWEAKENING_H_

/* Include the main header to get FluxWeakeningControl type */
#include "PmsmFoc_Functions.h"

/******************************************************************************/
/*-----------------------------Definitions------------------------------------*/
/******************************************************************************/

/* Flux Weakening Control Enable */
#define FLUX_WEAKENING_ENABLE           (1)

/* Voltage Utilization Factor (0.85 ~ 0.98) 
 * Lower value = more margin for transients, higher value = more voltage utilization
 * For 13.8V system with 2200r/min base speed, use 0.92 for good balance */
#define FW_VOLTAGE_UTILIZATION          (0.92f)

/* Target voltage as percentage of Vmax during operation */
#define FW_VOLTAGE_TARGET               (0.98f)

/* Mode transition thresholds */
#define FW_ACTIVATE_THRESHOLD           (0.90f)  /* Enter FW when Vs > 90% Vmax */
#define FW_MTPA_EXIT_FACTOR             (0.85f)  /* Return to MTPA when Vs < 85% Vmax */

/* PI Controller gains for flux weakening
 * Tuned for 10kHz current loop with 13.8V system */
#define FW_PI_KP                        (0.8f)   /* Proportional gain */
#define FW_PI_KI                        (0.05f)  /* Integral gain */

/******************************************************************************/
/*------------------------Function Prototypes---------------------------------*/
/******************************************************************************/

/* Calculate voltage magnitude from Vd and Vq */
extern float32 PmsmFoc_CalcVoltageMagnitude(PmsmFoc* const foc);

/* Calculate MTPA (Maximum Torque Per Ampere) Id reference */
extern float32 PmsmFoc_CalcMTPA_Id(float32 Iq_ref, float32 Ld, float32 Lq, float32 psiM);

/* Calculate MTPA current vector angle */
extern float32 PmsmFoc_CalcMTPAAngle(float32 Iq_ref, float32 Ld, float32 Lq, float32 psiM);

/* Calculate MTPV (Maximum Torque Per Volt) trajectory */
extern void PmsmFoc_CalcMTPV(FluxWeakeningControl* const fwCtrl, 
                              float32 Vmax, 
                              float32 we, 
                              float32 Ld, 
                              float32 Lq, 
                              float32 psiM);

/* Calculate MTPV current references for given torque and speed */
extern void PmsmFoc_CalcMTPVCurrentRef(FluxWeakeningControl* const fwCtrl,
                                        float32 Te_ref,
                                        float32 we,
                                        float32 Ld, 
                                        float32 Lq, 
                                        float32 psiM,
                                        float32 polePairs);

/* Calculate base speed (where MTPA hits voltage limit) */
extern float32 PmsmFoc_CalcBaseSpeed(float32 Vmax, float32 Ld, float32 Lq, float32 psiM, float32 polePairs);

/* Calculate corner speed (where MTPV intersects current limit) */
extern float32 PmsmFoc_CalcCornerSpeed(float32 Vmax, float32 Is_max, float32 Ld, float32 Lq, float32 psiM);

/* Determine operating mode based on speed and voltage conditions */
extern FwControlMode PmsmFoc_DetermineControlMode(FluxWeakeningControl* const fwCtrl,
                                                   float32 speedRPM,
                                                   float32 Vdc,
                                                   float32 Ld, 
                                                   float32 Lq, 
                                                   float32 psiM,
                                                   float32 polePairs);

/* Initialize flux weakening controller */
extern void PmsmFoc_FluxWeakeningInit(FluxWeakeningControl* const fwCtrl, 
                                       float32 Vdc, 
                                       float32 Is_max, 
                                       float32 Id_min);

/* Main flux weakening control function - call at current loop frequency */
extern void PmsmFoc_FluxWeakeningControl(FluxWeakeningControl* const fwCtrl,
                                          MotorControl* const motorCtrl);

/* Update flux weakening controller with new DC bus voltage */
extern void PmsmFoc_FluxWeakeningUpdateVdc(FluxWeakeningControl* const fwCtrl, float32 Vdc);

/* Get flux weakening status */
#define PmsmFoc_IsFluxWeakeningActive(fwCtrl) ((fwCtrl)->fwActive)

/* Get flux weakening depth (0.0 ~ 1.0) */
#define PmsmFoc_GetFluxWeakeningDepth(fwCtrl) ((fwCtrl)->fwDepth)

/* Get control mode string for debugging */
extern const char* PmsmFoc_GetControlModeString(FwControlMode mode);

/******************************************************************************/
/*--------------------Motor Parameters for 13.8V System-----------------------*/
/******************************************************************************/

/* Default motor parameters - can be overridden by motor->xxx */
#define FW_DEFAULT_VDC              (13.8f)         /* DC bus voltage [V] */
#define FW_DEFAULT_BASE_SPEED_RPM   (2200.0f)       /* Base speed [r/min] */
#define FW_DEFAULT_IS_MAX           (30.0f)         /* Max stator current [A] */
#define FW_DEFAULT_ID_MIN           (-20.0f)        /* Min d-axis current [A] */

/* Motor electrical parameters from PmsmFoc_VariablesInit.c */
/* Ld = 42.35 uH, Lq = 46.27 uH, psiM = 0.018 Wb, polePairs = 4 */

/******************************************************************************/
/*-------------------------Operating Regions----------------------------------*/
/******************************************************************************/

/* 
 * Control Mode Regions for 13.8V System:
 * 
 * Speed [RPM]    Mode        Description
 * 0 ~ 2000       MTPA        Max torque per ampere, constant torque region
 * 2000 ~ 2200    Transition  Voltage limited MTPA, begin flux weakening
 * 2200 ~ 4000    FW          Flux weakening region, constant power
 * 4000+          MTPV        Max torque per volt, deep flux weakening
 * 
 * These thresholds are calculated based on:
 * - Vdc = 13.8V
 * - Vmax = 13.8V / sqrt(3) * 0.92 ? 7.32V
 * - Base speed ?b = Vmax / sqrt(?M� + (Lq稩s)�) ? 2200 r/min
 * - Corner speed depends on current limit and MTPV trajectory
 */

#endif /* PMSMFOC_FLUXWEAKENING_H_ */
