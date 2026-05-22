/*
 * @Author: qinXiong
 * @Date: 2025-09-05 09:46:39
 * @LastEditors: Qxiong&&2307975018@qq.com
 * @LastEditTime: 2026-05-20 13:54:17
 * @Description: 
 */
/*
 * display.h
 *
 *  Created on: 2023ùù7ùù28ùù
 *      Author: zhaopinyong
 */

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "Ifx_Types.h"

#define Q2  		4
#define Q3  		8
#define Q4  		16
#define Q6  		64
#define Q8  		256
#define Q10  		1024
#define Q12  		4096
#define Q13  		8192
#define Q14  		16384
#define Q15  		32768
#define Q16  		65536
#define Q26  		67108864
#define Q28  		268435456

IFX_EXTERN void CANFD_send_ID102(void);
IFX_EXTERN void CANFD_send_ID103(void);
IFX_EXTERN void UART_send_matlab(void);

#endif /* DISPLAY_H_ */
