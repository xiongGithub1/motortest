/*
 * MotorCanDebug.c
 *
 *  Created on: 2026骞�4鏈�7鏃�
 *      Author: Kimi
 *  Description: CAN debug interface implementation for FOC motor control variables
 */

/*******************************************************************************
 *                              Includes
 ******************************************************************************/
#include "MotorCanDebug.h"
#include "McmCanFunctions.h"
#include "Stm.h"
#include <math.h>

/*******************************************************************************
 *                          Local Variables
 ******************************************************************************/
/* CAN message configuration for each debug message
 * NOTE: All messages use bufferNumber = 0 (or 1) because CAN controller 
 * only has 2 TX buffers. The message ID is used to distinguish messages.
 */
static const canFdUseCaseConfigType canDebugMsgConfig[8] = {
    {0, CAN_ID_FOC_CURRENT_INFO,       IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FOC_VOLTAGE_CURRENT_AB, IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FOC_VOLTAGE_AB_BEMF,    IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FOC_PHASE_CURRENT,      IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FW_CONTROL_VOLTAGE1,    IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FW_CONTROL_CURRENT,     IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FW_CONTROL_SPEED,       IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8},
    {0, CAN_ID_FW_CONTROL_STATUS,      IfxCan_MessageIdLength_standard, IfxCan_FrameMode_standard, IfxCan_DataLengthCode_8}
};

/*******************************************************************************
 *                          Local Definitions
 ******************************************************************************/

/* Timeout counter for periodic sending */
static uint32 sendCounter = 0;

/* Message sequence counter */
static volatile uint8 msgSequence = 0;

/* Debug: last sent message ID for monitoring */
static uint32 lastSentId = 0;

/* Debug: send error counter */
static uint32 sendErrorCounter = 0;

/*******************************************************************************
 *                          Local Function Prototypes
 ******************************************************************************/
static void PackAndSendCanMessage(uint8 msgIdx, const void* data);

/*******************************************************************************
 *                          Function Implementations
 ******************************************************************************/

/**
 * @brief Initialize CAN debug module
 */
void MotorCanDebug_Init(void)
{
    sendCounter = 0;
    msgSequence = 0;
    /* Additional initialization if needed */
}

/**
 * @brief Convert float to sint16 with scaling and saturation
 * @param value Float value to convert
 * @param scale Scaling factor (e.g., 100.0 for 0.01 resolution)
 * @return sint16 Scaled and saturated value
 */
sint16 MotorCanDebug_FloatToSint16(float value, float scale)
{
    float scaledValue = value * scale;
    
    /* Saturation */
    if (scaledValue > LIMIT_SINT16_MAX)
    {
        return LIMIT_SINT16_MAX;
    }
    else if (scaledValue < LIMIT_SINT16_MIN)
    {
        return LIMIT_SINT16_MIN;
    }
    else
    {
        return (sint16)scaledValue;
    }
}

/**
 * @brief Convert float to uint16 with scaling and saturation
 * @param value Float value to convert
 * @param scale Scaling factor
 * @return uint16 Scaled and saturated value
 */
uint16 MotorCanDebug_FloatToUint16(float value, float scale)
{
    float scaledValue = value * scale;
    
    /* Saturation */
    if (scaledValue > LIMIT_UINT16_MAX)
    {
        return LIMIT_UINT16_MAX;
    }
    else if (scaledValue < 0.0f)
    {
        return 0;
    }
    else
    {
        return (uint16)scaledValue;
    }
}

/**
 * @brief Pack and send CAN message using McmCanFunctions
 * @param msgIdx Message index (0-6) corresponding to canDebugMsgConfig
 * @param data Pointer to data buffer (8 bytes)
 */
static void PackAndSendCanMessage(uint8 msgIdx, const void* data)
{
    uint32 txData[2];
    const uint8* src = (const uint8*)data;
    
    /* Pack 8 bytes into two 32-bit words */
    txData[0] = ((uint32)src[0]) | ((uint32)src[1] << 8) | 
                ((uint32)src[2] << 16) | ((uint32)src[3] << 24);
    txData[1] = ((uint32)src[4]) | ((uint32)src[5] << 8) | 
                ((uint32)src[6] << 16) | ((uint32)src[7] << 24);
    
    /* Send via CAN Node 0 using existing driver */
    if (msgIdx < 8)
    {
        CanTxBuffer(&g_CanBasic.drivers.canNode[0], &canDebugMsgConfig[msgIdx], txData);
        
        /* 
         * Small delay to ensure message is sent before next call.
         * CAN at 500kbps takes ~200us for 8-byte frame.
         * This delay prevents buffer overflow when sending multiple messages.
         */
        delay_us(50);
    }
}

/**
 * @brief Send FOC Current Info message (0x100)
 * Contains: idqRef (real/imag), idqMeas (real/imag)
 */
void MotorCanDebug_SendFocCurrentInfo(const MotorControl* const motorCtrl)
{
    CanMsg_FocCurrentInfo_t msg;
    
    /* Pack idqRef (reference current in DQ frame) */
    msg.idqRef_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.idqRef.real, SCALE_FACTOR_CURRENT);
    msg.idqRef_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.idqRef.imag, SCALE_FACTOR_CURRENT);
    
    /* Pack idqMeas (measured current in DQ frame) */
    msg.idqMeas_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.idqMeas.real, SCALE_FACTOR_CURRENT);
    msg.idqMeas_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.idqMeas.imag, SCALE_FACTOR_CURRENT);
    
    /* Send message */
    PackAndSendCanMessage(0, &msg);
}

/**
 * @brief Send FOC Voltage and Current AB message (0x101)
 * Contains: vdqRef (real/imag), iab (real/imag)
 */
void MotorCanDebug_SendFocVoltageCurrentAB(const MotorControl* const motorCtrl)
{
    CanMsg_FocVoltageCurrentAB_t msg;
    
    /* Pack vdqRef (reference voltage in DQ frame) */
    msg.vdqRef_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vdqRef.real, SCALE_FACTOR_VOLTAGE);
    msg.vdqRef_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vdqRef.imag, SCALE_FACTOR_VOLTAGE);
    
    /* Pack iab (current in Alpha/Beta frame) */
    msg.iab_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.iab.real, SCALE_FACTOR_CURRENT);
    msg.iab_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.iab.imag, SCALE_FACTOR_CURRENT);
    
    /* Send message */
    PackAndSendCanMessage(1, &msg);
}

/**
 * @brief Send FOC Voltage AB and BEMF message (0x102)
 * Contains: vabRef (real/imag), vabBemf (real/imag)
 */
void MotorCanDebug_SendFocVoltageABBemf(const MotorControl* const motorCtrl)
{
    CanMsg_FocVoltageABBemf_t msg;
    
    /* Pack vabRef (reference voltage in Alpha/Beta frame) */
    msg.vabRef_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vabRef.real, SCALE_FACTOR_VOLTAGE);
    msg.vabRef_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vabRef.imag, SCALE_FACTOR_VOLTAGE);
    
    /* Pack vabBemf (back EMF voltage in Alpha/Beta frame) */
    msg.vabBemf_real = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vabBemf.real, SCALE_FACTOR_VOLTAGE);
    msg.vabBemf_imag = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.vabBemf.imag, SCALE_FACTOR_VOLTAGE);
    
    /* Send message */
    PackAndSendCanMessage(2, &msg);
}

/**
 * @brief Send FOC Phase Current message (0x103)
 * Contains: iPhaseMeas (U, V, W)
 */
void MotorCanDebug_SendFocPhaseCurrent(const MotorControl* const motorCtrl)
{
    CanMsg_FocPhaseCurrent_t msg;
    
    /* Pack three phase currents */
    msg.iPhaseU = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.iPhaseMeas.u, SCALE_FACTOR_CURRENT);
    msg.iPhaseV = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.iPhaseMeas.v, SCALE_FACTOR_CURRENT);
    msg.iPhaseW = MotorCanDebug_FloatToSint16(motorCtrl->pmsmFoc.iPhaseMeas.w, SCALE_FACTOR_CURRENT);
    msg.reserved = 0;
    
    /* Send message */
    PackAndSendCanMessage(3, &msg);
}

/**
 * @brief Send FW Control Voltage1 message (0x103)
 * Contains: Vdc, Vmax, Vs_ref, Vs_fbk
 */
void MotorCanDebug_SendFwControlVoltage1(const MotorControl* const motorCtrl)
{
    CanMsg_FwControlVoltage1_t msg;
    
    /* Pack voltage parameters */
    msg.Vdc = MotorCanDebug_FloatToUint16(motorCtrl->fwControl.Vdc, SCALE_FACTOR_VOLTAGE);
    msg.Vmax = MotorCanDebug_FloatToUint16(motorCtrl->fwControl.Vmax, SCALE_FACTOR_VOLTAGE);
    msg.Vs_ref = MotorCanDebug_FloatToUint16(motorCtrl->fwControl.Vs_ref, SCALE_FACTOR_VOLTAGE);
    msg.Vs_fbk = MotorCanDebug_FloatToUint16(motorCtrl->fwControl.Vs_fbk, SCALE_FACTOR_VOLTAGE);
    
    /* Send message */
    PackAndSendCanMessage(4, &msg);
}

/**
 * @brief Send FW Control Current message (0x105)
 * Contains: Vs_err, Id_ref, Iq_ref, Id_ref_fw
 */
void MotorCanDebug_SendFwControlCurrent(const MotorControl* const motorCtrl)
{
    CanMsg_FwControlCurrent_t msg;
    
    /* Pack current reference parameters */
    msg.Vs_err = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.Vs_err, SCALE_FACTOR_VOLTAGE);
    msg.Id_ref = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.Id_ref, SCALE_FACTOR_CURRENT);
    msg.Iq_ref = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.Iq_ref, SCALE_FACTOR_CURRENT);
    msg.Id_ref_fw = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.Id_ref_fw, SCALE_FACTOR_CURRENT);
    
    /* Send message */
    PackAndSendCanMessage(5, &msg);
}

/**
 * @brief Send FW Control Speed message (0x106)
 * Contains: Id_max, BaseSpeedRPM, SpeedRPM, CornerSpeedRPM
 */
void MotorCanDebug_SendFwControlSpeed(const MotorControl* const motorCtrl)
{
    CanMsg_FwControlSpeed_t msg;
    
    /* Pack current limit and speed parameters */
    msg.Id_max = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.Id_max, SCALE_FACTOR_CURRENT);
    msg.BaseSpeedRPM = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.baseSpeedRPM, SCALE_FACTOR_SPEED);
    msg.SpeedRPM = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.speedRPM, SCALE_FACTOR_SPEED);
    msg.CornerSpeedRPM = MotorCanDebug_FloatToSint16(motorCtrl->fwControl.cornerSpeedRPM, SCALE_FACTOR_SPEED);
    
    /* Send message */
    PackAndSendCanMessage(7, &msg);
}

/**
 * @brief Send FW Control Status message (0x107)
 * Contains: mode, fwActive, fwDepth
 */
void MotorCanDebug_SendFwControlStatus(const MotorControl* const motorCtrl)
{
    CanMsg_FwControlStatus_t msg;
    
    /* Pack status parameters */
    msg.mode = (uint8)motorCtrl->fwControl.mode;
    msg.fwActive = motorCtrl->fwControl.fwActive ? 1 : 0;
    msg.fwDepth = MotorCanDebug_FloatToUint16(motorCtrl->fwControl.fwDepth, SCALE_FACTOR_FW_DEPTH);
    msg.Reserved1 = 0;
    msg.Reserved2 = 0;
    
    /* Send message */
    PackAndSendCanMessage(6, &msg);
}

/**
 * @brief Send all CAN debug messages
 * Call this function periodically (e.g., every 10ms)
 * Uses round-robin scheduling to avoid bus overload
 */
void MotorCanDebug_SendAll(const MotorControl* const motorCtrl)
{
    /* Round-robin sending to distribute bus load */
    switch (msgSequence)
    {
        case 0:
            MotorCanDebug_SendFocCurrentInfo(motorCtrl);
            break;
        case 1:
            MotorCanDebug_SendFocVoltageCurrentAB(motorCtrl);
            break;
        case 2:
            MotorCanDebug_SendFocVoltageABBemf(motorCtrl);
            break;
        case 3:
            MotorCanDebug_SendFocPhaseCurrent(motorCtrl);
            break;
        case 4:
            MotorCanDebug_SendFwControlVoltage1(motorCtrl);
            break;
        case 5:
            MotorCanDebug_SendFwControlCurrent(motorCtrl);
            break;
        case 6:
            MotorCanDebug_SendFwControlSpeed(motorCtrl);
            break;
        case 7:
            MotorCanDebug_SendFwControlStatus(motorCtrl);
            break;
        default:
            msgSequence = 0;
            sendErrorCounter++;
            return;
    }
    
    /* Increment sequence counter */
    msgSequence = msgSequence + 1;
    if (msgSequence > 7)
    {
        msgSequence = 0;
    }
    
    sendCounter++;
}

/* Alternative: Send all messages at once (higher bus load) */
void MotorCanDebug_SendAllImmediate(const MotorControl* const motorCtrl)
{
    MotorCanDebug_SendFocCurrentInfo(motorCtrl);
    MotorCanDebug_SendFocVoltageCurrentAB(motorCtrl);
    MotorCanDebug_SendFocVoltageABBemf(motorCtrl);
    MotorCanDebug_SendFocPhaseCurrent(motorCtrl);
    MotorCanDebug_SendFwControlVoltage1(motorCtrl);
    MotorCanDebug_SendFwControlCurrent(motorCtrl);
    MotorCanDebug_SendFwControlSpeed(motorCtrl);
    MotorCanDebug_SendFwControlStatus(motorCtrl);
}
