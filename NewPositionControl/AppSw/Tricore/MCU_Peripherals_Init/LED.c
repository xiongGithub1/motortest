/*
 * LED.c
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */

#include "LED.h"
#include "Tmr.h"
#include "McmCanFunctions.h"

#include "PmsmFoc_FPT183Sense.h"
#include "PmsmFoc_TempBatterySense.h"
#include "tle5012b.h"

Ifx_TickTime            ledTime;
Ifx_TickTime            canTime;


/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void    led_init(void)
{
    /* Initialize GPIO pins for LEDs */
    IfxPort_setPinMode(LED1, IfxPort_Mode_outputPushPullGeneral);
    IfxPort_setPinMode(LED2, IfxPort_Mode_outputPushPullGeneral);


    /* Turn off all LEDs */
    IfxPort_setPinState(LED1, IfxPort_State_low);
    IfxPort_setPinState(LED2, IfxPort_State_low);

    return;
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void    led_run(void)
{
    /* tmr * led 1 */
    if(0 == TMR_getAndSetFlag(&ledTime,  TMR_LED1, TIMER_INDEX_1MS))
    {
        IfxPort_setPinState(LED1, IfxPort_State_toggled);
 //       IfxPort_setPinState(LED2, IfxPort_State_toggled);

        PmsmFoc_TempPower_ADC_Trigger();
        PmsmFoc_TempMos_BattVolt_ADC_Trigger();
        PmsmFoc_PFT183_ADC_Trigger();

 //       tle5012b_read_angle();
    }
    return;
}


void	can_run(void)
{
    if(0 == TMR_getAndSetFlag(&canTime,  TMR_CAN, TIMER_INDEX_1MS))
    {
//    	Can0node0_TxBuffer();
    }
    return;
}
