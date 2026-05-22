/*
 * MotorCanDebug_Example.c
 *
 *  Usage example for MotorCanDebug module
 *  此文件展示如何在主程序中集成CAN调试功能
 */

/*******************************************************************************
 *                              Includes
 ******************************************************************************/
#include "Cpu0_Main.h"
#include "MotorCanDebug.h"
#include "Stm.h"

/*******************************************************************************
 *                          Global Variables
 ******************************************************************************/
static uint32 canDebugTimer = 0;
static boolean canDebugEnabled = TRUE;

/*******************************************************************************
 *                          Function Implementations
 ******************************************************************************/

/**
 * @brief 初始化CAN调试功能
 * 在 MainInit() 中调用
 */
void App_MotorCanDebugInit(void)
{
    MotorCanDebug_Init();
    canDebugTimer = Stm_GetSystemClock();
}

/**
 * @brief 主循环中调用CAN调试发送
 * 在 MainProgram() 或中断中定期调用
 * 
 * 建议调用周期: 1ms - 10ms
 * 发送周期: 约70ms (7条消息，每周期发送1条)
 */
void App_MotorCanDebugHandler(void)
{
    if (canDebugEnabled)
    {
        /* 方式1: 轮询发送，每周期发送1条消息，总周期70ms
         * 适合正常调试，降低总线负载
         */
        MotorCanDebug_SendAll(&g_motorControl);
        
        /* 方式2: 立即发送所有消息
         * 适合瞬态捕获，但会增加总线负载
         * 取消注释以下代码使用:
         */
        /*
        static uint32 lastSendTime = 0;
        uint32 currentTime = Stm_GetSystemClock();
        if ((currentTime - lastSendTime) >= 10000) // 每10ms发送一次
        {
            MotorCanDebug_SendAllImmediate(&g_motorControl);
            lastSendTime = currentTime;
        }
        */
    }
}

/**
 * @brief 启用/禁用CAN调试
 */
void App_SetMotorCanDebugEnable(boolean enable)
{
    canDebugEnabled = enable;
}

/**
 * @brief 在特定事件中发送所有数据（如故障时）
 */
void App_MotorCanDebug_SendOnFault(void)
{
    /* 故障时立即发送所有数据用于诊断 */
    MotorCanDebug_SendAllImmediate(&g_motorControl);
}

/*******************************************************************************
 *                          集成说明
 ******************************************************************************/
/*
 * 1. 在 Main_Init.c 的 Peripherals_init() 中添加：
 *    App_MotorCanDebugInit();
 * 
 * 2. 在 Main_Program.c 的 MainProgram() 中添加：
 *    App_MotorCanDebugHandler();
 * 
 * 3. 或者在中断中调用（推荐在慢速中断如GPT12_T6中）：
 *    #if (ISR_PRIORITY_GPT12_T6 > 0)
 *    IFX_INTERRUPT(ISR_gpt12_t6_hander, 0, ISR_PRIORITY_GPT12_T6)
 *    {
 *        IfxCpu_enableInterrupts();
 *        MotorCanDebug_SendAll(&g_motorControl);
 *    }
 *    #endif
 * 
 * 4. 故障处理中调用：
 *    if (motorCtrl->controlParameters.state == StateMachine_motorFaulit)
 *    {
 *        App_MotorCanDebug_SendOnFault();
 *    }
 */
