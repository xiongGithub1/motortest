#ifndef _TLF35584_A_REGDEF_H_
#define _TLF35584_A_REGDEF_H_

typedef uint16 SBC_Type;

typedef struct DEVCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TRDEL			:4;
	SBC_Type reserved		:2;
	SBC_Type WKTIMCYC		:1;
	SBC_Type WKTIMEN		:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVCFG0_TYPE_Bits;

typedef struct DEVCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type RESDEL			:3;
	SBC_Type reserved		:5;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVCFG1_TYPE_Bits;

typedef struct DEVCFG2_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type ESYNEN			:1;
	SBC_Type ESYNPHA		:1;
	SBC_Type CTHR			:2;
	SBC_Type CMONEN			:1;
	SBC_Type FRE			:1;
	SBC_Type STU			:1;
	SBC_Type EVCEN			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVCFG2_TYPE_Bits;

typedef struct PROTCFG_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type KEY			:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} PROTCFG_TYPE_Bits;

typedef struct SYSPCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type STBYEN			:1;
	SBC_Type reserved		:7;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} SYSPCFG0_TYPE_Bits;

typedef struct SYSPCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type ERRREC			:2;
	SBC_Type ERRRECEN		:1;
	SBC_Type ERREN			:1;
	SBC_Type ERRSLPEN		:1;
	SBC_Type SS2DEL			:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} SYSPCFG1_TYPE_Bits;

typedef struct WDCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WDCYC			:1;
	SBC_Type WWDTSEL		:1;
	SBC_Type FWDEN			:1;
	SBC_Type WWDEN			:1;
	SBC_Type WWDETHR		:4;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WDCFG0_TYPE_Bits;

typedef struct WDCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDETHR		:4;
	SBC_Type WDSLPEN		:1;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WDCFG1_TYPE_Bits;

typedef struct FWDCFG_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WDHBTP			:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} FWDCFG_TYPE_Bits;

typedef struct WWDCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type CW				:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WWDCFG0_TYPE_Bits;

typedef struct WWDCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type OW				:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WWDCFG1_TYPE_Bits;

typedef struct RSYSPCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type STBYEN			:1;
	SBC_Type reserved		:7;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RSYSPCFG0_TYPE_Bits;

typedef struct RSYSPCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type ERRREC			:2;
	SBC_Type ERRRECEN		:1;
	SBC_Type ERREN			:1;
	SBC_Type ERRSLPEN		:1;
	SBC_Type SS2DEL			:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RSYSPCFG1_TYPE_Bits;

typedef struct RWDCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WDCYC			:1;
	SBC_Type WWDTSEL		:1;
	SBC_Type FWDEN			:1;
	SBC_Type WWDEN			:1;
	SBC_Type WWDETHR		:4;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RWDCFG0_TYPE_Bits;

typedef struct RWDCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDETHR		:4;
	SBC_Type WDSLPEN		:1;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RWDCFG1_TYPE_Bits;

typedef struct RFWDCFG_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WDHBTP			:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RFWDCFG_TYPE_Bits;

typedef struct RWWDCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type CW				:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RWWDCFG0_TYPE_Bits;

typedef struct RWWDCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type OW				:5;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} RWWDCFG1_TYPE_Bits;

typedef struct WKTIMCFG0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TIMVALL		:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WKTIMCFG0_TYPE_Bits;

typedef struct WKTIMCFG1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TIMVALM		:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WKTIMCFG1_TYPE_Bits;

typedef struct WKTIMCFG2_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TIMVALH		:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WKTIMCFG2_TYPE_Bits;

typedef struct DEVCTRL_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type STATEREQ		:3;
	SBC_Type VREFEN			:1;
	SBC_Type reserved		:1;
	SBC_Type COMEN			:1;
	SBC_Type TRK1EN			:1;
	SBC_Type TRK2EN			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVCTRL_TYPE_Bits;

typedef struct DEVCTRLN_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type STATEREQ		:3;
	SBC_Type VREFEN			:1;
	SBC_Type reserved		:1;
	SBC_Type COMEN			:1;
	SBC_Type TRK1EN			:1;
	SBC_Type TRK2EN			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVCTRLN_TYPE_Bits;

typedef struct WWDSCMD_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TRIG			:1;
	SBC_Type reserved		:6;
	SBC_Type TRIG_STATUS	:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WWDSCMD_TYPE_Bits;

typedef struct FWDRSP_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDRSP			:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} FWDRSP_TYPE_Bits;

typedef struct FWDRSPSYNC_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDRSPS		:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} FWDRSPSYNC_TYPE_Bits;

typedef struct SYSFAIL_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type VOLTSELERR		:1;
	SBC_Type OTF			:1;
	SBC_Type VMONF			:1;
	SBC_Type reserved		:3;
	SBC_Type ABISTERR		:1;
	SBC_Type INITF			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} SYSFAIL_TYPE_Bits;

typedef struct INITERR_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type reserved		:2;
	SBC_Type VMONF			:1;
	SBC_Type WWDF			:1;
	SBC_Type FWDF			:1;
	SBC_Type ERRF			:1;
	SBC_Type SOFTRES		:1;
	SBC_Type HARDRES		:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} INITERR_TYPE_Bits;

typedef struct IF_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type SYS			:1;
	SBC_Type WK				:1;
	SBC_Type SPI			:1;
	SBC_Type MON			:1;
	SBC_Type OTW			:1;
	SBC_Type OTF			:1;
	SBC_Type ABIST			:1;
	SBC_Type INTMISS		:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} IF_TYPE_Bits;

typedef struct SYSSF_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type CFGE			:1;
	SBC_Type WWDE			:1;
	SBC_Type FWDE			:1;
	SBC_Type ERRMISS		:1;
	SBC_Type TRFAIL			:1;
	SBC_Type NO_OP			:1;
	SBC_Type reserved		:2;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} SYSSF_TYPE_Bits;

typedef struct WKSF_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WAK			:1;
	SBC_Type ENA			:1;
	SBC_Type CMON			:1;
	SBC_Type WKTIM			:1;
	SBC_Type WKSPI			:1;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WKSF_TYPE_Bits;

typedef struct SPISF_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PARE			:1;
	SBC_Type LENE			:1;
	SBC_Type ADDRE			:1;
	SBC_Type DURE			:1;
	SBC_Type LOCK			:1;
	SBC_Type reserved		:3;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} SPISF_TYPE_Bits;

typedef struct MONSF0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREGSG			:1;
	SBC_Type UCSG			:1;
	SBC_Type STBYSG			:1;
	SBC_Type VCORESG		:1;
	SBC_Type COMSG			:1;
	SBC_Type VREFSG			:1;
	SBC_Type TRK1SG			:1;
	SBC_Type TRK2SG			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} MONSF0_TYPE_Bits;

typedef struct MONSF1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREGOV			:1;
	SBC_Type UCOV			:1;
	SBC_Type STBYOV			:1;
	SBC_Type VCOREOV		:1;
	SBC_Type COMOV			:1;
	SBC_Type VREFOV			:1;
	SBC_Type TRK1OV			:1;
	SBC_Type TRK2OV			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} MONSF1_TYPE_Bits;

typedef struct MONSF2_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREGUV			:1;
	SBC_Type UCUV			:1;
	SBC_Type STBYUV			:1;
	SBC_Type VCOREUV		:1;
	SBC_Type COMUV			:1;
	SBC_Type VREFUV			:1;
	SBC_Type TRK1UV			:1;
	SBC_Type TRK2UV			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} MONSF2_TYPE_Bits;

typedef struct MONSF3_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type VBATOV			:1;
	SBC_Type reserved		:3;
	SBC_Type BG12UV			:1;
	SBC_Type BG12OV			:1;
	SBC_Type BIASLOW		:1;
	SBC_Type BIASHI			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} MONSF3_TYPE_Bits;

typedef struct OTFAIL_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREG			:1;
	SBC_Type UC				:1;
	SBC_Type reserved2		:2;
	SBC_Type COM			:1;
	SBC_Type reserved5		:2;
	SBC_Type MON			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} OTFAIL_TYPE_Bits;

typedef struct OTWRNSF_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREG			:1;
	SBC_Type UC				:1;
	SBC_Type STDBY			:1;
	SBC_Type reserved3		:2;
	SBC_Type COM			:1;
	SBC_Type VREF			:1;
	SBC_Type reserved7		:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} OTWRNSF_TYPE_Bits;

typedef struct VMONSTAT_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type reserved		:2;
	SBC_Type STBYST			:1;
	SBC_Type VCOREST		:1;
	SBC_Type COMST			:1;
	SBC_Type VREFST			:1;
	SBC_Type TRK1ST			:1;
	SBC_Type TRK2ST			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} VMONSTAT_TYPE_Bits;

typedef struct DEVSTAT_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type STATE			:3;
	SBC_Type VREFEN			:1;
	SBC_Type STBYEN			:1;
	SBC_Type COMEN			:1;
	SBC_Type TRK1EN			:1;
	SBC_Type TRK2EN			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} DEVSTAT_TYPE_Bits;

typedef struct PROTSTAT_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type LOCK			:1;
	SBC_Type reserved		:3;
	SBC_Type KEY1OK			:1;
	SBC_Type KEY2OK			:1;
	SBC_Type KEY3OK			:1;
	SBC_Type KEY4OK			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} PROTSTAT_TYPE_Bits;

typedef struct WWDSTAT_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type WWDECNT		:4;
	SBC_Type reserved		:4;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} WWDSTAT_TYPE_Bits;

typedef struct FWDSTAT0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDQUEST		:4;
	SBC_Type FWDRSPC		:2;
	SBC_Type FWDRSPOK		:1;
	SBC_Type reserved		:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} FWDSTAT0_TYPE_Bits;

typedef struct FWDSTAT1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FWDECNT		:4;
	SBC_Type reserved		:4;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} FWDSTAT1_TYPE_Bits;

typedef struct ABIST_CTRL0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type START			:1;
	SBC_Type PATH			:1;
	SBC_Type SINGLE			:1;
	SBC_Type INT			:1;
	SBC_Type STATUS			:4;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} ABIST_CTRL0_TYPE_Bits;

typedef struct ABIST_CTRL1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type OV_TRIG		:1;
	SBC_Type ABIST_CLK_EN	:1;
	SBC_Type reserved		:6;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} ABIST_CTRL1_TYPE_Bits;

typedef struct ABIST_SELECT0_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREGOV			:1;
	SBC_Type UCOV			:1;
	SBC_Type STBYOV			:1;
	SBC_Type VCOREOV		:1;
	SBC_Type COMOV			:1;
	SBC_Type VREFOV			:1;
	SBC_Type TRK1OV			:1;
	SBC_Type TRK2OV			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} ABIST_SELECT0_TYPE_Bits;

typedef struct ABIST_SELECT1_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type PREGUV			:1;
	SBC_Type UCUV			:1;
	SBC_Type STBYUV			:1;
	SBC_Type VCOREUV		:1;
	SBC_Type COMUV			:1;
	SBC_Type VREFUV			:1;
	SBC_Type TRK1UV			:1;
	SBC_Type TRK2UV			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} ABIST_SELECT1_TYPE_Bits;

typedef struct ABIST_SELECT2_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type VBATOV			:1;
	SBC_Type reserved		:2;
	SBC_Type INTOV			:1;
	SBC_Type BG12UV			:1;
	SBC_Type BG12OV			:1;
	SBC_Type BIASLOW		:1;
	SBC_Type BIASHI			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} ABIST_SELECT2_TYPE_Bits;

typedef struct GTM_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type TM				:1;
	SBC_Type NTM			:1;
	SBC_Type reserved		:6;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} GTM_TYPE_Bits;

typedef struct BCK_FREQ_CHANGE_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type BCK_FREQ_SEL	:3;
	SBC_Type reserved		:5;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} BCK_FREQ_CHANGE_TYPE_Bits;

typedef struct BCK_FRE_SPREAD_TYPE_Bits
{
	SBC_Type P				:1;

	SBC_Type FRE_SP_THR		:8;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} BCK_FRE_SPREAD_TYPE_Bits;


typedef struct BCK_MAIN_CTRL_Bits
{
	SBC_Type P				:1;

	SBC_Type reserved		:6;
	SBC_Type DATA_VALID		:1;
	SBC_Type BUSY			:1;

	SBC_Type ADDRESS_STATUS	:6;
	SBC_Type CMD			:1;
} BCK_MAIN_CTRL_Bits;



typedef union
{
	SBC_Type							U;
	DEVCFG0_TYPE_Bits					B;
} DEVCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	DEVCFG1_TYPE_Bits					B;
} DEVCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	DEVCFG2_TYPE_Bits					B;
} DEVCFG2_TYPE;

typedef union
{
	SBC_Type							U;
	PROTCFG_TYPE_Bits					B;
} PROTCFG_TYPE;

typedef union
{
	SBC_Type							U;
	SYSPCFG0_TYPE_Bits					B;
} SYSPCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	SYSPCFG1_TYPE_Bits					B;
} SYSPCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	WDCFG0_TYPE_Bits					B;
} WDCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	WDCFG1_TYPE_Bits					B;
} WDCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	FWDCFG_TYPE_Bits					B;
} FWDCFG_TYPE;

typedef union
{
	SBC_Type							U;
	WWDCFG0_TYPE_Bits					B;
} WWDCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	WWDCFG1_TYPE_Bits					B;
} WWDCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	RSYSPCFG0_TYPE_Bits					B;
} RSYSPCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	RSYSPCFG1_TYPE_Bits					B;
} RSYSPCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	RWDCFG0_TYPE_Bits					B;
} RWDCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	RWDCFG1_TYPE_Bits					B;
} RWDCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	RFWDCFG_TYPE_Bits					B;
} RFWDCFG_TYPE;

typedef union
{
	SBC_Type							U;
	RWWDCFG0_TYPE_Bits					B;
} RWWDCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	RWWDCFG1_TYPE_Bits					B;
} RWWDCFG1_TYPE;

typedef union
{
	SBC_Type							U;
	WKTIMCFG0_TYPE_Bits					B;
} WKTIMCFG0_TYPE;

typedef union
{
	SBC_Type							U;
	WKTIMCFG1_TYPE_Bits					B;
} WKTIMCFG1_TYPE;
typedef union
{
	SBC_Type							U;
	WKTIMCFG2_TYPE_Bits					B;
} WKTIMCFG2_TYPE;

typedef union
{
	SBC_Type							U;
	DEVCTRL_TYPE_Bits					B;
} DEVCTRL_TYPE;

typedef union
{
	SBC_Type							U;
	DEVCTRLN_TYPE_Bits					B;
} DEVCTRLN_TYPE;

typedef union
{
	SBC_Type							U;
	WWDSCMD_TYPE_Bits					B;
} WWDSCMD_TYPE;

typedef union
{
	SBC_Type							U;
	FWDRSP_TYPE_Bits					B;
} FWDRSP_TYPE;

typedef union
{
	SBC_Type							U;
	FWDRSPSYNC_TYPE_Bits				B;
} FWDRSPSYNC_TYPE;

typedef union
{
	SBC_Type							U;
	SYSFAIL_TYPE_Bits					B;
} SYSFAIL_TYPE;

typedef union
{
	SBC_Type							U;
	INITERR_TYPE_Bits					B;
} INITERR_TYPE;

typedef union
{
	SBC_Type							U;
	IF_TYPE_Bits						B;
} IF_TYPE;

typedef union
{
	SBC_Type							U;
	SYSSF_TYPE_Bits						B;
} SYSSF_TYPE;

typedef union
{
	SBC_Type							U;
	WKSF_TYPE_Bits						B;
} WKSF_TYPE;

typedef union
{
	SBC_Type							U;
	SPISF_TYPE_Bits					B;
} SPISF_TYPE;

typedef union
{
	SBC_Type							U;
	MONSF0_TYPE_Bits					B;
} MONSF0_TYPE;

typedef union
{
	SBC_Type							U;
	MONSF1_TYPE_Bits					B;
} MONSF1_TYPE;

typedef union
{
	SBC_Type							U;
	MONSF2_TYPE_Bits					B;
} MONSF2_TYPE;

typedef union
{
	SBC_Type							U;
	MONSF3_TYPE_Bits					B;
} MONSF3_TYPE;

typedef union
{
	SBC_Type							U;
	OTFAIL_TYPE_Bits					B;
} OTFAIL_TYPE;

typedef union
{
	SBC_Type							U;
	OTWRNSF_TYPE_Bits					B;
} OTWRNSF_TYPE;

typedef union
{
	SBC_Type							U;
	VMONSTAT_TYPE_Bits					B;
} VMONSTAT_TYPE;

typedef union
{
	SBC_Type							U;
	DEVSTAT_TYPE_Bits					B;
} DEVSTAT_TYPE;

typedef union
{
	SBC_Type							U;
	PROTSTAT_TYPE_Bits					B;
} PROTSTAT_TYPE;

typedef union
{
	SBC_Type							U;
	WWDSTAT_TYPE_Bits					B;
} WWDSTAT_TYPE;

typedef union
{
	SBC_Type							U;
	FWDSTAT0_TYPE_Bits					B;
} FWDSTAT0_TYPE;

typedef union
{
	SBC_Type							U;
	FWDSTAT1_TYPE_Bits					B;
} FWDSTAT1_TYPE;

typedef union
{
	SBC_Type							U;
	ABIST_CTRL0_TYPE_Bits				B;
} ABIST_CTRL0_TYPE;

typedef union
{
	SBC_Type							U;
	ABIST_CTRL1_TYPE_Bits				B;
} ABIST_CTRL1_TYPE;

typedef union
{
	SBC_Type							U;
	ABIST_SELECT0_TYPE_Bits				B;
} ABIST_SELECT0_TYPE;

typedef union
{
	SBC_Type							U;
	ABIST_SELECT1_TYPE_Bits				B;
} ABIST_SELECT1_TYPE;

typedef union
{
	SBC_Type							U;
	ABIST_SELECT2_TYPE_Bits				B;
} ABIST_SELECT2_TYPE;

typedef union
{
	SBC_Type							U;
	GTM_TYPE_Bits						B;
} GTM_TYPE;

typedef union
{
	SBC_Type							U;
	BCK_FREQ_CHANGE_TYPE_Bits			B;
} BCK_FREQ_CHANGE_TYPE;

typedef union
{
	SBC_Type							U;
	BCK_FRE_SPREAD_TYPE_Bits			B;
} BCK_FRE_SPREAD_TYPE;

typedef union
{
	SBC_Type							U;
	BCK_MAIN_CTRL_Bits					B;
} BCK_MAIN_CTRL_TYPE;






#endif /* _TLF35584_A_REGDEF_H_ */
