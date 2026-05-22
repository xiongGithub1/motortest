/*
 * tlf35584_a.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_A_H_
#define _TLF35584_A_H_

#include "tlf35584_a_regdef.h"

typedef enum{

	DEVCFG0					= 0x0,
	DEVCFG1					= 0x1,
	DEVCFG2					= 0x2,
	PROTCFG					= 0x3,
	SYSPCFG0				= 0x4,
	SYSPCFG1				= 0x5,
	WDCFG0					= 0x6,
	WDCFG1					= 0x7,
	FWDCFG					= 0x8,
	WWDCFG0					= 0x9,
	WWDCFG1					= 0xA,
	RSYSPCFG0				= 0xB,
	RSYSPCFG1				= 0xC,
	RWDCFG0					= 0xD,
	RWDCFG1					= 0xE,
	RFWDCFG					= 0xF,
	RWWDCFG0				= 0x10,
	RWWDCFG1				= 0x11,
	WKTIMCFG0				= 0x12,
	WKTIMCFG1				= 0x13,
	WKTIMCFG2				= 0x14,
	DEVCTRL					= 0x15,
	DEVCTRLN				= 0x16,
	WWDSCMD					= 0x17,
	FWDRSP					= 0x18,
	FWDRSPSYNC				= 0x19,
	SYSFAIL					= 0x1A,
	INITERR					= 0x1B,
	IF						= 0x1C,
	SYSSF					= 0x1D,
	WKSF					= 0x1E,
	SPISF					= 0x1F,
	MONSF0					= 0x20,
	MONSF1					= 0x21,
	MONSF2					= 0x22,
	MONSF3					= 0x23,
	OTFAIL					= 0x24,
	OTWRNSF					= 0x25,
	VMONSTAT				= 0x26,
	DEVSTAT					= 0x27,
	PROTSTAT				= 0x28,
	WWDSTAT					= 0x29,
	FWDSTAT0				= 0x2A,
	FWDSTAT1				= 0x2B,
	ABIST_CTRL0				= 0x2C,
	ABIST_CTRL1				= 0x2D,
	ABIST_SELECT0			= 0x2E,
	ABIST_SELECT1			= 0x2F,
	ABIST_SELECT2			= 0x30,
	GTM						= 0x3F,
	BCK_FREQ_CHANGE			= 0x31,
	BCK_FRE_SPREAD			= 0x32,
	BCK_MAIN_CTRL			= 0x33,
}tlf_registers_t;


typedef struct SFR
{
	struct Device_conf
	{
		DEVCFG0_TYPE			DEVCFG0_Type;
		DEVCFG1_TYPE			DEVCFG1_Type;
		DEVCFG2_TYPE			DEVCFG2_Type;
	}Device_conf;

	struct Protected_conf
	{
		PROTCFG_TYPE			PROTCFG_Type;
		SYSPCFG0_TYPE			SYSPCFG0_Type;
		SYSPCFG1_TYPE			SYSPCFG1_Type;
		WDCFG0_TYPE				WDCFG0_Type;
		WDCFG1_TYPE				WDCFG1_Type;
		FWDCFG_TYPE				FWDCFG_Type;
		WWDCFG0_TYPE			WWDCFG0_Type;
		WWDCFG1_TYPE			WWDCFG1_Type;
	}Protected_conf;

	struct Protected_status
	{
		RSYSPCFG0_TYPE			RSYSPCFG0_Type;
		RSYSPCFG1_TYPE			RSYSPCFG1_Type;
		RWDCFG0_TYPE			RWDCFG0_Type;
		RWDCFG1_TYPE			RWDCFG1_Type;
		RFWDCFG_TYPE			RFWDCFG_Type;
		RWWDCFG0_TYPE			RWWDCFG0_Type;
		RWWDCFG1_TYPE			RWWDCFG1_Type;
	}Protected_status;

	struct Wake_timer_conf
	{
		WKTIMCFG0_TYPE			WKTIMCFG0_Type;
		WKTIMCFG1_TYPE			WKTIMCFG1_Type;
		WKTIMCFG2_TYPE			WKTIMCFG2_Type;
	}Wake_timer_conf;

	struct Device_control_req
	{
		DEVCTRL_TYPE			DEVCTRL_Type;
		DEVCTRLN_TYPE			DEVCTRLN_Type;
	}Device_control_req;

	struct Watchdog_command
	{
		WWDSCMD_TYPE			WWDSCMD_Type;
		FWDRSP_TYPE				FWDRSP_Type;
		FWDRSPSYNC_TYPE			FWDRSPSYNC_Type;
	}Watchdog_command;

	struct Status_flags
	{
		SYSFAIL_TYPE			SYSFAIL_Type;
		INITERR_TYPE			INITERR_Type;
		IF_TYPE					IF_Type;
		SYSSF_TYPE				SYSSF_Type;
		WKSF_TYPE				WKSF_Type;
		SPISF_TYPE				SPISF_Type;
		MONSF0_TYPE				MONSF0_Type;
		MONSF1_TYPE				MONSF1_Type;
		MONSF2_TYPE				MONSF2_Type;
		MONSF3_TYPE				MONSF3_Type;
		OTFAIL_TYPE				OTFAIL_Type;
		OTWRNSF_TYPE			OTWRNSF_Type;
	}Status_flags;

	struct Status_only_read
	{
		VMONSTAT_TYPE			VMONSTAT_Type;
		DEVSTAT_TYPE			DEVSTAT_Type;
		PROTSTAT_TYPE			PROTSTAT_Type;
		WWDSTAT_TYPE			WWDSTAT_Type;
		FWDSTAT0_TYPE			FWDSTAT0_Type;
		FWDSTAT1_TYPE			FWDSTAT1_Type;
	}Status_only_read;

	struct ABIST
	{
		ABIST_CTRL0_TYPE		ABIST_CTRL0_Type;
		ABIST_CTRL1_TYPE		ABIST_CTRL1_Type;
		ABIST_SELECT0_TYPE		ABIST_SELECT0_Type;
		ABIST_SELECT1_TYPE		ABIST_SELECT1_Type;
		ABIST_SELECT2_TYPE		ABIST_SELECT2_Type;
	}ABIST;


	GTM_TYPE					GTM_Type;

	struct BUCK
	{
		BCK_FREQ_CHANGE_TYPE	BCK_FREQ_CHANGE_Type;
		BCK_FRE_SPREAD_TYPE		BCK_FRE_SPREAD_Type;
		BCK_MAIN_CTRL_TYPE		BCK_MAIN_CTRL_Type;
	}BUCK;
}SFR;
extern SFR sfr;

#endif /* _TLF35584_A_H_ */
