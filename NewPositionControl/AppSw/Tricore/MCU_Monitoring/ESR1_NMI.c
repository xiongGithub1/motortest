/*
 * ESR1_NMI.c
 *
 *  Created on: 2023.11.24
 *      Author: zhaopinyong
 */

#include "IfxSrc.h"
#include "IfxCpu.h"



/* INT requests of TLF35584 are processed  */
void Esr1NmiInit(void)
{
	uint16 cpuWdtPw;
	uint16 safetyWdtPw;

	SCU_IOCR.B.PC1 = 0x02;  //Input pull-up device connected,Input is active and not inverted; Output is inactive
	// SCU:系统控制单元，IOCR:Input/Output Control Register 输入输出控制寄存器，输入上拉

	safetyWdtPw = IfxScuWdt_getSafetyWatchdogPassword();
	IfxScuWdt_clearSafetyEndinit(safetyWdtPw); 			/* clearing the endinit protection 清除初始化结束保护*/
	SCU_RSTCON.B.ESR1 = 0;								/* No reset is generated for a trigger of ESR1  */
	IfxScuWdt_setSafetyEndinit(safetyWdtPw);        	/* setting the endinit protection back on */

	SCU_TRAPCLR.B.ESR1T = 1;  //clear the trap status flag before the trap source is enabled

	cpuWdtPw = IfxScuWdt_getCpuWatchdogPassword();
	IfxScuWdt_clearCpuEndinit(cpuWdtPw);               	/* clearing the endinit protection */
	SCU_ESRCFG1.B.EDCON = 0x02;  					 	/* 0x01:rising edge;  0x2: falling edge; 0x03:rising OR falling edge */
	SCU_TRAPDIS0.B.CPU0ESR1T = 0;   				   	/* A trap request can be generated for ESR1 */
    IfxScuWdt_setCpuEndinit(cpuWdtPw);                 	/* setting the endinit protection back on */
}
