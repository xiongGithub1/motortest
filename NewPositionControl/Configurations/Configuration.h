/*
 * Configuration.h
 *
 *  Created on: 2023骞�鏈�3鏃�
 *      Author: zhaopinyong
 */

#ifndef CONFIGURATION_H_
#define CONFIGURATION_H_

#include "IfxQspi_regdef.h"
#include "IfxQspi_PinMap.h"
#include "Qspi_Init.h"
#include "IfxPort_reg.h"


typedef uint8 Std_ReturnType;


#define LED1                        	&MODULE_P33, 0
#define LED2                       	 	&MODULE_P33, 1

/*   usart   */
#define UART_PIN_RX             		IfxAsclin0_RXB_P15_3_IN     /* UART receive port pin   */
#define UART_PIN_TX             		IfxAsclin0_TX_P15_2_OUT     /* UART transmit port pin  */

#define tpic7218_nRST               	&MODULE_P33, 5


#define RDC_SIN_N   					IfxEdsadc_DS1NA_P40_7_IN
#define RDC_SIN_P   					IfxEdsadc_DS1PA_P40_6_IN
#define RDC_COS_N   					IfxEdsadc_DS0NA_AN3_IN
#define RDC_COS_P   					IfxEdsadc_DS0PA_AN2_IN

/*   TPIC7218   */
#define TPIC7218_SPI                     spiMasterQspi0           /**< \brief SPI Configurations for TLE35584 Channel */

#define TPIC7218_SPI_CS_PIN              IfxQspi0_SLSO2_P20_13_OUT
#define TPIC7218_SPI_CS_PIN_1            IfxQspi0_SLSO9_P20_3_OUT
#define TPIC7218_SPI_CLOCK_PIN           IfxQspi0_SCLK_P20_11_OUT
#define TPIC7218_SPI_MOSI_PIN            IfxQspi0_MTSR_P20_14_OUT
#define TPIC7218_SPI_MISO_PIN            IfxQspi0_MRSTA_P20_12_IN
#define TPIC7218_HSMC1             &MODULE_P11,11
#define TPIC7218_HSMC2             &MODULE_P11,12
//#define TLF35584_ERR_PIN                IfxPort_P33_8
//#define TLF35584_SS1_PIN                IfxPort_P33_7
//#define TLF35584_SS2_PIN                IfxPort_P33_6
//#define TLF35584_WDI_PIN                IfxPort_P33_11

/*   TLF35584   */
#define TLF35584_SPI                     spiMasterQspi1           /**< \brief SPI Configurations for TLE35584 Channel */

#define TLF35584_SPI_CS_PIN              IfxQspi1_SLSO5_P11_2_OUT
#define TLF35584_SPI_CLOCK_PIN           IfxQspi1_SCLK_P11_6_OUT
#define TLF35584_SPI_MOSI_PIN            IfxQspi1_MTSR_P11_9_OUT
#define TLF35584_SPI_MISO_PIN            IfxQspi1_MRSTB_P11_3_IN

#define TLF35584_ERR_PIN                &MODULE_P33, 8
#define TLF35584_SS1_PIN                IfxPort_P33_7
#define TLF35584_SS2_PIN                IfxPort_P33_6
#define TLF35584_WDI_PIN                &MODULE_P33, 11


/*   TLE5012  */
//#define TLE5012_SPI                     spiMasterQspi2           /**< \brief SPI Configurations for TLE5012 Channel */

#define TLE5012_SPI_CS_PIN              IfxQspi2_SLSO2_P14_6_OUT //IfxQspi2_SLSO10_P33_2_OUT
#define TLE5012_SPI_CLOCK_PIN           IfxQspi2_SCLK_P15_6_OUT
#define TLE5012_SPI_MOSI_PIN            IfxQspi2_MTSR_P15_5_OUT
#define TLE5012_SPI_MISO_PIN            IfxQspi2_MRSTB_P15_7_IN

/*   TLE9180   */
//#define TLE9180_SPI                     spiMasterQspi3           /**< \brief SPI Configurations for TLE9180 Channel */

#define TLE9180_SPI_CS_PIN              IfxQspi3_SLSO12_P22_2_OUT
#define TLE9180_SPI_CLOCK_PIN           IfxQspi3_SCLK_P22_3_OUT
#define TLE9180_SPI_MOSI_PIN            IfxQspi3_MTSR_P22_0_OUT
#define TLE9180_SPI_MISO_PIN            IfxQspi3_MRSTD_P22_1_IN

#define TLE9180_ENABLE_PIN              IfxPort_P02_8
#define TLE9180_ERROR_PIN               IfxPort_P00_4
#define TLE9180_INHIBIT_PIN             IfxPort_P00_12
#define TLE9180_SAFEOFF_PIN             IfxPort_P00_2

/* TLE9252 CAN0_NODE0  */
#define TLE9252_RXD			            IfxCan_RXD00B_P20_7_IN
#define TLE9252_TXD			            IfxCan_TXD00_P20_8_OUT
#define TLE9252_NSTB					&MODULE_P20, 6
#define TLE9252_EN						&MODULE_P20, 9
#define TLE9252_NERR					&MODULE_P20, 10

/* TLE9251 CAN0_NODE1  */
#define TLE9251_RXD			            IfxCan_RXD01B_P14_1_IN
#define TLE9251_TXD			            IfxCan_TXD01_P14_0_OUT
#define TLE9251_STB						&MODULE_P15, 8

/* TIM INPUT */
#define HAL3930_IN						IfxGtm_TIM2_4_P00_5_IN
#define HAL3930_IN_Z					IfxGtm_TIM2_5_P00_6_IN
#define WHEEL_SPEED1					IfxGtm_TIM1_0_P21_2_IN
#define WHEEL_SPEED2					IfxGtm_TIM1_1_P21_3_IN
#define WHEEL_SPEED3					IfxGtm_TIM1_2_P21_4_IN
#define WHEEL_SPEED4					IfxGtm_TIM1_3_P21_5_IN
#define TLE9180PFB1						IfxGtm_TIM2_0_P00_0_IN
#define TLE9180PFB2						IfxGtm_TIM2_1_P00_1_IN
#define TLE9180PFB3						IfxGtm_TIM2_2_P00_3_IN

#endif /* CONFIGURATION_H_ */
