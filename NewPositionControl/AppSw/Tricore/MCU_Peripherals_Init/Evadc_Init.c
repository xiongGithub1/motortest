/*
 * Evadc_Init.c
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */
#include "Evadc_Init.h"
#include "Evadc_InitCurSenseLsTriShutMon.h"
#include "Evadc_InitFPT183TriMon.h"
#include "Evadc_InitTempBatteryTriMon.h"
#include "PmsmFoc_Functions.h"

Adc_Evadc adcEvadc;


/******************************************************************************/
/*-------------------------Inline Function Prototypes-------------------------*/
/******************************************************************************/
IFX_INLINE void PmsmFoc_Evadc_initGroup0(void);
IFX_INLINE void PmsmFoc_Evadc_initGroup1(void);
IFX_INLINE void PmsmFoc_Evadc_initGroup2(void);
IFX_INLINE void PmsmFoc_Evadc_initGroup3(void);
IFX_INLINE void PmsmFoc_Evadc_initGroup8(void);
IFX_INLINE void PmsmFoc_Evadc_initGroups(void);

/******************************************************************************/
/*----------------------Inline Function Implementations-----------------------*/
/******************************************************************************/

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initModule(void)
{
    /* create configuration */
    IfxEvadc_Adc_Config adcConfig;
    IfxEvadc_Adc_initModuleConfig(&adcConfig, &MODULE_EVADC);
    /* initialize module */
    IfxEvadc_Adc_initModule(&adcEvadc.evadc, &adcConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup0(void)
{
    /* create group configuration*/
    IfxEvadc_Adc_GroupConfig adcGroupConfig;
    IfxEvadc_Adc_initGroupConfig(&adcGroupConfig, &adcEvadc.evadc);

    adcGroupConfig.groupId= IfxEvadc_GroupId_0;
    adcGroupConfig.master= IfxEvadc_GroupId_0;

    PmsmFoc_Evadc_initGroup0Queue0(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup0Queue1(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup0Queue2(&adcGroupConfig);

    adcGroupConfig.startupCalibration= TRUE;

    IfxEvadc_Adc_initGroup(&adcEvadc.adcGroup0, &adcGroupConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup1(void)
{
    /* create group configuration*/
    IfxEvadc_Adc_GroupConfig adcGroupConfig;
    IfxEvadc_Adc_initGroupConfig(&adcGroupConfig, &adcEvadc.evadc);

    adcGroupConfig.groupId= IfxEvadc_GroupId_1;
    adcGroupConfig.master= IfxEvadc_GroupId_1;

    PmsmFoc_Evadc_initGroup1Queue0(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup1Queue1(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup1Queue2(&adcGroupConfig);

    adcGroupConfig.startupCalibration= TRUE;

    IfxEvadc_Adc_initGroup(&adcEvadc.adcGroup1, &adcGroupConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup2(void)
{
    /* create group configuration*/
    IfxEvadc_Adc_GroupConfig adcGroupConfig;
    IfxEvadc_Adc_initGroupConfig(&adcGroupConfig, &adcEvadc.evadc);

    adcGroupConfig.groupId= IfxEvadc_GroupId_2;
    adcGroupConfig.master= IfxEvadc_GroupId_2;

    PmsmFoc_Evadc_initGroup2Queue0(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup2Queue1(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup2Queue2(&adcGroupConfig);

    adcGroupConfig.startupCalibration= TRUE;

    IfxEvadc_Adc_initGroup(&adcEvadc.adcGroup2, &adcGroupConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup3(void)
{
    /* create group configuration*/
    IfxEvadc_Adc_GroupConfig adcGroupConfig;
    IfxEvadc_Adc_initGroupConfig(&adcGroupConfig, &adcEvadc.evadc);

    adcGroupConfig.groupId= IfxEvadc_GroupId_3;
    adcGroupConfig.master= IfxEvadc_GroupId_3;

    PmsmFoc_Evadc_initGroup3Queue0(&adcGroupConfig);
    PmsmFoc_Evadc_initGroup3Queue1(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup3Queue2(&adcGroupConfig);
    adcGroupConfig.startupCalibration= TRUE;

    IfxEvadc_Adc_initGroup(&adcEvadc.adcGroup3, &adcGroupConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroup8(void)
{
    /* create group configuration*/
    IfxEvadc_Adc_GroupConfig adcGroupConfig;
    IfxEvadc_Adc_initGroupConfig(&adcGroupConfig, &adcEvadc.evadc);

    adcGroupConfig.groupId= IfxEvadc_GroupId_8;
    adcGroupConfig.master= IfxEvadc_GroupId_8;

    PmsmFoc_Evadc_initGroup8Queue0(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup8Queue1(&adcGroupConfig);
//    PmsmFoc_Evadc_initGroup8Queue2(&adcGroupConfig);

    adcGroupConfig.startupCalibration= TRUE;

    IfxEvadc_Adc_initGroup(&adcEvadc.adcGroup8, &adcGroupConfig);
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
IFX_INLINE void PmsmFoc_Evadc_initGroups(void)
{
    PmsmFoc_Evadc_initGroup0();
    PmsmFoc_Evadc_initGroup1();
    PmsmFoc_Evadc_initGroup2();
    PmsmFoc_Evadc_initGroup3();
    PmsmFoc_Evadc_initGroup8();
}

/*
 ** ============================================================================
 ** @Function    锛�
 ** @Description 锛�
 ** @Parameters  锛�
 ** @Returns     锛�
 ** @Date        锛�
 ** ============================================================================
 */
void PmsmFoc_EvadcInitEvadc(MotorControl* const motorCtrl)
{
    PmsmFoc_Evadc_initModule();
    PmsmFoc_Evadc_initGroups();

    PmsmFoc_Evadc_initCurrentSenseChannels(motorCtrl);
    PmsmFoc_Evadc_initFPT183Channels(motorCtrl);
    PmsmFoc_Evadc_initTempBatteryChannels(motorCtrl);

}

