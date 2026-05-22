/*
 * TLE5012.h
 *
 *  Created on: 2023骞�鏈�4鏃�
 *      Author: zhaopinyong
 */

#ifndef PTIC7218_H_
#define PTIC7218_H_

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Cpu/Std/Ifx_Types.h"
#include "Qspi/SpiMaster/IfxQspi_SpiMaster.h"
#include "tpic7218_a.h"
#include "Gtm_TimInit.h"

#include "Bsp.h"
#include "IfxPort.h"
#include "Configuration.h"

// SPI Configurations for TLF35584 Channel
#define IFX_TPIC7218_SPI_BUFFER_SIZE         (1U)
#define IFX_TPIC7218_BAUDRATE                (5.0e6)
#define IFX_TPIC7218_BAUDRATE                (5.0e6)
#define IFX_TPIC7218_DATAWIDTH               (16U)

typedef boolean (*IfxTPIC7218_SpiExchangeIfPtrType)(void *, void *, void *, Ifx_SizeT);
typedef boolean (*IfxTPIC7218_SpiGetStatusIfPtrType)(void *);

typedef enum{
	address00	= 0x0,
	address01,
	address02,
	address03,
	address04,
	address05,
	address06,
	address07,
	address08,
	address09,
	address0A,
	address0B,
	address0C,
	address0D,
	address0E,
	address0F,
	address10,
	address11,
	address12,
	address13,
	address14,
	address15,
	address16,
	address17,
	address18,
	address19,
	address1A,
	address1B,
	address1C,
	address1D,
}tpic7218_registers_t;

typedef struct
{
    Result result[4];

}WheelSpeed;

//IFX_EXTERN WheelSpeed wheelSpeed;


IFX_EXTERN uint8 tpic7218data[30];

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
IFX_EXTERN uint8 tpic7218_read(uint8 address, uint8 cs);
IFX_EXTERN uint8 tpic7218_write(uint8 address, uint8 data, uint8 cs);
IFX_EXTERN void tpic7218_read_interrupt_CMD(uint8 address, uint8 cs, boolean En);
IFX_EXTERN void tpic7218_write_interrupt_CMD(uint8 address, uint8 data, uint8 cs, boolean En);
IFX_EXTERN boolean tpic7218_SPI_interrupt_finish(void);
IFX_EXTERN void tpic7218_test(void);

IFX_EXTERN void wheelSpeed1Handler(WheelSpeed* wheelSpeed);
IFX_EXTERN void wheelSpeed2Handler(WheelSpeed* wheelSpeed);
IFX_EXTERN void wheelSpeed3Handler(WheelSpeed* wheelSpeed);
IFX_EXTERN void wheelSpeed4Handler(WheelSpeed* wheelSpeed);

IFX_EXTERN void tpic7218_RegisterInitF(uint8 CS);
IFX_INLINE void tpic7218_nRSTinit(void)
{
    /* Initialize GPIO pins for LEDs */
    IfxPort_setPinMode(tpic7218_nRST, IfxPort_Mode_outputPushPullGeneral);

    /* set output is low */
    IfxPort_setPinState(tpic7218_nRST, IfxPort_State_low);
}

IFX_INLINE void tpic7218_nRST_setHigh(void)
{
    /* set output is high */
    IfxPort_setPinState(tpic7218_nRST, IfxPort_State_high);
}
IFX_INLINE void tpic7218_nRST_setLow(void)
{
    /* set output is low */
    IfxPort_setPinState(tpic7218_nRST, IfxPort_State_low);
}

#endif /* TLE5012_H_ */
