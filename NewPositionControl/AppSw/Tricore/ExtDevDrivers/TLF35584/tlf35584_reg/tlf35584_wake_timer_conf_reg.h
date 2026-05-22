/*
 * tlf35584_wake_timer_conf_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_WAKE_TIMER_CONF_REG_H_
#define _TLF35584_WAKE_TIMER_CONF_REG_H_


/*!
 * @brief  WKTIMCFG0 Register macros.  					0x12
 */
typedef enum{
	TLF_WKAE_T_LOWER_BIT				= 0x0,

}tlf_timvall_t;

/*!
 * @brief  WKTIMCFG1 Register macros.  					0x13
 */
typedef enum{
	TLF_WKAE_T_MIDDLE_BIT				= 0x0,

}tlf_timvalm_t;

/*!
 * @brief  WKTIMCFG2 Register macros.  					0x14
 */
typedef enum{
	TLF_WKAE_T_HIGHER_BIT				= 0x0,

}tlf_timvalh_t;




#endif /* _TLF35584_WAKE_TIMER_CONF_REG_H_ */
