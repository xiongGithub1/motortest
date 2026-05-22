/*
 * PmsmFoc_Motor.h
 *
 *  Created on: 2023Äê6ÔÂ17ÈÕ
 *      Author: zhaopinyong
 */

#ifndef PMSMFOC_MOTOR_H_
#define PMSMFOC_MOTOR_H_

#include "Ifx_Types.h"

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
 typedef struct
{
    boolean	winding;		/**< \brief Winding type: 0 - Wye, 1 - Delta */
    boolean rotorSailency;  /**< \brief Rotor sailency: 0 - Round, 1 - Sailent */
	uint8 polePairs;		/**< \brief Number of pole pairs */
    float32 rs;				/**< \brief Stator resistance per phase in Ohm */
    float32 ms;				/**< \brief Stator mutual inductance in H */
    float32 lm;				/**< \brief Stator inductance fluctuation in H */
    float32 ke;				/**< \brief Back EMF constant in V/krpm */
    float32 psiM;			/**< \brief Permanent magnet flux linkage in Wb */
    float32 tc;				/**< \brief Torque constant in N.m/A */
    float32 jm;				/**< \brief Total mechanical inertia in kg.m^2 */
    float32 w_i_dq;			/**< \brief DQ-axis current bandwidth  2*pi*f */
    float32 w_speed;

    float32	iNom;			/**< \brief Nominal phase current in A */
    float32 iMax;			/**< \brief Maximal phase current in A */
    float32	uNom;			/**< \brief Nominal phase voltage in V */
    float32	pNom;			/**< \brief Nominal power in W */
    float32	pMax;			/**< \brief Maximal power in W */
    float32 nNom;			/**< \brief Nominal speed in rpm */
    float32 nMax;			/**< \brief Maximal speed in rpm */
    float32 Ld;
    float32 Lq;

} MotorParameters;


#endif /* PMSMFOC_MOTOR_H_ */
