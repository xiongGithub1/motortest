/*
 * tlf35584_device_conf_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_DEVICE_CONF_REG_H_
#define _TLF35584_DEVICE_CONF_REG_H_

/*!
 * @brief  DEVCFG0 Register macros. 				0x0
 */
typedef enum{
	TLF_WAKE_T_DIS 						= 0,
	TLF_WAKE_T_ENA						= 0x80,
}tlf_wktimen_t;

typedef enum{
	TLF_WAKE_10US						= 0,
	TLF_WAKE_10MS						= 0x40,
}tlf_wktimcyc_t;

typedef enum{
	DELAY_LOW_100US						= 0x0,
	DELAY_LOW_200US						= 0x1,
	DELAY_LOW_300US						= 0x2,
	DELAY_LOW_400US						= 0x3,
	DELAY_LOW_500US						= 0x4,
	DELAY_LOW_600US						= 0x5,
	DELAY_LOW_700US						= 0x6,
	DELAY_LOW_800US						= 0x7,
	DELAY_LOW_900US						= 0x8,
	DELAY_LOW_1000US					= 0x9,
	DELAY_LOW_1100US					= 0xA,
	DELAY_LOW_1200US					= 0xB,
	DELAY_LOW_1300US					= 0xC,
	DELAY_LOW_1400US					= 0xD,
	DELAY_LOW_1500US					= 0xE,
	DELAY_LOW_1600US					= 0xF,
}tlf_trdel_t;



/*!
 * @brief  DEVCFG1 Register macros.  					0x1
 */
typedef enum{
	TLF_RESDEL_200US 					= 0x0,
	TLF_RESDEL_400US					= 0x1,
	TLF_RESDEL_800US 					= 0x2,
	TLF_RESDEL_1MS						= 0x3,
	TLF_RESDEL_2MS 						= 0x4,
	TLF_RESDEL_4MS						= 0x5,
	TLF_RESDEL_10MS 					= 0x6,
	TLF_RESDEL_15MS						= 0x7,
}tlf_resdel_t;

/*!
 * @brief  DEVCFG2 Register macros.  					0x2
 */
typedef enum{
	TLF_EXT_CORE_SUPPLY_DIS				= 0x0,
	TLF_EXT_CORE_SUPPLY_ENA				= 0x80,
}tlf_evcen_t;

typedef enum{
	TLF_STEP_UP_DIS						= 0x0,
	TLF_STEP_UP_ENA						= 0x40,
}tlf_stu_t;

typedef enum{
	TLF_STEP_UP_FRE_LOW					= 0x0,
	TLF_STEP_UP_FRE_HIGH				= 0x20,
}tlf_fre_t;

typedef enum{
	TLF_QUC_CURRENT_MON_DIS				= 0x0,
	TLF_QUC_CURRENT_MON_ENA				= 0x10,
}tlf_cmonen_t;

typedef enum{
	TLF_QUC_CURRENT_MON_THRESHOLD_10MA	= 0x0,
	TLF_QUC_CURRENT_MON_THRESHOLD_30MA	= 0x4,
	TLF_QUC_CURRENT_MON_THRESHOLD_60MA	= 0x8,
	TLF_QUC_CURRENT_MON_THRESHOLD_100MA	= 0xC,
}tlf_cthr_t;

typedef enum{
	TLF_EXT_SYNC_OUT_NO_PHASE			= 0x0,
	TLF_EXT_SYNC_OUT_180_PHASE			= 0x2,
}tlf_esynpha_t;

typedef enum{
	TLF_SWITCHMODE_DIS_SYNC_OUT			= 0x0,
	TLF_SWITCHMODE_ENA_SYNC_OUT			= 0x1,
}tlf_esynen_t;


#endif /* _TLF35584_DEVICE_CONF_REG_H_ */
