/*
 * tlf35584_buck_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_BUCK_REG_H_
#define _TLF35584_BUCK_REG_H_

/*!
 * @brief  BCK_FREQ_CHANGE Register macros.  						0x31
 */
typedef enum{
	TLF_BUCK_FRE_MINUS_4_5			= 0x7,
	TLF_BUCK_FRE_MINUS_3_0			= 0x6,
	TLF_BUCK_FRE_MINUS_1_5			= 0x5,
	TLF_BUCK_FRE_POSITIVE_4_5		= 0x3,
	TLF_BUCK_FRE_POSITIVE_3_0		= 0x2,
	TLF_BUCK_FRE_POSITIVE_1_5		= 0x1,
}tlf_bck_freq_sel_t;


/*!
 * @brief  BCK_FRE_SPREAD Register macros.  						0x32
 */
typedef enum{
	TLF_BUCK_SPREAD_SPEC_0			= 0x0,
	TLF_BUCK_SPREAD_SPEC_1			= 0x2B,
	TLF_BUCK_SPREAD_SPEC_2			= 0x55,
	TLF_BUCK_SPREAD_SPEC_3			= 0x80,
	TLF_BUCK_SPREAD_SPEC_4			= 0xAA,
	TLF_BUCK_SPREAD_SPEC_5			= 0xD5,
	TLF_BUCK_SPREAD_SPEC_6			= 0xFF,
}tlf_bck_fre_thr_t;

/*!
 * @brief  BCK_MAIN_CTRL Register macros.  							0x33
 */
typedef enum{
	TLF_BUCK_UPDATE_DONE			= 0x0,
	TLF_BUCK_UPDATE_ONGOING			= 0x80,
}tlf_bck_busy_t;

typedef enum{
	TLF_BUCK_NO_UPDATE				= 0x0,
	TLF_BUCK_LOAD_NEW_PARAMETERS	= 0x40,
}tlf_bck_data_valid_t;

#endif /* _TLF35584_BUCK_REG_H_ */
