/*
 * tlf35584_watchdog_com_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_WATCHDOG_COM_REG_H_
#define _TLF35584_WATCHDOG_COM_REG_H_

/*!
 * @brief  WWDSCMD Register macros.  						0x17
 */
typedef enum{
	TLF_W_WD_SPI_TRI_COMMAND				= 0x0,
}tlf_trig_status_t;

/*!
 * @brief  FWDRSP Register macros.  						0x18
 */
typedef enum{
	TLF_F_WD_RESPONSE						= 0x0,
}tlf_fwdrsp_t;


/*!
 * @brief  FWDRSPSYNC Register macros.  					0x19
 */
typedef enum{
	TLF_F_WD_HEARBEAT_SYNC_RESPONSE			= 0x0,
}tlf_fwdrsps_t;


#endif /* _TLF35584_WATCHDOG_COM_REG_H_ */
