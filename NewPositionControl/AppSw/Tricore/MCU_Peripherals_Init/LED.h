/*
 * LED.h
 *
 *  Created on: 2023骞�鏈�5鏃�
 *      Author: zhaopinyong
 */

#ifndef LED_H_
#define LED_H_


#include "Bsp.h"
#include "IfxPort.h"
#include "Configuration.h"

#define     TMR_LED1                500
#define     TMR_LED2                500
#define     TMR_CAN					100

extern      Ifx_TickTime            ledTime;


IFX_EXTERN void led_init(void);
IFX_EXTERN void led_run(void);
IFX_EXTERN void	can_run(void);

/* Switch on a specific LED */
IFX_INLINE void turnLEDOn(Ifx_P *port, uint8 pinIndex)
{
    /* LEDs are low active == LED ON. For LED ON set LED Port Pin to LOW. */
    IfxPort_setPinHigh(port, pinIndex);
}

/* Switch off a specific LED */
IFX_INLINE void turnLEDOff(Ifx_P *port, uint8 pinIndex)
{
    /* LEDs are low active == LED ON. For LED OFF set LED Port Pin to HIGH. */
	IfxPort_setPinLow(port, pinIndex);
}


#endif /* LED_H_ */
