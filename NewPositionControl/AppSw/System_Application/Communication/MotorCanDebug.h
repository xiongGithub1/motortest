/*
 * MotorCanDebug.h
 *
 *  Created on: 2026年4月7日
 *      Author: Kimi
 *  Description: CAN debug interface for FOC motor control variables
 */

#ifndef MOTORCANDEBUG_H_
#define MOTORCANDEBUG_H_

#include "Ifx_Types.h"
#include "PmsmFoc_Functions.h"

/*******************************************************************************-
 *                              Macro Definitions
 ******************************************************************************/

/* CAN Message IDs for FOC debug data */
#define CAN_ID_FOC_CURRENT_INFO         0x100   /* FOC current reference and measured values */
#define CAN_ID_FOC_VOLTAGE_CURRENT_AB   0x101   /* FOC voltage reference (DQ) and current (Alpha/Beta) */
#define CAN_ID_FOC_VOLTAGE_AB_BEMF      0x102   /* FOC voltage reference and BEMF in Alpha/Beta frame */
#define CAN_ID_FOC_PHASE_CURRENT        0x103   /* FOC three phase current (Iu, Iv, Iw) */
#define CAN_ID_FW_CONTROL_VOLTAGE1      0x104   /* Flux Weakening control voltage parameters */
#define CAN_ID_FW_CONTROL_CURRENT       0x105   /* Flux Weakening control current references */
#define CAN_ID_FW_CONTROL_SPEED         0x106   /* Flux Weakening control speed parameters */
#define CAN_ID_FW_CONTROL_STATUS        0x107   /* Flux Weakening control status and mode */

/* Scaling factors for signal conversion */
#define SCALE_FACTOR_CURRENT            100.0f   /* 0.01 A/bit */
#define SCALE_FACTOR_VOLTAGE            100.0f   /* 0.01 V/bit */
#define SCALE_FACTOR_SPEED              1.0f     /* 1 RPM/bit */
#define SCALE_FACTOR_FW_DEPTH           1000.0f  /* 0.001 /bit */

/* Data limits for saturation */
#define LIMIT_SINT16_MIN                -32768
#define LIMIT_SINT16_MAX                32767
#define LIMIT_UINT16_MAX                65535

/*******************************************************************************
 *                            Type Definitions
 ******************************************************************************/

/* CAN message structure for FOC Current Info (0x100) */
typedef struct
{
    sint16 idqRef_real;     /* IQ15 format, range: -327.68 ~ 327.67 A */
    sint16 idqRef_imag;
    sint16 idqMeas_real;
    sint16 idqMeas_imag;
} CanMsg_FocCurrentInfo_t;

/* CAN message structure for FOC Voltage and Current AB (0x101) */
typedef struct
{
    sint16 vdqRef_real;     /* IQ15 format, range: -327.68 ~ 327.67 V */
    sint16 vdqRef_imag;
    sint16 iab_real;
    sint16 iab_imag;
} CanMsg_FocVoltageCurrentAB_t;

/* CAN message structure for FOC Voltage AB and BEMF (0x102) */
typedef struct
{
    sint16 vabRef_real;     /* IQ15 format, range: -327.68 ~ 327.67 V */
    sint16 vabRef_imag;
    sint16 vabBemf_real;
    sint16 vabBemf_imag;
} CanMsg_FocVoltageABBemf_t;

/* CAN message structure for FOC Phase Current (0x103) */
typedef struct
{
    sint16 iPhaseU;         /* Phase U current, 0.01 A/bit, range: -327.68 ~ 327.67 A */
    sint16 iPhaseV;         /* Phase V current */
    sint16 iPhaseW;         /* Phase W current */
    sint16 reserved;        /* Reserved for future use */
} CanMsg_FocPhaseCurrent_t;

/* CAN message structure for FW Control Voltage1 (0x103) */
typedef struct
{
    uint16 Vdc;             /* IQ15 format, range: 0 ~ 655.35 V */
    uint16 Vmax;
    uint16 Vs_ref;
    uint16 Vs_fbk;
} CanMsg_FwControlVoltage1_t;

/* CAN message structure for FW Control Current (0x104) */
typedef struct
{
    sint16 Vs_err;          /* IQ15 format, range: -327.68 ~ 327.67 V */
    sint16 Id_ref;          /* IQ15 format, range: -327.68 ~ 327.67 A */
    sint16 Iq_ref;
    sint16 Id_ref_fw;
} CanMsg_FwControlCurrent_t;

/* CAN message structure for FW Control Speed (0x105) */
typedef struct
{
    sint16 Id_max;          /* IQ15 format, range: -327.68 ~ 327.67 A */
    sint16 BaseSpeedRPM;    /* 1 RPM/bit */
    sint16 SpeedRPM;
    sint16 CornerSpeedRPM;
} CanMsg_FwControlSpeed_t;

/* CAN message structure for FW Control Status (0x106) */
typedef struct
{
    uint8  mode;            /* FwControlMode: 0=MTPA, 1=FW_Enable, 2=MTPV, 3=MaxCurrent */
    uint8  fwActive;        /* 0=Inactive, 1=Active */
    uint16 fwDepth;         /* IQ15 format, range: 0 ~ 65.535 */
    uint16 Reserved1;
    uint16 Reserved2;
} CanMsg_FwControlStatus_t;

/*******************************************************************************
 *                          Function Prototypes
 ******************************************************************************/

/* Initialization function */
extern void MotorCanDebug_Init(void);

/* Main send function - call this periodically (e.g., 10ms) */
extern void MotorCanDebug_SendAll(const MotorControl* const motorCtrl);

/* Send all messages immediately - for debugging or fault recording */
extern void MotorCanDebug_SendAllImmediate(const MotorControl* const motorCtrl);

/* Debug functions */
extern void MotorCanDebug_GetDebugInfo(uint8* seq, uint32* lastId, uint32* errCnt, uint32* cnt);
extern void MotorCanDebug_ResetSequence(void);

/* Individual message send functions */
extern void MotorCanDebug_SendFocCurrentInfo(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFocVoltageCurrentAB(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFocVoltageABBemf(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFocPhaseCurrent(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFwControlVoltage1(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFwControlCurrent(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFwControlSpeed(const MotorControl* const motorCtrl);
extern void MotorCanDebug_SendFwControlStatus(const MotorControl* const motorCtrl);

/* Helper functions for float to fixed point conversion */
extern sint16 MotorCanDebug_FloatToSint16(float value, float scale);
extern uint16 MotorCanDebug_FloatToUint16(float value, float scale);

#endif /* MOTORCANDEBUG_H_ */
