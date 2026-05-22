/*
 * tlf35584_abist_control_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_ABIST_CONTROL_REG_H_
#define _TLF35584_ABIST_CONTROL_REG_H_

/*!
 * @brief  ABIST_CTRL0 Register macros.  					0x2C
 */
typedef enum{
	TLF_ABIST_SAFE_STATE_PATH		= 0x0,
	TLF_ABIST_INTERRPUT_PATH		= 0x8,
}tlf_abist_int_t;

typedef enum{
	TLF_ABIST_PREDEFINED_SEQUENCE	= 0x0,
	TLF_ABIST_SINGLE_COMPARATOR_TEST= 0x4,
}tlf_abist_single_t;

typedef enum{
	TLF_ABIST_COMPARATOR_PATH_ONLY	= 0x0,
	TLF_ABIST_COM_AND_CORR_PATH		= 0x2,
}tlf_abist_path_t;

typedef enum{
	TLF_ABIST_OP_DONE				= 0x0,
	TLF_ABIST_OP_START				= 0x1,
}tlf_abist_start_t;

/*!
* @brief  ABIST_CTRL1 Register macros.  					0x2D
*/
typedef enum{
	TLF_ABIST_CLOCK_CHECK_DIS		= 0x0,
	TLF_ABIST_CLOCK_CHECK_ENA		= 0x2,
}tlf_abist_clk_en_t;

typedef enum{
	TLF_ABIST_OV_TRIG_DIS			= 0x0,
	TLF_ABIST_OV_TRIG_ENA			= 0x1,
}tlf_abist_ov_trig_t;

/*!
* @brief  ABIST_SELECT0 Register macros.  					0x2E
*/
typedef enum{
	TLF_ABIST_TRK2OV_NOT_SELECTED	= 0x0,
	TLF_ABIST_TRK2OV_SELECTED		= 0x80,
}tlf_abist_trk2ov_t;

typedef enum{
	TLF_ABIST_TRK1OV_NOT_SELECTED	= 0x0,
	TLF_ABIST_TRK1OV_SELECTED		= 0x40,
}tlf_abist_trk1ov_t;

typedef enum{
	TLF_ABIST_VREFOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_VREFOV_SELECTED		= 0x20,
}tlf_abist_vrefov_t;

typedef enum{
	TLF_ABIST_COMOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_COMOV_SELECTED		= 0x10,
}tlf_abist_comov_t;

typedef enum{
	TLF_ABIST_VCOREOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_VCOREOV_SELECTED		= 0x8,
}tlf_abist_vcoreov_t;

typedef enum{
	TLF_ABIST_STBYOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_STBYOV_SELECTED		= 0x4,
}tlf_abist_stbyov_t;

typedef enum{
	TLF_ABIST_UCOV_NOT_SELECTED		= 0x0,
	TLF_ABIST_UCOV_SELECTED			= 0x2,
}tlf_abist_ucov_t;

typedef enum{
	TLF_ABIST_PREGOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_PREGOV_SELECTED		= 0x1,
}tlf_abist_pregov_t;

/*!
* @brief  ABIST_SELECT1 Register macros.  					0x2F
*/
typedef enum{
	TLF_ABIST_TRK2UV_NOT_SELECTED	= 0x0,
	TLF_ABIST_TRK2UV_SELECTED		= 0x80,
}tlf_abist_trk2uv_t;

typedef enum{
	TLF_ABIST_TRK1UV_NOT_SELECTED	= 0x0,
	TLF_ABIST_TRK1UV_SELECTED		= 0x40,
}tlf_abist_trk1uv_t;

typedef enum{
	TLF_ABIST_VREFUV_NOT_SELECTED	= 0x0,
	TLF_ABIST_VREFUV_SELECTED		= 0x20,
}tlf_abist_vrefuv_t;

typedef enum{
	TLF_ABIST_COMUV_NOT_SELECTED	= 0x0,
	TLF_ABIST_COMUV_SELECTED		= 0x10,
}tlf_abist_comuv_t;

typedef enum{
	TLF_ABIST_VCOREUV_NOT_SELECTED	= 0x0,
	TLF_ABIST_VCOREUV_SELECTED		= 0x8,
}tlf_abist_vcoreuv_t;

typedef enum{
	TLF_ABIST_STBYUV_NOT_SELECTED	= 0x0,
	TLF_ABIST_STBYUV_SELECTED		= 0x4,
}tlf_abist_stbyuv_t;

typedef enum{
	TLF_ABIST_UCUV_NOT_SELECTED		= 0x0,
	TLF_ABIST_UCUV_SELECTED			= 0x2,
}tlf_abist_ucuv_t;

typedef enum{
	TLF_ABIST_PREGUV_NOT_SELECTED	= 0x0,
	TLF_ABIST_PREGUV_SELECTED		= 0x1,
}tlf_abist_preguv_t;

/*!
* @brief  ABIST_SELECT2 Register macros.  					0x30
*/
typedef enum{
	TLF_ABIST_BIASHI_NOT_SELECTED	= 0x0,
	TLF_ABIST_BIASHI_SELECTED		= 0x80,
}tlf_abist_biashi_t;

typedef enum{
	TLF_ABIST_BIASLOW_NOT_SELECTED	= 0x0,
	TLF_ABIST_BIASLOW_SELECTED		= 0x40,
}tlf_abist_biaslow_t;

typedef enum{
	TLF_ABIST_BG12OV_NOT_SELECTED	= 0x0,
	TLF_ABIST_BG12OV_SELECTED		= 0x20,
}tlf_abist_bg12ov_t;

typedef enum{
	TLF_ABIST_BG12UV_NOT_SELECTED	= 0x0,
	TLF_ABIST_BG12UV_SELECTED		= 0x10,
}tlf_abist_bg12uv_t;

typedef enum{
	TLF_ABIST_INTOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_INTOV_SELECTED		= 0x4,
}tlf_abist_intov_t;

typedef enum{
	TLF_ABIST_VBATOV_NOT_SELECTED	= 0x0,
	TLF_ABIST_VBATOV_SELECTED		= 0x1,
}tlf_abist_vbatov_t;

#endif /* _TLF35584_ABIST_CONTROL_REG_H_ */
