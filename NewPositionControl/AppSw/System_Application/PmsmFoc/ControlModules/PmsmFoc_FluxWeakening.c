/*
 * PmsmFoc_FluxWeakening.c
 *
 *  Created on: 2026?4?2?
 *      Author: Qxiong
 *  Description: Flux Weakening Control Implementation with MTPA and MTPV
 *              Supports formula-based control strategy
 *              
 *  System Specs:
 *  - DC Bus Voltage: 13.8V
 *  - Base Speed: 2200 r/min
 *  - Motor: PMSM with saliency (Ld=42.35uH, Lq=46.27uH, psiM=0.018Wb, 4 pole pairs)
 */

#include "PmsmFoc_FluxWeakening.h"
#include "math.h"
#include "PID.h"

/******************************************************************************/
/*-------------------------Local Definitions----------------------------------*/
/******************************************************************************/

/* Square root of 3 divided by 3 (1/sqrt(3)) for voltage calculation */
#define ONE_OVER_SQRT3      (0.5773502691896257645f)
/* Square root of 3 */
#define SQRT3               (1.7320508075688772935f)
/* Speed conversion: RPM to rad/s (2*pi/60) */
#define RPM_TO_RAD_S        (0.10471975511965977f)

/******************************************************************************/
/*-------------------------Function Implementations---------------------------*/
/******************************************************************************/

/*
 * Calculate voltage magnitude from Vd and Vq
 */
float32 PmsmFoc_CalcVoltageMagnitude(PmsmFoc* const foc)
{
    return sqrtf(foc->vdqRef.real * foc->vdqRef.real + 
                 foc->vdqRef.imag * foc->vdqRef.imag);
}

/*
 * Calculate MTPA (Maximum Torque Per Ampere) Id reference
 * For IPMSM: Id_MTPA = (psiM / (2*(Lq - Ld))) - sqrt((psiM/(2*(Lq-Ld)))^2 + Iq^2)
 */
float32 PmsmFoc_CalcMTPA_Id(float32 Iq_ref, float32 Ld, float32 Lq, float32 psiM)
{
    float32 Id_mtpa = 0.0f;
    float32 Ldiff = Lq - Ld;
    
    /* If saliency is significant (Lq > Ld) */
    if (Ldiff > 1e-6f)
    {
        float32 temp = psiM / (2.0f * Ldiff);
        Id_mtpa = temp - sqrtf(temp * temp + Iq_ref * Iq_ref);
        
        /* Limit Id to negative values only */
        if (Id_mtpa > 0.0f)
        {
            Id_mtpa = 0.0f;
        }
    }
    else
    {
        /* For surface-mount PMSM (Ld ? Lq), MTPA is at Id = 0 */
        Id_mtpa = 0.0f;
    }
    
    return Id_mtpa;
}

/*
 * Calculate current vector angle for MTPA trajectory
 * Angle = atan(-Iq / Id_mtpa) from the d-axis
 */
float32 PmsmFoc_CalcMTPAAngle(float32 Iq_ref, float32 Ld, float32 Lq, float32 psiM)
{
    float32 Id_mtpa = PmsmFoc_CalcMTPA_Id(Iq_ref, Ld, Lq, psiM);
    
    if (fabsf(Id_mtpa) < 1e-6f)
    {
        return M_PI_2; /* 90 degrees, along q-axis */
    }
    
    /* Angle from d-axis toward q-axis */
    return atan2f(Iq_ref, Id_mtpa);
}

/*
 * Calculate MTPV (Maximum Torque Per Volt) trajectory
 * At high speeds when voltage limit dominates, find optimal current angle
 * that maximizes torque for given speed and voltage limit
 * 
 * For IPMSM, MTPV angle is given by:
 * tan(?) = (-psiM � sqrt(psiM^2 + 8*(Lq-Ld)^2*Iq^2)) / (4*(Lq-Ld)*Iq)
 * 
 * Or equivalently, solve for optimal Id:
 * Id_MTPV = -psiM/(2*Ld) - sqrt((psiM/(2*Ld))^2 + (Lq/Ld)^2 * Iq^2)
 */
void PmsmFoc_CalcMTPV(FluxWeakeningControl* const fwCtrl, 
                       float32 Vmax, 
                       float32 we, 
                       float32 Ld, 
                       float32 Lq, 
                       float32 psiM)
{
    float32 Vmax_sq = Vmax * Vmax;
    float32 we_sq = we * we;
    float32 Ld_sq = Ld * Ld;
    float32 Lq_sq = Lq * Lq;
    float32 psiM_sq = psiM * psiM;
    
    /* Calculate maximum Iq at voltage limit when Id = Id_min */
    float32 Vq_at_Idmin = we * Ld * fwCtrl->Id_min + we * psiM;
    float32 Vq_sq_available = Vmax_sq - Vq_at_Idmin * Vq_at_Idmin;
    
    if (Vq_sq_available > 0.0f)
    {
        fwCtrl->Iq_max_fw = sqrtf(Vq_sq_available) / (we * Lq);
        
        /* Limit by current circle */
        float32 Iq_max_current = sqrtf(fwCtrl->Is_max * fwCtrl->Is_max - 
                                        fwCtrl->Id_min * fwCtrl->Id_min);
        if (fwCtrl->Iq_max_fw > Iq_max_current)
        {
            fwCtrl->Iq_max_fw = Iq_max_current;
        }
    }
    else
    {
        /* No voltage margin for Iq, pure flux weakening */
        fwCtrl->Iq_max_fw = 0.0f;
    }
    
    /* Calculate MTPV current angle for maximum torque at voltage limit */
    /* When on voltage limit ellipse, MTPV angle gives maximum torque */
    if (we > 1e-3f)
    {
        float32 Ldiff = Lq - Ld;
        
        /* Calculate characteristic current Ic = psiM / Ld */
        float32 Ic = psiM / Ld;
        
        /* For high speeds, optimal current angle approaches:
         * sin(?) = -psiM / (Ld * Is) for Ld < Lq
         * This pushes current toward the -d axis direction
         */
        
        /* Calculate MTPV angle based on voltage limit ellipse characteristics */
        /* The MTPV point is where the torque contour is tangent to voltage ellipse */
        
        /* Simplified calculation: current angle that maximizes Te/Vs ratio */
        /* tan(?) = (Ld * Ic + sqrt((Ld*Ic)^2 + 4*Lq_sq*Is^2)) / (2*Lq*Is) */
        
        float32 Is = sqrtf(fwCtrl->Id_ref * fwCtrl->Id_ref + fwCtrl->Iq_ref * fwCtrl->Iq_ref);
        if (Is > 1e-3f)
        {
            float32 tan_beta_num = Ld * Ic + sqrtf((Ld * Ic) * (Ld * Ic) + 4.0f * Lq_sq * Is * Is);
            float32 tan_beta_den = 2.0f * Lq * Is;
            
            if (tan_beta_den > 1e-6f)
            {
                float32 tan_beta = tan_beta_num / tan_beta_den;
                fwCtrl->angleMTPV = atanf(tan_beta);
            }
            else
            {
                fwCtrl->angleMTPV = M_PI_2;
            }
        }
        else
        {
            /* At very low current, MTPV is along d-axis (pure flux weakening) */
            fwCtrl->angleMTPV = 0.0f;
        }
    }
}

/*
 * Calculate MTPV current references
 * Given desired torque and speed, calculate optimal Id, Iq on MTPV trajectory
 */
void PmsmFoc_CalcMTPVCurrentRef(FluxWeakeningControl* const fwCtrl,
                                 float32 Te_ref,
                                 float32 we,
                                 float32 Ld, 
                                 float32 Lq, 
                                 float32 psiM,
                                 float32 polePairs)
{
    float32 Ldiff = Lq - Ld;
    float32 three_pole = 3.0f * polePairs;
    
    /* For MTPV trajectory, the relationship between Id and Iq is:
     * Id = (-psiM � sqrt(psiM^2 + 4*Ldiff^2*Iq^2)) / (2*Ldiff)
     * Take the negative sign for proper MTPV trajectory
     * 
     * Alternatively, solve using torque equation:
     * Te = (3/2)*polePairs*(psiM*Iq + (Ld-Lq)*Id*Iq)
     */
    
    /* Iterative approach to find MTPV point */
    float32 Iq_candidate = fwCtrl->Iq_max_fw;
    float32 best_error = 1e10f;
    float32 best_Id = 0.0f;
    float32 best_Iq = 0.0f;
    
    /* Search for optimal current on voltage limit */
    for (int i = 0; i < 20; i++)
    {
        float32 Iq = (float32)i / 20.0f * fwCtrl->Iq_max_fw;
        
        /* Calculate corresponding Id on voltage limit ellipse */
        float32 Vmax_sq = fwCtrl->Vmax * fwCtrl->Vmax;
        float32 Vq = we * Lq * Iq;
        float32 Vd_term_sq = Vmax_sq - Vq * Vq;
        
        if (Vd_term_sq > 0.0f)
        {
            float32 Vd = sqrtf(Vd_term_sq);
            /* Vd = we * (Ld * Id + psiM) */
            float32 Id = (Vd / we - psiM) / Ld;
            
            /* Ensure Id is negative (flux weakening) */
            if (Id > 0.0f) Id = 0.0f;
            
            /* Check current limit */
            if (Id < fwCtrl->Id_min) Id = fwCtrl->Id_min;
            float32 Is_sq = Id * Id + Iq * Iq;
            if (Is_sq > fwCtrl->Is_max * fwCtrl->Is_max)
            {
                float32 Is_limit = sqrtf(Is_sq);
                Id = Id * fwCtrl->Is_max / Is_limit;
                Iq = Iq * fwCtrl->Is_max / Is_limit;
            }
            
            /* Calculate torque at this point */
            float32 Te_calc = 0.5f * three_pole * (psiM * Iq + Ldiff * Id * Iq);
            
            /* Find point closest to desired torque */
            float32 error = fabsf(Te_calc - Te_ref);
            if (error < best_error && Te_calc > 0.0f)
            {
                best_error = error;
                best_Id = Id;
                best_Iq = Iq;
            }
        }
    }
    
    fwCtrl->Id_ref_fw = best_Id;
    fwCtrl->Iq_ref = best_Iq;
}

/*
 * Calculate base speed (where MTPA hits voltage limit)
 * omega_base = Vmax / sqrt(psiM^2 + (Ld-Lq)^2*Iq^2)
 */
float32 PmsmFoc_CalcBaseSpeed(float32 Vmax, float32 Ld, float32 Lq, float32 psiM, float32 polePairs)
{
    /* At base speed, voltage equation at MTPA point:
     * Vmax^2 = (we*Lq*Iq)^2 + (we*Ld*Id + we*psiM)^2
     * For MTPA: Id = -psiM/(2*(Lq-Ld)) - sqrt(...)
     * 
     * Simplified: base speed occurs when voltage limit is hit at MTPA point
     */
    
    /* Approximate calculation: assume Id ? 0 at base speed for conservative estimate */
    float32 we_base = Vmax / (sqrtf(psiM * psiM + (Lq * Lq)));
    
    /* Convert to mechanical speed (RPM) */
    return we_base / polePairs * 60.0f / (2.0f * M_PI);
}

/*
 * Calculate corner speed (where MTPV intersects current limit circle)
 * This is typically higher than base speed
 */
float32 PmsmFoc_CalcCornerSpeed(float32 Vmax, float32 Is_max, float32 Ld, float32 Lq, float32 psiM)
{
    /* Corner speed calculation when voltage ellipse is tangent to current circle at MTPV point */
    float32 Ldiff = Lq - Ld;
    float32 psiM_sq = psiM * psiM;
    float32 Is_sq = Is_max * Is_max;
    
    /* At corner speed:
     * Vmax^2 = (we*Lq*Is)^2 + (we*(Ld*Id + psiM))^2
     * where Id is on MTPV trajectory
     */
    
    /* Approximate using characteristic current */
    float32 Ic = psiM / Ld;
    float32 Id_corner = -Is_max * Is_max / (2.0f * Ic);
    
    if (Id_corner < -Is_max) Id_corner = -Is_max;
    if (Id_corner > 0.0f) Id_corner = 0.0f;
    
    float32 Iq_corner = sqrtf(Is_sq - Id_corner * Id_corner);
    
    float32 Vq_corner_sq = Vmax * Vmax - 
                           (Ld * Id_corner + psiM) * (Ld * Id_corner + psiM);
    
    if (Vq_corner_sq > 0.0f)
    {
        float32 we_corner = sqrtf(Vq_corner_sq) / (Lq * Iq_corner);
        return we_corner;
    }
    
    return 0.0f;
}

/*
 * Determine operating mode based on speed and voltage conditions
 */
FwControlMode PmsmFoc_DetermineControlMode(FluxWeakeningControl* const fwCtrl,
                                            float32 speedRPM,
                                            float32 Vdc,
                                            float32 Ld, 
                                            float32 Lq, 
                                            float32 psiM,
                                            float32 polePairs)
{
    /* Calculate electrical angular velocity */
    float32 we = speedRPM * RPM_TO_RAD_S * polePairs;
    
    /* Calculate base speed for reference */
    float32 baseSpeedRPM = PmsmFoc_CalcBaseSpeed(fwCtrl->Vmax, Ld, Lq, psiM, polePairs);
    
    /* Calculate corner speed */
    float32 cornerSpeedRPM = PmsmFoc_CalcCornerSpeed(fwCtrl->Vmax, fwCtrl->Is_max, Ld, Lq, psiM);
    cornerSpeedRPM = cornerSpeedRPM / polePairs * 60.0f / (2.0f * M_PI);
    
    /* Mode selection based on speed regions */
    if (speedRPM < baseSpeedRPM * FW_MTPA_EXIT_FACTOR)
    {
        /* Well below base speed - use MTPA */
        return FwMode_MTPA;
    }
    else if (speedRPM < baseSpeedRPM * 1.05f)
    {
        /* Near base speed - transition zone, use voltage feedback */
        if (fwCtrl->Vs_fbk > fwCtrl->Vmax * FW_ACTIVATE_THRESHOLD)
        {
            return FwMode_Enable;
        }
        else
        {
            return FwMode_MTPA;
        }
    }
    else if (speedRPM < cornerSpeedRPM)
    {
        /* Between base speed and corner speed - use Flux Weakening */
        return FwMode_Enable;
    }
    else
    {
        /* Above corner speed - use MTPV */
        return FwMode_MTPV;
    }
}

/*
 * Initialize flux weakening controller with formula-based parameters
 */
void PmsmFoc_FluxWeakeningInit(FluxWeakeningControl* const fwCtrl, 
                                float32 Vdc, 
                                float32 Is_max, 
                                float32 Id_min)
{
    /* Initialize control parameters - optimized for 13.8V system */
    fwCtrl->Kp = FW_PI_KP;          /* Proportional gain */
    fwCtrl->Ki = FW_PI_KI;          /* Integral gain */
    fwCtrl->Ki_Integral = 0.0f;     /* Reset integral term */
    
    /* Set voltage limits */
    fwCtrl->Vdc = Vdc;
    fwCtrl->Vmax = Vdc * ONE_OVER_SQRT3 * FW_VOLTAGE_UTILIZATION;
    
    /* Initialize voltage feedback variables */
    fwCtrl->Vs_ref = 0.0f;
    fwCtrl->Vs_fbk = 0.0f;
    fwCtrl->Vs_err = 0.0f;
    
    /* Initialize current references */
    fwCtrl->Id_ref = 0.0f;
    fwCtrl->Iq_ref = 0.0f;
    fwCtrl->Id_ref_fw = 0.0f;
    
    /* Set current limits */
    fwCtrl->Is_max = Is_max;
    fwCtrl->Id_max = 0.0f;          /* Typically 0 for non-salient machines */
    fwCtrl->Id_min = Id_min;        /* Negative limit for flux weakening */
    
    /* Initialize operating point */
    fwCtrl->Iq_max_fw = Is_max;
    fwCtrl->angleMTPA = M_PI_2;     /* Start at 90 degrees (q-axis) */
    fwCtrl->angleMTPV = M_PI_2;
    
    /* Initialize status */
    fwCtrl->mode = FwMode_MTPA;
    fwCtrl->fwActive = FALSE;
    fwCtrl->fwDepth = 0.0f;
    fwCtrl->speedRPM = 0.0f;
    
    /* Initialize calculated parameters */
    fwCtrl->baseSpeedRPM = 0.0f;
    fwCtrl->cornerSpeedRPM = 0.0f;
}

/*
 * Main flux weakening control function with MTPA/FW/MTPV automatic switching
 * Call this at current loop frequency (e.g., 10kHz)
 */
void PmsmFoc_FluxWeakeningControl(FluxWeakeningControl* const fwCtrl,
                                   MotorControl* const motorCtrl)
{
    PmsmFoc* foc = &motorCtrl->pmsmFoc;
    MotorParameters* motor = &motorCtrl->motor;
    
    /* Get current operating conditions */
    float32 we = foc->angle.electricalAngleSpeed;  /* Electrical speed in rad/s */
    float32 speedRPM = motorCtrl->tle5012.RPM; /* Mechanical speed */
    fwCtrl->speedRPM = speedRPM;
    
    /* Calculate actual voltage magnitude */
    fwCtrl->Vs_fbk = PmsmFoc_CalcVoltageMagnitude(foc);
    
    /* Calculate voltage magnitude reference */
    fwCtrl->Vs_ref = fwCtrl->Vmax * FW_VOLTAGE_TARGET;
    
    /* Calculate voltage error */
    fwCtrl->Vs_err = fwCtrl->Vs_ref - fwCtrl->Vs_fbk;
    
    /* Get the original Iq reference from speed/position controller */
    float32 Iq_ref_original = foc->idqRef.imag;
    
    /* Calculate base speed and corner speed for mode selection */
    fwCtrl->baseSpeedRPM = PmsmFoc_CalcBaseSpeed(fwCtrl->Vmax, motor->Ld, motor->Lq, motor->psiM, motor->polePairs);
    fwCtrl->cornerSpeedRPM = PmsmFoc_CalcCornerSpeed(fwCtrl->Vmax, fwCtrl->Is_max, motor->Ld, motor->Lq, motor->psiM);
    fwCtrl->cornerSpeedRPM = fwCtrl->cornerSpeedRPM / motor->polePairs * 60.0f / (2.0f * M_PI);
    
    /* Determine operating mode */
    FwControlMode newMode = PmsmFoc_DetermineControlMode(fwCtrl, speedRPM, fwCtrl->Vdc,
                                                          motor->Ld, motor->Lq, motor->psiM, motor->polePairs);
    
    /* Mode transition with hysteresis to avoid oscillation */
    if (fwCtrl->mode == FwMode_MTPA && newMode == FwMode_Enable)
    {
        /* Transition from MTPA to FW when voltage is high enough */
        if (fwCtrl->Vs_fbk > fwCtrl->Vmax * FW_ACTIVATE_THRESHOLD)
        {
            fwCtrl->mode = FwMode_Enable;
        }
    }
    else if (fwCtrl->mode == FwMode_Enable && newMode == FwMode_MTPA)
    {
        /* Transition from FW to MTPA when voltage has margin */
        if (fwCtrl->Vs_fbk < fwCtrl->Vmax * FW_MTPA_EXIT_FACTOR)
        {
            fwCtrl->mode = FwMode_MTPA;
            fwCtrl->Ki_Integral = 0.0f;
        }
    }
    else if (fwCtrl->mode == FwMode_Enable && newMode == FwMode_MTPV)
    {
        /* Transition from FW to MTPV at high speed */
        if (speedRPM > fwCtrl->cornerSpeedRPM * 0.95f)
        {
            fwCtrl->mode = FwMode_MTPV;
        }
    }
    else if (fwCtrl->mode == FwMode_MTPV && newMode == FwMode_Enable)
    {
        /* Transition from MTPV back to FW when speed drops */
        if (speedRPM < fwCtrl->cornerSpeedRPM * 0.85f)
        {
            fwCtrl->mode = FwMode_Enable;
        }
    }
    else
    {
        /* Direct mode switch for other cases */
        fwCtrl->mode = newMode;
    }
    
    /* Calculate MTPA Id reference */
    float32 Id_mtpa = PmsmFoc_CalcMTPA_Id(Iq_ref_original, motor->Ld, motor->Lq, motor->psiM);
    
    /* Execute control based on mode */
    switch (fwCtrl->mode)
    {
        case FwMode_MTPA:
        {
            /* MTPA Mode - Maximum Torque Per Ampere */
            fwCtrl->Id_ref_fw = Id_mtpa;
            fwCtrl->Iq_ref = Iq_ref_original;
            fwCtrl->fwActive = FALSE;
            fwCtrl->fwDepth = 0.0f;
            fwCtrl->Ki_Integral = 0.0f;
            break;
        }
        
        case FwMode_Enable:
        {
            /* Flux Weakening Mode - PI control based on voltage feedback */
            fwCtrl->fwActive = TRUE;
            
            /* PI controller for flux weakening */
            float32 P_term = fwCtrl->Kp * fwCtrl->Vs_err;
            fwCtrl->Ki_Integral += fwCtrl->Ki * fwCtrl->Vs_err;
            
            /* Anti-windup for integral term */
            if (fwCtrl->Ki_Integral > 0.0f)
            {
                fwCtrl->Ki_Integral = 0.0f;
            }
            else if (fwCtrl->Ki_Integral < fwCtrl->Id_min)
            {
                fwCtrl->Ki_Integral = fwCtrl->Id_min;
            }
            
            /* Calculate flux weakening Id reference */
            fwCtrl->Id_ref_fw = P_term + fwCtrl->Ki_Integral;
            
            /* Limit Id between MTPA and minimum */
            if (fwCtrl->Id_ref_fw > Id_mtpa)
            {
                fwCtrl->Id_ref_fw = Id_mtpa;
            }
            else if (fwCtrl->Id_ref_fw < fwCtrl->Id_min)
            {
                fwCtrl->Id_ref_fw = fwCtrl->Id_min;
            }
            
            /* Calculate maximum allowed Iq */
            /* Current limit: Is_max^2 = Id^2 + Iq^2 */
            float32 Iq_max_curr_sq = fwCtrl->Is_max * fwCtrl->Is_max - 
                                     fwCtrl->Id_ref_fw * fwCtrl->Id_ref_fw;
            float32 Iq_max_curr = (Iq_max_curr_sq > 0.0f) ? sqrtf(Iq_max_curr_sq) : 0.0f;
            
            /* Voltage limit: Vmax^2 = (we*Lq*Iq)^2 + (we*Ld*Id + we*psiM)^2 */
            float32 Vd_term = we * motor->Ld * fwCtrl->Id_ref_fw + we * motor->psiM;
            float32 Vq_sq_available = fwCtrl->Vmax * fwCtrl->Vmax - Vd_term * Vd_term;
            float32 Iq_max_volt = (Vq_sq_available > 0.0f) ? 
                                   sqrtf(Vq_sq_available) / (we * motor->Lq) : 0.0f;
            
            /* Use the smaller limit */
            fwCtrl->Iq_max_fw = (Iq_max_curr < Iq_max_volt) ? Iq_max_curr : Iq_max_volt;
            
            /* Limit Iq reference */
            if (Iq_ref_original > fwCtrl->Iq_max_fw)
            {
                fwCtrl->Iq_ref = fwCtrl->Iq_max_fw;
            }
            else if (Iq_ref_original < -fwCtrl->Iq_max_fw)
            {
                fwCtrl->Iq_ref = -fwCtrl->Iq_max_fw;
            }
            else
            {
                fwCtrl->Iq_ref = Iq_ref_original;
            }
            
            /* Calculate flux weakening depth */
            if (Id_mtpa < 0.0f)
            {
                fwCtrl->fwDepth = (Id_mtpa - fwCtrl->Id_ref_fw) / (Id_mtpa - fwCtrl->Id_min);
            }
            else
            {
                fwCtrl->fwDepth = (-fwCtrl->Id_ref_fw) / (-fwCtrl->Id_min);
            }
            
            if (fwCtrl->fwDepth > 1.0f) fwCtrl->fwDepth = 1.0f;
            if (fwCtrl->fwDepth < 0.0f) fwCtrl->fwDepth = 0.0f;
            
            break;
        }
        
        case FwMode_MTPV:
        {
            /* MTPV Mode - Maximum Torque Per Volt at high speeds */
            fwCtrl->fwActive = TRUE;
            
            /* Calculate MTPV trajectory */
            PmsmFoc_CalcMTPV(fwCtrl, fwCtrl->Vmax, we, motor->Ld, motor->Lq, motor->psiM);
            
            /* Calculate desired torque from Iq reference */
            float32 Ldiff = motor->Lq - motor->Ld;
            float32 Te_ref = 1.5f * motor->polePairs * (motor->psiM * Iq_ref_original + 
                                                         Ldiff * fwCtrl->Id_ref_fw * Iq_ref_original);
            
            /* Calculate MTPV current references */
            PmsmFoc_CalcMTPVCurrentRef(fwCtrl, Te_ref, we, motor->Ld, motor->Lq, motor->psiM, motor->polePairs);
            
            /* Ensure current limits are respected */
            if (fwCtrl->Id_ref_fw < fwCtrl->Id_min)
            {
                fwCtrl->Id_ref_fw = fwCtrl->Id_min;
            }
            else if (fwCtrl->Id_ref_fw > 0.0f)
            {
                fwCtrl->Id_ref_fw = 0.0f;
            }
            
            /* Check current limit circle */
            float32 Is_sq = fwCtrl->Id_ref_fw * fwCtrl->Id_ref_fw + fwCtrl->Iq_ref * fwCtrl->Iq_ref;
            if (Is_sq > fwCtrl->Is_max * fwCtrl->Is_max)
            {
                float32 scale = fwCtrl->Is_max / sqrtf(Is_sq);
                fwCtrl->Id_ref_fw *= scale;
                fwCtrl->Iq_ref *= scale;
            }
            
            /* Set flux weakening depth to maximum in MTPV mode */
            fwCtrl->fwDepth = 1.0f;
            
            break;
        }
        
        case FwMode_MaxCurrent:
        {
            /* Max Current Limit Mode - for overload protection */
            fwCtrl->fwActive = TRUE;
            
            /* Limit to current circle boundary */
            float32 scale = fwCtrl->Is_max / sqrtf(Id_mtpa * Id_mtpa + Iq_ref_original * Iq_ref_original);
            fwCtrl->Id_ref_fw = Id_mtpa * scale;
            fwCtrl->Iq_ref = Iq_ref_original * scale;
            fwCtrl->fwDepth = 0.5f;
            
            break;
        }
        
        default:
        {
            /* Default to MTPA */
            fwCtrl->Id_ref_fw = Id_mtpa;
            fwCtrl->Iq_ref = Iq_ref_original;
            fwCtrl->fwActive = FALSE;
            fwCtrl->fwDepth = 0.0f;
            break;
        }
    }
    
    /* Update motor control current references */
    foc->idqRef.real = fwCtrl->Id_ref_fw;
    foc->idqRef.imag = fwCtrl->Iq_ref;
}

/*
 * Update DC bus voltage in flux weakening controller
 */
void PmsmFoc_FluxWeakeningUpdateVdc(FluxWeakeningControl* const fwCtrl, float32 Vdc)
{
    fwCtrl->Vdc = Vdc;
    fwCtrl->Vmax = Vdc * ONE_OVER_SQRT3 * FW_VOLTAGE_UTILIZATION;
    
    /* Recalculate speed thresholds */
    /* Note: motor parameters are needed for exact calculation,
       this will be done in the next control cycle */
}

/*
 * Get current operating mode as string (for debugging)
 */
const char* PmsmFoc_GetControlModeString(FwControlMode mode)
{
    switch (mode)
    {
        case FwMode_MTPA:       return "MTPA";
        case FwMode_Enable:     return "FW";
        case FwMode_MTPV:       return "MTPV";
        case FwMode_MaxCurrent: return "MaxCurrent";
        default:                return "Unknown";
    }
}
