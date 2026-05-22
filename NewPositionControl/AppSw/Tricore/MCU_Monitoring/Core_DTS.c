/*
 * Core_DTS.c
 * Function: The MCU temperature monitor has an error generating an SMU alarm
 *  Created on: 2023.11.17
 *      Author: zhaopinyong
 */

#include "Core_DTS.h"
#include "IfxCpu_Irq.h"

void IfxDts_DtsC_initModule(const IfxDts_Dts_Config *config)
{
/* wait for two measurements before enabling the limits */
    SCU_DTSCLIM.B.LOWER = 0;
    SCU_DTSCLIM.B.UPPER = 4095;

    /* change to the requested limits */
    SCU_DTSCLIM.B.LOWER = IfxDts_Dts_convertFromCelsius(config->lowerTemperatureLimit);
    SCU_DTSCLIM.B.UPPER = IfxDts_Dts_convertFromCelsius(config->upperTemperatureLimit);

    SCU_DTSCLIM.B.UOF = 1;
    SCU_DTSCLIM.B.INTEN = 1;
    SCU_DTSCLIM.B.EN = 1;
}

void DtsBasic_init(void)
{
      // Get the default configuration
    IfxDts_Dts_Config dtsConfig;
    IfxDts_Dts_initModuleConfig(&dtsConfig);

    /* Adapt the default configuration if required
     * 优先级设置成1会进trap，这里修改成10，原因未知
     */
    dtsConfig.isrPriority = IFX_INTPRIO_DTS;
    dtsConfig.isrTypeOfService = IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());
    dtsConfig.lowerTemperatureLimit = -35;  // SMU alarm if temperature value is below this Celsius value
    dtsConfig.upperTemperatureLimit = 46;  // SMU alarm if temperature value is above this Celsius value

    // Module initialisation
    IfxDts_Dts_initModule(&dtsConfig);

    dtsConfig.lowerTemperatureLimit = -35;
    dtsConfig.upperTemperatureLimit = 46;
    IfxDts_DtsC_initModule(&dtsConfig);

    MODULE_PMS.DTSLIM.B.UOF = 1;	/*   Send to SMU  */

}


/** \brief Demo run API
 *
 * This function is called from main, background loop
 */
void DtsGet_Value(TemperatureMCU* const TemperaMCU)
{
    /* convert result to Celsius */
    TemperaMCU->TemperaDTSSCelsius = IfxDts_Dts_convertToCelsius((uint16)MODULE_PMS.DTSSTAT.B.RESULT);
    TemperaMCU->TemperaDTSCCelsius = IfxDts_Dts_convertToCelsius((uint16)SCU_DTSCSTAT.B.RESULT);
}



