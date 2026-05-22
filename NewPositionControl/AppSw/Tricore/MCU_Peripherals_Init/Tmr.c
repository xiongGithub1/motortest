/*
 * Tmr.c
 *
 *  Created on: 2023年6月15日
 *      Author: zhaopinyong
 */


#include "LED.h"
#include "Tmr.h"

Ifx_TickTime            bspTime;

/*
** ============================================================================
** @Function    ：
** @Description ：
** @Parameters  ：
** @Returns     ：
** @Date        ：
** ============================================================================
*/
void TMR_init(void)
{
    /*
     * TC3xx
     */
    /* bsp time */
    initTime();

    /* bsp */
    bspTime = getDeadLine(TMR_BSP * TimeConst[TIMER_INDEX_1MS] );
    /* led */
    ledTime = getDeadLine(TMR_LED1 * TimeConst[TIMER_INDEX_1MS] );

}

/*
** ============================================================================
** @Function    ：
** @Description ：
** @Parameters  ：
**              mode:
**              #define TIMER_INDEX_10NS  (0)
     TIMER_INDEX_100NS (1)
    TIMER_INDEX_1US   (2)
    TIMER_INDEX_10US  (3)
    TIMER_INDEX_100US (4)
    TIMER_INDEX_1MS   (5)
    TIMER_INDEX_10MS  (6)
    TIMER_INDEX_100MS (7)
    TIMER_INDEX_1S    (8)
    TIMER_INDEX_10S   (9)
    TIMER_INDEX_100S  (10)
 ** @Returns     ：
 ** @Date        ：
** ============================================================================
*/
int TMR_getAndSetFlag(Ifx_TickTime *cnt,  uint32 tmr, uint32 mode)
{

    uint8   r=1;

    /* BSP */
    if(isDeadLine(*cnt) )
    {
//        bspTime = getDeadLine(ms * TimeConst[TIMER_INDEX_1MS] );
        *cnt = getDeadLine(tmr * TimeConst[mode] );
        r=0;
    }

    return r;
}

/*
 ** ============================================================================
 ** @Function    ：
 ** @Description ：
 ** @Parameters  ：
 ** @Returns     ：
 ** @Date        ：
 ** ============================================================================
 */
void    TMR_blinkyBsp(void)
{
    /* tmr * bsp */
    if(0 == TMR_getAndSetFlag(&bspTime,  TMR_BSP, TIMER_INDEX_1MS))
    {
        /*  for test   */
        IfxPort_setPinState(LED1, IfxPort_State_toggled);
    }

    /* tmr * led 1 */
    if(0 == TMR_getAndSetFlag(&ledTime,  TMR_LED1, TIMER_INDEX_1MS))
    {
        /*  for test   */
        IfxPort_setPinState(LED2, IfxPort_State_toggled);
    }
}



