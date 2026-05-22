/*
 * Gtm_Init.h
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#ifndef GTM_INIT_H_
#define GTM_INIT_H_

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "Ifx_Types.h"
#include "PmsmFoc_Functions.h"

/** /brief
 *
 * /param inverter Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_Gtm_initGtm(void);
/** /brief
 *
 * /param inverter Reference to structure that contains instance data members
 * /return
 * /note
 * /see
 * /ingroup
 */
IFX_EXTERN void PmsmFoc_Gtm_initAtom(Ifx_GTM *gtm);

IFX_EXTERN void Gtm_Tom1_ch12_tpic7218_WDIN_initTimer(void);

IFX_INLINE void Atom_PWM_Set_Timer(uint32 *Period, uint32 *Duty)
{
	MODULE_GTM.ATOM[0].CH1.SR1.B.SR1	= Duty[0];
	MODULE_GTM.ATOM[0].CH2.SR1.B.SR1	= Duty[1];
	MODULE_GTM.ATOM[0].CH3.SR1.B.SR1	= Duty[2];

	MODULE_GTM.ATOM[0].CH1.SR0.B.SR0	= Period[0];
	MODULE_GTM.ATOM[0].CH2.SR0.B.SR0	= Period[1];
	MODULE_GTM.ATOM[0].CH3.SR0.B.SR0	= Period[2];
}

IFX_INLINE void PmsmFoc_Gtm_Basic_Timer(Ifx_GTM *gtm);
IFX_INLINE void PmsmFoc_Gtm_PwmOut(Ifx_GTM *gtm);
IFX_INLINE void Gtm_Dtm_init(Ifx_GTM *gtm);
IFX_INLINE void Gtm_Trigger_ADC(Ifx_GTM *gtm);

IFX_INLINE void PmsmFoc_Gtm_initTrigToEvadcVoltageSense_Atom(void)
{
    IfxGtm_Trig_toEVadc(&MODULE_GTM, IfxGtm_Trig_AdcGroup_0, IfxGtm_Trig_AdcTrig_0,
                        IfxGtm_Trig_AdcTrigSource_atom0,
                        IfxGtm_Trig_AdcTrigChannel_7); /* ADC G0 Triggered by GTM TOM0 CH7 */
    IfxGtm_Trig_toEVadc(&MODULE_GTM, IfxGtm_Trig_AdcGroup_2, IfxGtm_Trig_AdcTrig_0,
                        IfxGtm_Trig_AdcTrigSource_atom0,
                        IfxGtm_Trig_AdcTrigChannel_7); /* ADC G2 Triggered by GTM TOM0 CH7 */
    IfxGtm_Trig_toEVadc(&MODULE_GTM, IfxGtm_Trig_AdcGroup_3, IfxGtm_Trig_AdcTrig_0,
                        IfxGtm_Trig_AdcTrigSource_atom0,
                        IfxGtm_Trig_AdcTrigChannel_7); /* ADC G3 Triggered by GTM TOM0 CH7 */
}
/******************************************************************************/
/*-------------------------Inline Function Prototypes-------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------Inline Function Implementations------------------------*/
/******************************************************************************/


#endif /* GTM_INIT_H_ */
