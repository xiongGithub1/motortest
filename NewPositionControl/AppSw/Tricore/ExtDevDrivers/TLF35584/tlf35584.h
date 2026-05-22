/*
 * tlf35584.h
 *
 *  Created on: 2020Äê3ÔÂ13ÈÕ
 *      Author: aiq
 */

#ifndef _TLF35584_H_
#define _TLF35584_H_

#include "Cpu0_Main.h"
#include "IfxCpu_Trap.h"

#include "SpiIf.h"
#include "IfxCpu_Intrinsics.h"

#include "IfxCpu_Trap.h"

#include "tlf35584_a.h"
#include "tlf35584_a_regdef.h"
#include "tlf35584_conf_status_reg.h"
#include "tlf35584_control_reg.h"
#include "tlf35584_device_conf_reg.h"
#include "tlf35584_protected_reg.h"
#include "tlf35584_status_reg.h"
#include "tlf35584_wake_timer_conf_reg.h"
#include "tlf35584_watchdog_com_reg.h"
#include "tlf35584_buck_reg.h"
#include "tlf35584_global_testmode_reg.h"

#define TLF_WRITE		1
#define TLF_CLEAR		1
#define TLF_READ		0

typedef struct{
	uint16	p:1;				/** \brief	[0]	         	xor*/
	uint16	data:8;				/** \brief	[1..8]		  	 data*/
	uint16	address	:6;			/** \brief	[9..14]		 	address*/
	uint16	cmd:1;				/** \brief	[15] 			 cmd*/
}Tlf35584_SscReceive_bits;

typedef union
{
    uint16 U;
    Tlf35584_SscReceive_bits B;
} Tlf35584_SscReceive_Write;

typedef struct{
	uint16	p:1;				/** \brief	[0]				xor*/
	uint16	data:8;				/** \brief	[1..8]		  	 data*/
	uint16	status	:6;			/** \brief	[9..14]		 	status*/
	uint16	cmd:1;				/** \brief	[15] 				 */
}Tlf35584_SscReceive1_bits;

typedef union
{
    uint16 U;
    Tlf35584_SscReceive1_bits B;
} Tlf35584_SscReceive_Read;

typedef struct Tlf35584
{
	Tlf35584_SscReceive_Write Write;
	Tlf35584_SscReceive_Read Read;
}Tlf35584;

extern Tlf35584 tlf35584;

//tlf35584.c
uint16 Data_Spi(boolean CMD, uint16 Address, uint16 Data);
boolean tlf35584_unlock(void);
boolean tlf35584_lock(void);
boolean tlf35584_write_protected_registers_single(uint16 Address, uint16 Data);
boolean tlf35584_mode_changed(uint8 mode);
void tlf35584_port_init(void);
boolean tlf35584_init(void);
boolean tlf35584_other_ldo_config(uint8 trk2, uint8 trk1, uint8 com, uint8 vref);
boolean tlf35584_status_flag(boolean CMD);
boolean tlf35584_readOnly_status(void);
boolean INT_IF_Process(void);
extern void Tlf35584_Normal_To_Sleep(void);

boolean tlf35584_write_protected_registers_single_err(uint16 Address, uint16 Data);
boolean tlf35584_lock_err(void);
boolean tlf35584_unlock_err(void);

#endif /* _TLF35584_H_ */
