/*
 * tlf35584_status_reg.h
 *
 *  Created on: 2020Äê3ÔÂ14ÈÕ
 *      Author: Administrator
 */

#ifndef _TLF35584_STATUS_REG_H_
#define _TLF35584_STATUS_REG_H_

/*!
 * @brief  SYSFAIL Register macros.  					0x1A
 */
typedef enum{
	TLF_INIT_NO_FAULT					= 0x0,
	TLF_INIT_OCCURRED_FAULT				= 0x80,
}tlf_initf_t;

typedef enum{
	TLF_ABIST_NO_FAULT					= 0x0,
	TLF_ABIST_OCCURRED_FAULT			= 0x40,
}tlf_abisterr_t;

typedef enum{
	TLF_VOLTAGE_NO_FAULT				= 0x0,
	TLF_VOLTAGE_LEAD_TO_FAILSAGE		= 0x4,
}tlf_vmonf_lead_to_failsafe_t;

typedef enum{
	TLF_OV_TEMPERATURE_NO_FAULT			= 0x0,
	TLF_OV_TEMPERATURE_OCCURRED_FAULT	= 0x2,
}tlf_otf_t;

typedef enum{
	TLF_VOLTSELERR_NO_FAULT				= 0x0,
	TLF_VOLTSELERR_OCCURRED_FAULT		= 0x1,
}tlf_voltselerr_t;


/*!
 * @brief  INITERR Register macros.  					0x1B
 */
typedef enum{
	TLF_HARDRES_NO_FAULT				= 0x0,
	TLF_HARDRES_OCCURRED_FAULT			= 0x80,
}tlf_hardres_t;

typedef enum{
	TLF_SOFTRES_NO_FAULT				= 0x0,
	TLF_SOFTRES_OCCURRED_FAULT			= 0x40,
}tlf_softres_t;

typedef enum{
	TLF_ERRF_NO_FAULT					= 0x0,
	TLF_ERRF_OCCURRED_FAULT				= 0x20,
}tlf_errf_t;

typedef enum{
	TLF_FWDF_NO_FAULT					= 0x0,
	TLF_FWDF_OCCURRED_FAULT				= 0x10,
}tlf_fwdf_t;

typedef enum{
	TLF_WWDF_NO_FAULT					= 0x0,
	TLF_WWDF_OCCURRED_FAULT				= 0x8,
}tlf_wwdf_t;

typedef enum{
	TLF_VMONF_NO_FAULT					= 0x0,
	TLF_VMONF_LEAD_TO_INIT				= 0x4,
}tlf_vmonf_lead_to_init_t;

/*!
 * @brief  IF Register macros.  					0x1C
 */
typedef enum{
	TLF_INT_NO_TIMEOUT					= 0x0,
	TLF_INT_OCCURRED_TIMEOUT			= 0x80,
}tlf_intmiss_t;

typedef enum{
	TLF_ABIST_INT_NO_HAVE				= 0x0,
	TLF_ABIST_INT_ACTIVE				= 0x40,
}tlf_abist_t;

typedef enum{
	TLF_OVT_INT_NO_HAVE					= 0x0,
	TLF_OVT_INT_ACTIVE					= 0x20,
}tlf_otf_if_t;

typedef enum{
	TLF_OVT_WARNING_INT_NO_HAVE			= 0x0,
	TLF_OVT_WARNING_INT_ACTIVE			= 0x10,
}tlf_otw_t;

typedef enum{
	TLF_MON_INT_NO_HAVE					= 0x0,
	TLF_MON_INT_ACTIVE					= 0x8,
}tlf_mon_int_t;

typedef enum{
	TLF_SPI_INT_NO_HAVE					= 0x0,
	TLF_SPI_INT_ACTIVE					= 0x4,
}tlf_spi_t;

typedef enum{
	TLF_WK_INT_NO_HAVE					= 0x0,
	TLF_WK_INT_ACTIVE					= 0x2,
}tlf_wk_t;

typedef enum{
	TLF_SYS_INT_NO_HAVE					= 0x0,
	TLF_SYS_INT_ACTIVE					= 0x1,
}tlf_sys_t;

/*!
 * @brief  SYSSF Register macros.  					0x1D
 */
typedef enum{
	TLF_NO_OP_0							= 0x0,
	TLF_NO_OP_EVENT_DETECTED			= 0x20,
}tlf_no_op_t;

typedef enum{
	TLF_TRFAIL_0						= 0x0,
	TLF_TRFAIL_EVENT_DETECTED			= 0x10,
}tlf_trfail_t;

typedef enum{
	TLF_ERRMISS_0						= 0x0,
	TLF_ERRMISS_EVENT_DETECTED			= 0x8,
}tlf_errmiss_t;

typedef enum{
	TLF_FWDE_0							= 0x0,
	TLF_FWDE_EVENT_DETECTED				= 0x4,
}tlf_fwde_t;

typedef enum{
	TLF_WWDE_0							= 0x0,
	TLF_WWDE_EVENT_DETECTED				= 0x8,
}tlf_wwde_t;

typedef enum{
	TLF_CFGE_0							= 0x0,
	TLF_CFGE_EVENT_DETECTED				= 0x4,
}tlf_cfge_t;

/*!
 * @brief  WKSF Register macros.  					0x1E
 */
typedef enum{
	TLF_WKSPI_0							= 0x0,
	TLF_WKSPI_EVENT_DETECTED			= 0x10,
}tlf_wkspi_t;

typedef enum{
	TLF_WKTIM_0							= 0x0,
	TLF_WKTIM_EVENT_DETECTED			= 0x8,
}tlf_wktim_t;

typedef enum{
	TLF_COMON_0							= 0x0,
	TLF_COMON_EVENT_DETECTED			= 0x4,
}tlf_cmon_t;

typedef enum{
	TLF_ENA_0							= 0x0,
	TLF_ENA_EVENT_DETECTED				= 0x2,
}tlf_ena_t;

typedef enum{
	TLF_WAK_0							= 0x0,
	TLF_WAK_EVENT_DETECTED				= 0x1,
}tlf_wak_t;

/*!
 * @brief  SPISF Register macros.  					0x1F
 */
typedef enum{
	TLF_LOCK_0							= 0x0,
	TLF_LOCK_EVENT_DETECTED				= 0x10,
}tlf_lock_t;

typedef enum{
	TLF_DURE_0							= 0x0,
	TLF_DURE_EVENT_DETECTED				= 0x8,
}tlf_dure_t;

typedef enum{
	TLF_ADDRE_0							= 0x0,
	TLF_ADDRE_EVENT_DETECTED			= 0x4,
}tlf_addre_t;

typedef enum{
	TLF_LENE_0							= 0x0,
	TLF_LENE_EVENT_DETECTED				= 0x2,
}tlf_lene_t;

typedef enum{
	TLF_PARE_0							= 0x0,
	TLF_PARE_EVENT_DETECTED				= 0x1,
}tlf_pare_t;

/*!
 * @brief  MONSF0 Register macros.  					0x20
 */
typedef enum{
	TLF_TRK2SG_0						= 0x0,
	TLF_TRK2SG_EVENT_DETECTED			= 0x80,
}tlf_trk2sg_t;

typedef enum{
	TLF_TRK1SG_0						= 0x0,
	TLF_TRK1SG_EVENT_DETECTED			= 0x40,
}tlf_trk1sg_t;

typedef enum{
	TLF_VREFSG_0						= 0x0,
	TLF_VREFSG_EVENT_DETECTED			= 0x20,
}tlf_vrefsg_t;

typedef enum{
	TLF_COMSG_0							= 0x0,
	TLF_COMSG_EVENT_DETECTED			= 0x10,
}tlf_comsg_t;

typedef enum{
	TLF_VCORESG_0						= 0x0,
	TLF_VCORESG_EVENT_DETECTED			= 0x8,
}tlf_vcoresg_t;

typedef enum{
	TLF_STBYSG_0						= 0x0,
	TLF_STBYSG_EVENT_DETECTED			= 0x4,
}tlf_stbsg_t;

typedef enum{
	TLF_UCSG_0							= 0x0,
	TLF_UCSG_EVENT_DETECTED				= 0x2,
}tlf_ucsg_t;

typedef enum{
	TLF_PREGSG_0						= 0x0,
	TLF_PREGSG_EVENT_DETECTED			= 0x1,
}tlf_pregsg_t;

/*!
 * @brief  MONSF1 Register macros.  					0x21
 */
typedef enum{
	TLF_TRK2OV_0						= 0x0,
	TLF_TRK2OV_EVENT_DETECTED			= 0x80,
}tlf_trk2ov_t;

typedef enum{
	TLF_TRK1OV_0						= 0x0,
	TLF_TRK1OV_EVENT_DETECTED			= 0x40,
}tlf_trk1ov_t;

typedef enum{
	TLF_VREFOV_0						= 0x0,
	TLF_VREFOV_EVENT_DETECTED			= 0x20,
}tlf_vrefov_t;

typedef enum{
	TLF_COMOV_0							= 0x0,
	TLF_COMOV_EVENT_DETECTED			= 0x10,
}tlf_comov_t;

typedef enum{
	TLF_VCOREOV_0						= 0x0,
	TLF_VCOREOV_EVENT_DETECTED			= 0x8,
}tlf_vcoreov_t;

typedef enum{
	TLF_STBYOV_0						= 0x0,
	TLF_STBYOV_EVENT_DETECTED			= 0x4,
}tlf_stbov_t;

typedef enum{
	TLF_UCOV_0							= 0x0,
	TLF_UCOV_EVENT_DETECTED				= 0x2,
}tlf_ucov_t;

typedef enum{
	TLF_PREGOV_0						= 0x0,
	TLF_PREGOV_EVENT_DETECTED			= 0x1,
}tlf_pregov_t;


/*!
 * @brief  MONSF2 Register macros.  					0x22
 */
typedef enum{
	TLF_TRK2UV_0						= 0x0,
	TLF_TRK2UV_EVENT_DETECTED			= 0x80,
}tlf_trk2uv_t;

typedef enum{
	TLF_TRK1UV_0						= 0x0,
	TLF_TRK1UV_EVENT_DETECTED			= 0x40,
}tlf_trk1uv_t;

typedef enum{
	TLF_VREFUV_0						= 0x0,
	TLF_VREFUV_EVENT_DETECTED			= 0x20,
}tlf_vrefuv_t;

typedef enum{
	TLF_COMUV_0							= 0x0,
	TLF_COMUV_EVENT_DETECTED			= 0x10,
}tlf_comuv_t;

typedef enum{
	TLF_VCOREUV_0						= 0x0,
	TLF_VCOREUV_EVENT_DETECTED			= 0x8,
}tlf_vcoreuv_t;

typedef enum{
	TLF_STBYUV_0						= 0x0,
	TLF_STBYUV_EVENT_DETECTED			= 0x4,
}tlf_stbuv_t;

typedef enum{
	TLF_UCUV_0							= 0x0,
	TLF_UCUV_EVENT_DETECTED				= 0x2,
}tlf_ucuv_t;

typedef enum{
	TLF_PREGUV_0						= 0x0,
	TLF_PREGUV_EVENT_DETECTED			= 0x1,
}tlf_preguv_t;

/*!
 * @brief  MONSF3 Register macros.  					0x23
 */
typedef enum{
	TLF_BIASHI_0						= 0x0,
	TLF_BIASHI_EVENT_DETECTED			= 0x80,
}tlf_biashi_t;

typedef enum{
	TLF_BIASLOW_0						= 0x0,
	TLF_BIASLOW_EVENT_DETECTED			= 0x40,
}tlf_biaslow_t;

typedef enum{
	TLF_BG12OV_0						= 0x0,
	TLF_BAG12OV_EVENT_DETECTED			= 0x20,
}tlf_bg12ov_t;

typedef enum{
	TLF_BG12UV_0						= 0x0,
	TLF_BG12UV_EVENT_DETECTED			= 0x10,
}tlf_bg12uv_t;

typedef enum{
	TLF_VBATOV_0						= 0x0,
	TLF_VBATOV_EVENT_DETECTED			= 0x1,
}tlf_vbatov_t;


/*!
 * @brief  OTFAIL Register macros.  					0x24
 */
typedef enum{
	TLF_MON_OV_TEMP_0					= 0x0,
	TLF_MON_OV_TEMP_EVENT_DETECTED		= 0x80,
}tlf_mon_ov_temp_t;

typedef enum{
	TLF_COM_0							= 0x0,
	TLF_COM_EVENT_DETECTED				= 0x10,
}tlf_com_t;

typedef enum{
	TLF_UC_0							= 0x0,
	TLF_UC_EVENT_DETECTED				= 0x2,
}tlf_uc_t;

typedef enum{
	TLF_PREG_0							= 0x0,
	TLF_PREG_EVENT_DETECTED				= 0x1,
}tlf_preg_t;


/*!
 * @brief  OTWRNSG Register macros.  					0x25
 */
typedef enum{
	TLF_VREF_0							= 0x0,
	TLF_VREF_EVENT_DETECTED				= 0x20,
}tlf_vref_t;

typedef enum{
	TLF_COM_WARNING_0					= 0x0,
	TLF_COM_WARNING_EVENT_DETECTED		= 0x10,
}tlf_com_warning_t;

typedef enum{
	TLF_STDBY_0							= 0x0,
	TLF_STDBY_EVENT_DETECTED			= 0x4,
}tlf_stdby_t;

typedef enum{
	TLF_UC_WARNING_0					= 0x0,
	TLF_UC_WARNING_EVENT_DETECTED		= 0x2,
}tlf_uc_warning_t;

typedef enum{
	TLF_PREG_WARNING_0					= 0x0,
	TLF_PREG_WARNING_EVENT_DETECTED		= 0x1,
}tlf_preg_warning_t;


/*!
 * @brief  VMONSTAT Register macros.  					0x26
 */

/*!
 * @brief  DEVSTAT Register macros.  					0x27
 */

/*!
 * @brief  PROTSTAT Register macros.  					0x28
 */
typedef enum{
	TLF_KEY4_NOT_VALID					= 0x0,
	TLF_KEY4_VALID						= 0x80,
}tlf_protstat_key4ok_t;

typedef enum{
	TLF_KEY3_NOT_VALID					= 0x0,
	TLF_KEY3_VALID						= 0x40,
}tlf_protstat_key3ok_t;

typedef enum{
	TLF_KEY2_NOT_VALID					= 0x0,
	TLF_KEY2_VALID						= 0x20,
}tlf_protstat_key2ok_t;

typedef enum{
	TLF_KEY1_NOT_VALID					= 0x0,
	TLF_KEY1_VALID						= 0x10,
}tlf_protstat_key1ok_t;

typedef enum{
	TLF_UNLOCKED						= 0x0,
	TLF_LOCKED							= 0x1,
}tlf_protstat_lock_t;

/*!
 * @brief  WWDSTAT Register macros.  					0x29
 */

/*!
 * @brief  FWDSTAT0 Register macros.  					0x2A
 */

/*!
 * @brief  FWDSTAT1 Register macros.  					0x2B
 */



#endif /* 0_SRC_APPSW_TRICORE_CHIP_TLF35584_TLF35584_STATUS_REG_H_ */
