/*
 * tlf35584_protected_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_PROTECTED_REG_H_
#define _TLF35584_PROTECTED_REG_H_

/*!
 * @brief  PROTCFG Register macros.  					0x3
 */
typedef enum{
	TLF_PROTECTION_UNKOCK_KEY_1				= 0xAB,
	TLF_PROTECTION_UNKOCK_KEY_2				= 0xEF,
	TLF_PROTECTION_UNKOCK_KEY_3				= 0x56,
	TLF_PROTECTION_UNKOCK_KEY_4				= 0x12,
	TLF_PROTECTION_KOCK_KEY_1				= 0xDF,
	TLF_PROTECTION_KOCK_KEY_2				= 0x34,
	TLF_PROTECTION_KOCK_KEY_3				= 0xBE,
	TLF_PROTECTION_KOCK_KEY_4				= 0xCA,
}tlf_key_t;

/*!
 * @brief  SYSPCFG0 Register macros.  					0x4
 */
typedef enum{
	TLF_REQUEST_STD_QST_DIS					= 0x0,
	TLF_REQUEST_STD_QST_ENA					= 0x1,

}tlf_stbyen_t;

/*!
 * @brief  SYSPCFG1 Register macros.  					0x5
 */
typedef enum{
	TLF_REQUEST_SAFE_STATE_D2_DELAY_NO		= 0x0,
	TLF_REQUEST_SAFE_STATE_D2_DELAY_10MS	= 0x20,
	TLF_REQUEST_SAFE_STATE_D2_DELAY_50MS	= 0x40,
	TLF_REQUEST_SAFE_STATE_D2_DELAY_100MS	= 0x60,
	TLF_REQUEST_SAFE_STATE_D2_DELAY_250MS	= 0x80,
}tlf_ss2del_t;

typedef enum{
	TLF_ERR_PIN_MONITOR_DIS_SLEEP			= 0x0,
	TLF_ERR_PIN_MONITOR_ENA_SLEEP			= 0x10,
}tlf_errslpen_t;

typedef enum{
	TLF_ERR_PIN_MONITOR_DIS					= 0x0,
	TLF_ERR_PIN_MONITOR_ENA					= 0x8,
}tlf_erren_t;

typedef enum{
	TLF_ERR_PIN_MONITOR_RECOVERY_DIS		= 0x0,
	TLF_ERR_PIN_MONITOR_RECOVERY_ENA		= 0x4,
}tlf_errrecen_t;

typedef enum{
	TLF_ERR_PIN_MONITOR_RECOVERY_1MS		= 0x0,
	TLF_ERR_PIN_MONITOR_RECOVERY_2MS5		= 0x1,
	TLF_ERR_PIN_MONITOR_RECOVERY_5MS		= 0x2,
	TLF_ERR_PIN_MONITOR_RECOVERY_10MS		= 0x3,
}tlf_errrec_t;

/*!
 * @brief  WDCFG0 Register macros.  					0x6
 */
typedef enum{
	TLF_REQUEST_W_WD_ERR_THR_1				= 0x10,
	TLF_REQUEST_W_WD_ERR_THR_2				= 0x20,
	TLF_REQUEST_W_WD_ERR_THR_3				= 0x30,
	TLF_REQUEST_W_WD_ERR_THR_4				= 0x40,
	TLF_REQUEST_W_WD_ERR_THR_5				= 0x50,
	TLF_REQUEST_W_WD_ERR_THR_6				= 0x60,
	TLF_REQUEST_W_WD_ERR_THR_7				= 0x70,
	TLF_REQUEST_W_WD_ERR_THR_8				= 0x80,
	TLF_REQUEST_W_WD_ERR_THR_9				= 0x90,
}tlf_wwdethr_t;

typedef enum{
	TLF_REQUEST_W_WD_DIS					= 0x0,
	TLF_REQUEST_W_WD_ENA					= 0x8,
}tlf_wwden_t;

typedef enum{
	TLF_REQUEST_F_WD_DIS					= 0x0,
	TLF_REQUEST_F_WD_ENA					= 0x4,
}tlf_fwden_t;

typedef enum{
	TLF_REQUEST_WWD_TRI_EXT					= 0x0,
	TLF_REQUEST_WWD_TRI_SPI					= 0x2,
}tlf_wwdtsel_t;

typedef enum{
	TLF_REQUEST_WD_CYCLE_0MS1				= 0x0,
	TLF_REQUEST_WD_CYCLE_1MS				= 0x1,
}tlf_wdcyc_t;

/*!
 * @brief  WDCFG1 Register macros.  					0x7
 */
typedef enum{
	TLF_REQUEST_WD_IN_SLEEP_DIS				= 0x0,
	TLF_REQUEST_WD_IN_SLEEP_ENA				= 0x10,
}tlf_wdslpen_t;

typedef enum{
	TLF_REQUEST_F_WD_ERR_THR_1				= 0x1,
	TLF_REQUEST_F_WD_ERR_THR_2				= 0x2,
	TLF_REQUEST_F_WD_ERR_THR_3				= 0x3,
	TLF_REQUEST_F_WD_ERR_THR_4				= 0x4,
	TLF_REQUEST_F_WD_ERR_THR_5				= 0x5,
	TLF_REQUEST_F_WD_ERR_THR_6				= 0x6,
	TLF_REQUEST_F_WD_ERR_THR_7				= 0x7,
	TLF_REQUEST_F_WD_ERR_THR_8				= 0x8,
	TLF_REQUEST_F_WD_ERR_THR_9				= 0x9,
}tlf_fwdethr_t;


/*!
 * @brief  FWDCFG Register macros.  					0x8
 */
typedef enum{
	TLF_REQUEST_F_WD_PERIOD_50				= 0x0,
}tlf_wdhbtp_t;

/*!
 * @brief  WWDCFG0 Register macros.  					0x9
 */
typedef enum{
	TLF_REQUEST_W_WD_CW_50					= 0x0,
}tlf_cw_t;


/*!
 * @brief  WWDCFG1 Register macros.  					0xA
 */
typedef enum{
	TLF_REQUEST_W_WD_OW_50					= 0x0,
}tlf_ow_t;





#endif /* _TLF35584_PROTECTED_REG_H_ */
