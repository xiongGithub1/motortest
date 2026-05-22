#include "tlf35584.h"
#include "PmsmFoc_InitTLF35584.h"
#include "Stm.h"
#include "TLE9180.h"
#include "McmCAN.h"

SFR sfr;

Tlf35584 tlf35584;

uint16 TLF35584Status = 0;

static uint16 tlf35584_yh_bit(uint16 data){
	uint8 h,i;
	uint16 j;
	h = data & 0x02;
	for(i=2;i<16;i++)
	{
		h = ((data>>(i-1))&0x02) ^ h;
	}
	if(h)j = data | 0x0001;
	else j = data & 0xfffe;
	return j;
}

uint16 Data_Spi(boolean CMD, uint16 Address, uint16 Data)
{
	uint16 registers;

	if(CMD == 0)
	{
		registers = Address<<9 | Data<<1;
	}
	else
	{
		registers = 0x8000 | Address<<9 | Data<<1;
	}

	registers = tlf35584_yh_bit(registers);

	return registers;

}

boolean tlf35584_unlock(void)
{
	boolean unlock_flag = FALSE;

	uint16 pTx,pRx;

	pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
	TLF35584_spi_interface(&pTx, &pRx);		//SPI read

	if(pRx == tlf35584_yh_bit(pRx & 0xfffe))
	{
		tlf35584.Read.U = pRx;

		if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_LOCKED)
		{
			uint16 unlock[4] = {0xAB, 0xEF, 0x56, 0x12};	//unlock
			int i;
			for(i=0; i<4; i++)
			{
				unlock[i] = Data_Spi(TLF_WRITE, PROTCFG, unlock[i]);
				TLF35584_spi_interface(&unlock[i], &pRx);		//SPI send
			}

			pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
			TLF35584_spi_interface(&pTx, &pRx);		//SPI read

			tlf35584.Read.U = pRx;
			if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_UNLOCKED)
			{
				unlock_flag = TRUE;
			}
		}
		else
		{
			unlock_flag = TRUE;			//have unlocked
		}
	}

	return unlock_flag;
}

boolean tlf35584_unlock_err(void)
{
	boolean unlock_flag = FALSE;

	uint16 pTx,pRx;

	pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
	TLF35584_spi_interface(&pTx, &pRx);		//SPI read

	if(pRx == tlf35584_yh_bit(pRx & 0xfffe))
	{
		tlf35584.Read.U = pRx;
		if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_LOCKED)
		{
			uint16 unlock[5] = {0xAB, 0xEF, 0x2c, 0x56, 0x12};	//unlock
			int i;
			for(i=0; i<5; i++)
			{
				unlock[i] = Data_Spi(TLF_WRITE, PROTCFG, unlock[i]);
				TLF35584_spi_interface(&unlock[i], &pRx);		//SPI send
			}

			pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
			TLF35584_spi_interface(&pTx, &pRx);		//SPI read

			tlf35584.Read.U = pRx;
			if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_UNLOCKED)
			{
				unlock_flag = TRUE;
			}
		}
		else
		{
			unlock_flag = TRUE;			//have unlocked
		}
	}

	return unlock_flag;
}

boolean tlf35584_lock(void)
{
	boolean lock_flag = FALSE;

	uint16 pTx,pRx;

	pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
	TLF35584_spi_interface(&pTx, &pRx);		//SPI read

	if(pRx == tlf35584_yh_bit(pRx & 0xfffe))
	{
		tlf35584.Read.U = pRx;
		if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_UNLOCKED)
		{
			uint16 lock[4] = {0xDF, 0x34, 0xBE, 0xCA};	//lock
			int i;
			for(i=0; i<4; i++)
			{
				lock[i] = Data_Spi(TLF_WRITE, PROTCFG, lock[i]);
				TLF35584_spi_interface(&lock[i], &pRx);		//SPI send
			}

			pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
			TLF35584_spi_interface(&pTx, &pRx);		//SPI read

			tlf35584.Read.U = pRx;
			if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_LOCKED)
			{
				lock_flag = TRUE;
			}
		}
		else
		{
			lock_flag = TRUE;			//have locked
		}
	}

	return lock_flag;
}

boolean tlf35584_lock_err(void)
{
	boolean lock_flag = FALSE;

	uint16 pTx,pRx;

	pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
	TLF35584_spi_interface(&pTx, &pRx);		//SPI read

	if(pRx == tlf35584_yh_bit(pRx & 0xfffe))
	{
		tlf35584.Read.U = pRx;
		if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_UNLOCKED)
		{
			uint16 lock[4] = {0xDF, 0xaa, 0xBE, 0xCC};	//lock
			int i;
			for(i=0; i<4; i++)
			{
				lock[i] = Data_Spi(TLF_WRITE, PROTCFG, lock[i]);
				TLF35584_spi_interface(&lock[i], &pRx);		//SPI send
			}

			pTx = Data_Spi(TLF_READ, PROTSTAT, 0);
			TLF35584_spi_interface(&pTx, &pRx);		//SPI read

			tlf35584.Read.U = pRx;
			if((tlf35584.Read.B.data & TLF_LOCKED) == TLF_LOCKED)
			{
				lock_flag = TRUE;
			}
		}
		else
		{
			lock_flag = TRUE;			//have locked
		}
	}

	return lock_flag;
}

boolean tlf35584_write_protected_registers_single(uint16 Address, uint16 Data)
{
	boolean result = FALSE;
	uint16 pTx,pRx;

	if((Address>0x11) || (Address<0x4))return result;		//Address over reach, straight out.

	if(tlf35584_unlock() == TRUE)		//unlocking
	{
		pTx = Data_Spi(TLF_WRITE, Address, Data);		//to write protected registers
		TLF35584_spi_interface(&pTx, &pRx);			//SPI send

		if(pRx != tlf35584_yh_bit(pRx & 0xfffe))return result;	//XOR comparison of the received data

		uint8 tx,rx,xor;

		tlf35584.Read.U = pRx;
		tlf35584.Write.U = pTx;
		rx = tlf35584.Read.B.data;
		tx = tlf35584.Write.B.data;
		xor = rx ^ tx;
		if(xor == 0)	//Compare sent and received data for consistency
		{
			if(tlf35584_lock() == TRUE)	//locking
			{
				delay_us(60);	//delay max.60us to ensure that the new configuration is taken over

				uint8 rx1, addr;
				addr = Address+7;
				pTx = Data_Spi(TLF_READ, addr, 0);
				TLF35584_spi_interface(&pTx, &pRx);		//SPI Read the corresponding state register

				tlf35584.Read.U = pRx;
				rx1 = tlf35584.Read.B.data;
				if(rx1 == rx)		//The protected register corresponds to the corresponding status register data.
				{
					result = TRUE;
				}
			}
		}
	}
	return result;
}

boolean tlf35584_write_protected_registers_single_err(uint16 Address, uint16 Data)
{
	boolean result = FALSE;
	uint16 pTx,pRx;

	if((Address>0x11) || (Address<0x4))return result;		//Address over reach, straight out.

	if(tlf35584_unlock_err() == TRUE)		//unlocking
	{
		pTx = Data_Spi(TLF_WRITE, Address, Data);		//to write protected registers
		TLF35584_spi_interface(&pTx, &pRx);			//SPI send

		if(pRx != tlf35584_yh_bit(pRx & 0xfffe))return result;	//XOR comparison of the received data

		uint8 tx,rx,xor;

		tlf35584.Read.U = pRx;
		tlf35584.Write.U = pTx;
		rx = tlf35584.Read.B.data;
		tx = tlf35584.Write.B.data;
		xor = rx ^ tx;
		if(xor == 0)	//Compare sent and received data for consistency
		{
			if(tlf35584_lock_err() == TRUE)	//locking
			{
				delay_us(60);	//delay max.60us to ensure that the new configuration is taken over

				uint8 rx1, addr;
				addr = Address+7;
				pTx = Data_Spi(TLF_READ, addr, 0);
				TLF35584_spi_interface(&pTx, &pRx);		//SPI Read the corresponding state register

				tlf35584.Read.U = pRx;
				rx1 = tlf35584.Read.B.data;
				if(rx1 == rx)		//The protected register corresponds to the corresponding status register data.
				{
					result = TRUE;
				}
			}
		}
	}
	return result;
}

uint16* tlf35584_write_protected_registers(uint16 *pData)
{
	uint16 *pTx=0, *pRx=0;
	uint8 rx[6];

	pTx = pData;

	if(tlf35584_unlock() == TRUE)		//unlocking
	{
		uint16 i,j;
		for(i=0,j=4; i<6; i++,j++)
		{
			pTx[i] = Data_Spi(TLF_WRITE, j, pTx[i]);			//to write protected registers
			TLF35584_spi_interface(&pTx[i], &pRx[i]);			//SPI send

			tlf35584.Read.U = pRx[i];
			rx[i] = tlf35584.Read.B.data;

			if(pRx[i] != tlf35584_yh_bit(pRx[i] & 0xfffe))   //to check xor
			{
				pRx[6] = 1;		// pRx[6]  As a mark of correctness
				return pRx;
			}	//XOR comparison of the received data
		}

		if(tlf35584_lock() == TRUE)	//locking
		{
			delay_us(60);	//delay max.60us to ensure that the new configuration is taken over

			uint16 i,j;
			for(i=0,j=11; i<6; i++,j++)
			{
				pTx[i] = Data_Spi(TLF_READ, j, 0);
				TLF35584_spi_interface(&pTx[i], &pRx[i]);		//SPI Read the corresponding state register
				uint8 rx1;
				tlf35584.Read.U = pRx[i];
				rx1 = tlf35584.Read.B.data;
				if(rx[i] != rx1)		//The protected register corresponds to the corresponding status register data.
				{
					pRx[6] = 1;		// pRx[6]  As a mark of correctness
					return pRx;
				}
			}
		}
	}
	pRx[6] = 0;	//pRx[6]  As a mark of correctness

	return pRx;
}

boolean tlf35584_status_flag(boolean CMD)
{
	uint16 pTx1, pRx1;
	boolean tlf_cmd = 0, tlf_data = 0;

	if(CMD == TLF_WRITE)
	{
		tlf_cmd = 1;
		tlf_data = 0xff;
	}


	pTx1 = Data_Spi(tlf_cmd, SYSFAIL, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.SYSFAIL_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, INITERR, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.INITERR_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, IF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.IF_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, SYSSF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.SYSSF_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, WKSF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.WKSF_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, SPISF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.SPISF_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, MONSF0, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.MONSF0_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, MONSF1, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.MONSF1_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, MONSF2, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.MONSF2_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, MONSF3, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.MONSF3_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, OTFAIL, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.OTFAIL_Type.U = pRx1;

	pTx1 = Data_Spi(tlf_cmd, OTWRNSF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.OTWRNSF_Type.U = pRx1;

	return TRUE;
}

boolean tlf35584_readOnly_status(void)
{
	uint16 pTx1, pRx1;

	pTx1 = Data_Spi(TLF_READ, VMONSTAT, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.VMONSTAT_Type.U = pRx1;

	pTx1 = Data_Spi(TLF_READ, DEVSTAT, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.DEVSTAT_Type.U = pRx1;

	pTx1 = Data_Spi(TLF_READ, PROTSTAT, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.PROTSTAT_Type.U = pRx1;

	pTx1 = Data_Spi(TLF_READ, WWDSTAT, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.WWDSTAT_Type.U = pRx1;

	pTx1 = Data_Spi(TLF_READ, FWDSTAT0, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.FWDSTAT0_Type.U = pRx1;

	pTx1 = Data_Spi(TLF_READ, FWDSTAT1, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_only_read.FWDSTAT1_Type.U = pRx1;

	return TRUE;
}

boolean INT_IF_Process(void)
{
	uint16 	pTx1, pRx1;
	uint16 	tlf_data = 0;
	boolean result = FALSE;

	pTx1 = Data_Spi(0, IF, tlf_data);
	TLF35584_spi_interface(&pTx1, &pRx1);
	sfr.Status_flags.IF_Type.U = pRx1;

	if(sfr.Status_flags.IF_Type.B.INTMISS)
	{
		result = TRUE;
	}
	if(sfr.Status_flags.IF_Type.B.ABIST)
	{

	}
	if(sfr.Status_flags.IF_Type.B.OTF)
	{
		pTx1 = Data_Spi(0, OTFAIL, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.OTFAIL_Type.U = pRx1;
	}
	if(sfr.Status_flags.IF_Type.B.OTW)
	{
		pTx1 = Data_Spi(0, OTWRNSF, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.OTWRNSF_Type.U = pRx1;
	}
	if(sfr.Status_flags.IF_Type.B.MON)
	{
		pTx1 = Data_Spi(0, MONSF0, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.MONSF0_Type.U = pRx1;

		pTx1 = Data_Spi(0, MONSF1, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.MONSF1_Type.U = pRx1;

		pTx1 = Data_Spi(0, MONSF2, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.MONSF2_Type.U = pRx1;

		pTx1 = Data_Spi(0, MONSF3, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.MONSF3_Type.U = pRx1;
	}
	if(sfr.Status_flags.IF_Type.B.SPI)
	{
		pTx1 = Data_Spi(0, SPISF, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.SPISF_Type.U = pRx1;
	}
	if(sfr.Status_flags.IF_Type.B.WK)
	{
		pTx1 = Data_Spi(0, WKSF, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.WKSF_Type.U = pRx1;
	}
	if(sfr.Status_flags.IF_Type.B.SYS)
	{
		pTx1 = Data_Spi(0, SYSSF, tlf_data);
		TLF35584_spi_interface(&pTx1, &pRx1);
		sfr.Status_flags.SYSSF_Type.U = pRx1;
	}

	return result;
}

boolean tlf35584_mode_changed(uint8 mode)
{
	boolean result = FALSE;
	uint16 pTx1, pRx1, pTx2, pRx2;
	uint8 tx,rx,rx1;

	pTx1 = Data_Spi(TLF_READ, DEVSTAT, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read
	sfr.Status_only_read.DEVSTAT_Type.U = pRx1;

	tlf35584.Read.U = pRx1;
	rx = tlf35584.Read.B.data;
	if((rx & 0x7) == mode)return TRUE;				//The existing mode is setting mode.

	pTx1 = Data_Spi(TLF_READ, DEVCTRL, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read
	sfr.Device_control_req.DEVCTRL_Type.U = pRx1;

	tlf35584.Read.U = pRx1;
	rx1 = tlf35584.Read.B.data;
	if((rx1 & 0x7) == 0)								//Hardware cleared,to allow setting mode
	{
		uint8 tx1, tx2;

		rx &= 0xE8;
		tx1 = mode|rx;
		tx2 = (~tx1) & 0xEF;

		pTx1 = Data_Spi(TLF_WRITE, DEVCTRL, tx1);
		pTx2 = Data_Spi(TLF_WRITE, DEVCTRLN, tx2);

		TLF35584_spi_interface(&pTx1, &pRx1);		//SPI send
		TLF35584_spi_interface(&pTx2, &pRx2);		//Now go set the mode.

		sfr.Device_control_req.DEVCTRL_Type.U = pRx1;
		sfr.Device_control_req.DEVCTRLN_Type.U = pRx2;

		tlf35584.Read.U = pRx1;
		tlf35584.Write.U = pTx1;
		rx = tlf35584.Read.B.data & 0x7;
		tx = tlf35584.Write.B.data & 0x7;

		if(rx == tx)
		{
			delay_us(120);
			pTx1 = Data_Spi(TLF_READ, DEVSTAT, 0);
			TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read
			sfr.Status_only_read.DEVSTAT_Type.U = pRx1;

			tlf35584.Read.U = pRx1;
			rx = tlf35584.Read.B.data;

			if((rx & 0x7) == mode)return TRUE;				//Read status bit judgment set successfully
		}
	}

	return result;
}

boolean tlf35584_other_ldo_config(uint8 trk2, uint8 trk1, uint8 com, uint8 vref)
{
	boolean result = FALSE;
	uint16 pTx1, pRx1, pTx2, pRx2;
	uint8 tx,rx,tx1,tx2;

	pTx1 = Data_Spi(TLF_READ, DEVCTRL, 0);
	TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read

	tlf35584.Read.U = pRx1;
	rx = tlf35584.Read.B.data;
	if((rx & 0x7) == 0)								//Hardware cleared,to allow setting mode
	{
		pTx1 = Data_Spi(TLF_READ, DEVSTAT, 0);
		TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read

		tlf35584.Read.U = pRx1;
		rx = (tlf35584.Read.B.data) & 0x7;	//Must get the current mode

		tx1 = trk2 | trk1 | com | vref;
		tx1 &= 0xE8;
		tx1 |= rx;			//There must be a mode parameter, otherwise the setting is invalid
		tx2 = (~tx1) & 0xEF;

		pTx1 = Data_Spi(TLF_WRITE, DEVCTRL, tx1);
		pTx2 = Data_Spi(TLF_WRITE, DEVCTRLN, tx2);

		TLF35584_spi_interface(&pTx1, &pRx1);		//SPI send
		TLF35584_spi_interface(&pTx2, &pRx2);

		sfr.Device_control_req.DEVCTRL_Type.U = pRx1;
		sfr.Device_control_req.DEVCTRLN_Type.U = pRx2;

		tlf35584.Read.U = pRx1;
		tlf35584.Write.U = pTx1;
		rx = tlf35584.Read.B.data & 0xE8;
		tx = tlf35584.Write.B.data & 0xE8;

		if(rx == tx)
		{
			delay_us(120);
			pTx1 = Data_Spi(TLF_READ, DEVSTAT, 0);
			TLF35584_spi_interface(&pTx1, &pRx1);		//SPI read
			sfr.Status_only_read.DEVSTAT_Type.U = pRx1;

			tlf35584.Read.U = pRx1;
			rx = tlf35584.Read.B.data;
			if((rx & 0xE8) == tx)return TRUE;				//Read status bit judgment set successfully
		}
	}
	return result;
}

void tlf35584_port_init(void)
{
	/*  Looping a high - low signal, which can be disabled in INIT mode */
	IfxPort_setPinModeOutput(TLF35584_ERR_PIN,IfxPort_OutputMode_pushPull,IfxPort_OutputIdx_general);		//35584_ERR
	IfxPort_setPinHigh(TLF35584_ERR_PIN);

	IfxPort_setPinModeOutput(TLF35584_WDI_PIN,IfxPort_OutputMode_pushPull,IfxPort_OutputIdx_general);		//35584_WDI
	IfxPort_setPinHigh(TLF35584_WDI_PIN);
}

boolean tlf35584_init(void)
{
	uint16 reg = 0;
	tlf35584_port_init();					//35584 port initialization

	reg = TLF_REQUEST_STD_QST_ENA;			//Request standby regulator QST enable
	if(tlf35584_write_protected_registers_single(SYSPCFG0, reg) == FALSE) return FALSE;

	reg = TLF_ERR_PIN_MONITOR_DIS;			//Request ERR pin monitor disable
	if(tlf35584_write_protected_registers_single(SYSPCFG1, reg) == FALSE) return FALSE;

	reg = TLF_REQUEST_W_WD_ERR_THR_9 |
			TLF_REQUEST_W_WD_DIS | 			//Disable WDI
			TLF_REQUEST_F_WD_DIS | 			//Disable FDI
			TLF_REQUEST_WWD_TRI_EXT |		//External WDI input used as a WWD trigger
			TLF_REQUEST_WD_CYCLE_1MS;		//Request watchdog cycle time is 1ms as the basis of time
	if(tlf35584_write_protected_registers_single(WDCFG0, reg) == FALSE) return FALSE;

	if(tlf35584_mode_changed(TLF_STATE_TRANS_NORMAL))
	{
		tlf35584_status_flag(TLF_CLEAR);

		tlf35584_other_ldo_config(TLF_QT2_ENA, TLF_QT1_ENA, TLF_COMEN_ENA, TLF_VREFEN_ENA);

		tlf35584_status_flag(TLF_READ);
		tlf35584_readOnly_status();

		return TRUE;
	}
	else
	{

	}

	return FALSE;
}

boolean tlf35584_to_normal_from_sleep(void)
{
	if(tlf35584_mode_changed(TLF_STATE_TRANS_WAKE))
	{
		if(tlf35584_mode_changed(TLF_STATE_TRANS_NORMAL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

void Tlf35584_Normal_To_Sleep(void)
{
	uint16 reg = 0;
	uint16 pTx1,pRx1;

	pTx1 = Data_Spi(TLF_WRITE, DEVCFG0, 0x08);		// 向设备配置寄存器写入数据，设置normal进入到sleep状态的过渡时间，900us
	TLF35584_spi_interface(&pTx1, &pRx1);			//SPI Read the corresponding state register
	sfr.Device_conf.DEVCFG0_Type.U = pRx1;          // 读取写入的值

	pTx1 = Data_Spi(TLF_WRITE, DEVCFG2, 0x1C);		// 设置sleep状态下，电流监控使能，电流阀值为100mA
	TLF35584_spi_interface(&pTx1, &pRx1);			//SPI Read the corresponding state register
	sfr.Device_conf.DEVCFG2_Type.U = pRx1;

	IfxTLE9180_deactivateEnable(&ifxTLE9180);       // 设置TLE9183的ENA为低，关闭驱动输出
    delay_us(50);
    IfxTLE9180_activateInhibit(&ifxTLE9180);        // 设置TLE9183的INH为低，使其进入断电时序，进入休眠模式
    Tle9252EnterSleepMode();                        // 设置Can芯片TLE9252的NSTB(Stand-by control input)为低，使其进入休眠模式

	reg = TLF_ERR_PIN_MONITOR_DIS;			        // 写保护系统配置请求1寄存器，功能为请求禁止ERR监控
	tlf35584_write_protected_registers_single(SYSPCFG1, reg);	// 关闭ERR监控


	reg = TLF_REQUEST_W_WD_ERR_THR_9 |		// 请求窗口看门狗错误阈值
			TLF_REQUEST_W_WD_DIS | 			//Disable WDI
			TLF_REQUEST_F_WD_DIS | 			//Disable FDI
			TLF_REQUEST_WWD_TRI_EXT |		//External WDI input used as a WWD trigger
			TLF_REQUEST_WD_CYCLE_1MS;		//Request watchdog cycle time is 1ms as the basis of time
	tlf35584_write_protected_registers_single(WDCFG0, reg);		// 关闭看门狗
//	tlf35584_other_ldo_config(TLF_QT2_DIS, TLF_QT1_DIS, TLF_COMEN_DIS, TLF_VREFEN_DIS); 	// 配置4路LDO输出使能

	if(tlf35584_mode_changed(TLF_STATE_TRANS_SLEEP)==TRUE)	// 进入SLEEP模式
	{
//		tlf35584_status_flag(TLF_CLEAR);	// 清除状态标志

	    tlf35584_other_ldo_config(TLF_QT2_DIS, TLF_QT1_DIS, TLF_COMEN_DIS, TLF_VREFEN_DIS);		// 配置4路LDO输出使能

		tlf35584_status_flag(TLF_READ);		// 读取状态标志
		tlf35584_readOnly_status();			// 读取前面读后余下寄存器的状态

		TLF35584Status = TLF_STATE_TRANS_SLEEP;
	}
	else
	{
		TLF35584Status = 0;
	}
}


