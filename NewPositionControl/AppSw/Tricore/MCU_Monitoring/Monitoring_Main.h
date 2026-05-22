/*
 * MonitoringMain.h
 *
 *  Created on: 2023.11.19
 *      Author: zhaopinyong
 */

#ifndef MONITORINGMAIN_H_
#define MONITORINGMAIN_H_

typedef struct
{
    float32    TemperaDTSCCelsius;
    float32    TemperaDTSSCelsius;
}TemperatureMCU;

typedef struct
{
	TemperatureMCU      TemperaMCU;				/**< \brief MCU Temperature object */

}MonitorParam;


extern MonitorParam		MoParam;				/**< \brief all Monitor Parameter object */

extern void MoniHardware_init(void);



#endif /* MONITORINGMAIN_H_ */
