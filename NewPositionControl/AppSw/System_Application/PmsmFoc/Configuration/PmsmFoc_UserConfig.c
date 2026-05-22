/*
 * PmsmFoc_UserConfig.c
 *
 *  Created on: 2023骞�鏈�鏃�
 *      Author: zhaopinyong
 */

#include "PmsmFoc_UserConfig.h"


const IfxGtm_Tom_ToutMapP       ccx[]   = {        //涓婃ˉ鐨勫紩鑴氶厤缃�
        &IfxGtm_TOM0_4_TOUT0_P02_0_OUT,
        &IfxGtm_TOM0_5_TOUT2_P02_2_OUT,
        &IfxGtm_TOM0_6_TOUT4_P02_4_OUT
};
const IfxGtm_Tom_ToutMapP       coutx[] = {        //涓嬫ˉ鐨勫紩鑴氶厤缃�
        &IfxGtm_TOM0_4N_TOUT1_P02_1_OUT,
        &IfxGtm_TOM0_5N_TOUT3_P02_3_OUT,
        &IfxGtm_TOM0_6N_TOUT5_P02_5_OUT
};



/*         TLE9180 IHx inverter for input
 *         example: IHx input high, Affected FET off
 *  The upper bridge in the picture below has been reversed
 *  MOS tube up and down bridge waveform, and ADC trigger waveform
 *
 *                       |
 *                       |_______________ ADC trigger channel
 *                       |
 *          _____________|
 *                       |ADC Trigger Pointer
 *                       |
 *           _____       |       ________  up bridge
 *                |      |      |
 *                |______|______|
 *                       |
 *                _______|_______
 *               |       |       |
 *          _____|       |       |________ down bridge
 *                       |
 *
 *
 */
const IfxGtm_Atom_ToutMapP       ccx_Atom[]   = {
        &IfxGtm_ATOM0_1_TOUT1_P02_1_OUT,
        &IfxGtm_ATOM0_2_TOUT2_P02_2_OUT,
        &IfxGtm_ATOM0_3_TOUT3_P02_3_OUT
};
const IfxGtm_Atom_ToutMapP       coutx_Atom[] = {
        &IfxGtm_ATOM0_1N_TOUT4_P02_4_OUT,
        &IfxGtm_ATOM0_2N_TOUT5_P02_5_OUT,
        &IfxGtm_ATOM0_3N_TOUT6_P02_6_OUT
};

const IfxGtm_Atom_ToutMapP      tle5012_trig[1] = {		//base tom channel
		&IfxGtm_ATOM0_0_TOUT0_P02_0_OUT
};

const IfxGtm_Atom_ToutMapP      adc_trig[1] = {			//adc trigger tom channel
		&IfxGtm_ATOM0_7_TOUT7_P02_7_OUT
};

const IfxGtm_Atom_ToutMapP      asc_trig[1] = {			//asc trigger tom channel
		&IfxGtm_ATOM0_6_TOUT16_P00_7_OUT
};




