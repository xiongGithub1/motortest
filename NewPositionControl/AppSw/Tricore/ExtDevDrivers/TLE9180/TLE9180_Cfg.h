/*
 * TLE9180_Cfg.h
 *
 *  Created on: 2023Äê6ÔÂ29ÈÕ
 *      Author: Administrator
 */

#ifndef TLE9180_CFG_H_
#define TLE9180_CFG_H_

/*!
 * @brief  Op_gain_1 Register macros.		0x20
 */
typedef enum{
	op1_gain1_15_71 				= 0,
	op1_gain1_19_56					= 1<<12,
	op1_gain1_23_35					= 2<<12,
	op1_gain1_26_90					= 3<<12,
	op1_gain1_30_81					= 4<<12,
	op1_gain1_34_45					= 5<<12,
	op1_gain1_38_13					= 6<<12,
	op1_gain1_83_19					= 7<<12,
}sbc_Op1_gain_1_t;

typedef enum{
	op2_gain1_15_71 				= 0,
	op2_gain1_19_56					= 1<<8,
	op2_gain1_23_35					= 2<<8,
	op2_gain1_26_90					= 3<<8,
	op2_gain1_30_81					= 4<<8,
	op2_gain1_34_45					= 5<<8,
	op2_gain1_38_13					= 6<<8,
	op2_gain1_83_19					= 7<<8,
}sbc_Op2_gain_1_t;


/*!
 * @brief  Op_gain_2 Register macros.		0x21
 */
typedef enum{
	op1_gain2_15_71 				= 0,
	op1_gain2_19_56					= 1<<12,
	op1_gain2_23_35					= 2<<12,
	op1_gain2_26_90					= 3<<12,
	op1_gain2_30_81					= 4<<12,
	op1_gain2_34_45					= 5<<12,
	op1_gain2_38_13					= 6<<12,
	op1_gain2_83_19					= 7<<12,
}sbc_Op1_gain_2_t;

typedef enum{
	op2_gain2_15_71 				= 0,
	op2_gain2_19_56					= 1<<8,
	op2_gain2_23_35					= 2<<8,
	op2_gain2_26_90					= 3<<8,
	op2_gain2_30_81					= 4<<8,
	op2_gain2_34_45					= 5<<8,
	op2_gain2_38_13					= 6<<8,
	op2_gain2_83_19					= 7<<8,
}sbc_Op2_gain_2_t;

/*!
 * @brief  Op_gain_3 Register macros.		0x22
 */
typedef enum{
	op3_gain2_15_71 				= 0,
	op3_gain2_19_56					= 1<<12,
	op3_gain2_23_35					= 2<<12,
	op3_gain2_26_90					= 3<<12,
	op3_gain2_30_81					= 4<<12,
	op3_gain2_34_45					= 5<<12,
	op3_gain2_38_13					= 6<<12,
	op3_gain2_83_19					= 7<<12,
}sbc_Op3_gain_2_t;

typedef enum{
	op3_gain1_15_71 				= 0,
	op3_gain1_19_56					= 1<<8,
	op3_gain1_23_35					= 2<<8,
	op3_gain1_26_90					= 3<<8,
	op3_gain1_30_81					= 4<<8,
	op3_gain1_34_45					= 5<<8,
	op3_gain1_38_13					= 6<<8,
	op3_gain1_83_19					= 7<<8,
}sbc_Op3_gain_1_t;

/*!
 * @brief  Op_0cl Register macros.		0x23
 */
typedef enum{
	zcl_0_5v		 				= 0,
	zcl_1_65v						= 1<<14,
	zcl_2_5v						= 2<<14,
	zcl_Reserved					= 3<<14,
}sbc_zcl_t;

typedef enum{
	ofs_default		 				= 0x1f<<8,
}sbc_ofs_t;

/*!
 * @brief  Misc_ctr Register macros.		0x2C
 */
typedef enum{
	opX_gain2_active 				= 0x1<<7,
	opX_gain1_active 				= 0x0,
}sh_op_gain_t;



/*!
 * @brief  Sel_st_1 Register macros.		0x35
 */
typedef enum{
	st_uv_vcc		 				= 1<<15,
	st_scd_hs						= 1<<14,
	st_scd_ls						= 1<<13,
	st_uv_cb						= 1<<12,
	st_hs							= 1<<10,
	st_ls							= 1<<9,
}Sel_st_1;

/*!
 * @brief  Sel_st_2 Register macros.		0x36
 */
typedef enum{
	en_op3_gt2							= 1<<14,
	en_op3_gt1							= 1<<13,
	en_op2_gt2							= 1<<12,
	en_op2_gt1							= 1<<11,
	en_op1_gt2							= 1<<10,
	en_op1_gt1							= 1<<9,
	en_vreg_op							= 1<<8,
}Sel_st_2;

#endif /* TLE9180_CFG_H_ */
