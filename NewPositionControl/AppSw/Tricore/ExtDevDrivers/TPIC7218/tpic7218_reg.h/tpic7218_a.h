/*
 * tpic7218_a.h
 *
 *  Created on: 2023Äê7ÔÂ15ÈÕ
 *      Author: zhaopinyong
 */

#ifndef TPIC7218_A_H_
#define TPIC7218_A_H_

#include "tpic7218_a_regdef.h"

typedef struct TPIC7218_SFR
{
		ADDRESS00			address00;
		ADDRESS01			address01;
		ADDRESS02			address02;
		ADDRESS03			address03;
		ADDRESS04			address04;
		ADDRESS05			address05;
		ADDRESS06			address06;
		ADDRESS07			address07;
		ADDRESS08			address08;
		ADDRESS09			address09;
		ADDRESS0A			address0A;
		ADDRESS0B			address0B;
		ADDRESS0C			address0C;
		ADDRESS0D			address0D;
		ADDRESS0E			address0E;
		ADDRESS0F			address0F;
		ADDRESS10			address10;
		ADDRESS11			address11;
		ADDRESS12			address12;
		ADDRESS13			address13;
		ADDRESS14			address14;
		ADDRESS15			address15;
		ADDRESS16			address16;
		ADDRESS17			address17;
		ADDRESS18			address18;
		ADDRESS19			address19;
		ADDRESS1A			address1A;
		ADDRESS1B			address1B;
		ADDRESS1C			address1C;
		ADDRESS1D			address1D;

}TPIC7218_SFR;
extern TPIC7218_SFR tpic7218_sfr;

#endif /* TPIC7218_A_H_ */
