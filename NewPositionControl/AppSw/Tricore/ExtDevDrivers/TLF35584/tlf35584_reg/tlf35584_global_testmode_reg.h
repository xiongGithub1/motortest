/*
 * tlf35584_global_testmode_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_GLOBAL_TESTMODE_REG_H_
#define _TLF35584_GLOBAL_TESTMODE_REG_H_

/*!
* @brief  GTM Register macros.  					0x3F
*/
typedef enum{
	TLF_DEVICE_IN_TEST_MODE_INVERTED	= 0x0,
	TLF_DEVICE_IN_NORMAL_MODE_INVERTED	= 0x2,
}tlf_gtm_ntm_t;

typedef enum{
	TLF_DEVICE_IN_NORMAL_MODE			= 0x0,
	TLF_DEVICE_IN_TEST_MODE				= 0x1,
}tlf_gtm_in_t;


#endif /*_TLF35584_GLOBAL_TESTMODE_REG_H_ */
