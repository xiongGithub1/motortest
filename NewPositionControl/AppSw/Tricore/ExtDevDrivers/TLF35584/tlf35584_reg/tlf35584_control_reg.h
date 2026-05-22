/*
 * tlf35584_control_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_CONTROL_REG_H_
#define _TLF35584_CONTROL_REG_H_

/*!
 * @brief  DEVCTRL Register macros.  					0x15
 */
typedef enum{
	TLF_QT2_DIS					= 0x0,
	TLF_QT2_ENA					= 0x80,
}tlf_qt2_t;

typedef enum{
	TLF_QT1_DIS					= 0x0,
	TLF_QT1_ENA					= 0x40,
}tlf_qt1_t;

typedef enum{
	TLF_COMEN_DIS				= 0x0,
	TLF_COMEN_ENA				= 0x20,
}tlf_comen_t;

typedef enum{
	TLF_VREFEN_DIS				= 0x0,
	TLF_VREFEN_ENA				= 0x8,
}tlf_vrefen_t;

typedef enum{
	TLF_STATE_TRANS_NONE					= 0x0,
	TLF_STATE_TRANS_INT						= 0x1,
	TLF_STATE_TRANS_NORMAL					= 0x2,
	TLF_STATE_TRANS_SLEEP					= 0x3,
	TLF_STATE_TRANS_STANDBY					= 0x4,
	TLF_STATE_TRANS_WAKE					= 0x5,
}tlf_state_reans_t;


/*!
 * @brief  DEVCTRLN Register macros.  					0x16
 */
typedef enum{
	TLF_QT2_DIS_INVERTED	= 0x80,
	TLF_QT2_ENA_INVERTED	= 0x0,
}tlf_qt2_inverted_t;

typedef enum{
	TLF_QT1_DIS_INVERTED	= 0x40,
	TLF_QT1_ENA_INVERTED	= 0x0,
}tlf_qt1_invertedn_t;

typedef enum{
	TLF_COMEN_DIS_INVERTED	= 0x20,
	TLF_COMEN_ENA_INVERTED	= 0x0,
}tlf_comen_inverted_t;

typedef enum{
	TLF_VREFEN_DIS_INVERTED	= 0x8,
	TLF_VREFEN_ENA_INVERTED	= 0x0,
}tlf_vrefen_inverted_t;

typedef enum{
	TLF_STATE_TRANS_NONE_INVERTED			= 0x7,
	TLF_STATE_TRANS_INT_INVERTED			= 0x6,
	TLF_STATE_TRANS_NORMAL_INVERTED			= 0x5,
	TLF_STATE_TRANS_SLEEP_INVERTED			= 0x4,
	TLF_STATE_TRANS_STANDBY_INVERTED		= 0x3,
	TLF_STATE_TRANS_WAKE_INVERTED			= 0x2,
}tlf_statereq_inverted_t;


#endif /* _TLF35584_CONTROL_REG_H_ */
