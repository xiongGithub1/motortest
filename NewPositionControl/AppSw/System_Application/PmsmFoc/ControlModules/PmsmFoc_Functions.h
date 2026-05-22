/*
 * PmsmFoc_Functions.h
 *
 *  Created on: 2023
 *      Author: zhaopinyong
 */

#ifndef _PMSMFOC_FUNCTIONS_H_
#define _PMSMFOC_FUNCTIONS_H_



#include "Ifx_Types.h"
#include "StdReal.h"
#include "PID.h"
#include "Ifx_RampF32.h"
#include "MotorControl.h"
#include "PmsmFoc_Inverter.h"
#include "PmsmFoc_Motor.h"
#include "PmsmFoc_SpdControl.h"
#include "TPIC7218.h"
#include "hal3930.h"
#include "tle5012b.h"
#include "fpt183.h"
#include "TAS2143.h"
#include "SENT.h"
#define MAXFLOAT	3.40282347e+38F

#define M_E		2.7182818284590452354
#define M_LOG2E		1.4426950408889634074
#define M_LOG10E	0.43429448190325182765
#define M_LN2		0.69314718055994530942
#define M_LN10		2.30258509299404568402
#define M_PI		3.14159265358979323846
#define M_TWOPI     6.283185307178
#define M_PI_2		1.57079632679489661923
#define M_PI_4		0.78539816339744830962
#define M_3PI_4		2.3561944901923448370E0
#define M_SQRTPI        1.77245385090551602792981
#define M_1_PI		0.31830988618379067154
#define M_2_PI		0.63661977236758134308
#define M_2_SQRTPI	1.12837916709551257390
#define M_SQRT2		1.41421356237309504880
#define M_SQRT1_2	0.70710678118654752440
#define M_LN2LO         1.9082149292705877000E-10
#define M_LN2HI         6.9314718036912381649E-1
#define M_SQRT3	1.73205080756887719000
#define M_IVLN10        0.43429448190325182765 /* 1 / log(10) */
#define M_LOG2_E        _M_LOG2_E
#define M_INVLN2        1.4426950408889633870E0  /* 1 / log(2) */

#define pi2_to_Q10  162.815506783


typedef enum StateMachine
{
    StateMachine_calibration = 0,
    StateMachine_focClosedLoop,
    StateMachine_enableInverter,
    StateMachine_vfOpenLoop,
    StateMachine_tuneCurrentRegulators,
    StateMachine_prePositioning,
    StateMachine_motorIdle,
    StateMachine_motorStop,
    StateMachine_motorHold,
	StateMachine_motorFaulit,
    StateMachine_identifyMotorParameters,
    StateMachine_ifOpenLoop,
    StateMachine_dtcClosedLoop,
	StateMachine_test,
}StateMachine;

typedef enum ControlScheme
{
    ControlScheme_speed = 0,
    ControlScheme_current,
    ControlScheme_torque,
    ControlScheme_voltage,
}ControlScheme;
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/** @brief Interfaces information.
 */
typedef struct
{
    uint32 running;                             /**< \brief 1 = the motor is running. 0 = the motor is stopped. */
    uint32 start;                               /**< \brief 1 = request to start. 0 = no effect */
    uint32 stop;                                /**< \brief 1 = request to stop. 0 = no effect  */
    uint32 demo;                                /**< \brief 1 = request to start demo. 0 = no effect  */
    sint32 motorTargetSpeed;                    /**< @brief Target speed reference in rpm */
    uint32 hadEmergency;                        /**< \brief 1 = an emergency event occurred. 0 = nothing*/
} Interfaces;

typedef struct
{
    float32   amplitude;                        /**< \brief Vector amplitude in open loop mode. Range=[0,1] */
    uint32    electricalAngleDelta;             /**< \brief Delta angle added. Format Q16.16 */
    uint32    electricalAngle;                  /**< \brief Open loop electrical angle. */
    CplxStdReal AngleCosSin;                    /**< \brief sin(angle) and cos(angle) values */
    CplxStdReal  modulationIndex;               /**< \brief Modulation Index */
} OpenLoop;

typedef struct
{
    sint32  TAS2143AngleSum; 					/**< \brief mechanical cycle integral */
    sint32  TAS2143Angle;  						/**< \brief 5 poles is 5120 with one mechanical cycle*/
} NumberOfTurns;

typedef struct
{
	sint16 electricalAngle;                     /**< \brief Rotor angle is 10bit format. */
	sint16 electricalAngleSpeed;
	sint16 electricalAngleOld;
	sint16 electricalAngleDiff;
	sint16 HF_TAS2143_Diff;
	sint16 electricalAngleStartDiff;
	sint16 electricalAngleCompensation;
	sint32 electricalAngleIntergral;
	sint32 electricalAngleNeed;
	sint32 electricalAngleNeedSum;
	sint32 electricalAngleNeedMax;

	float  ObserverAngle;
}Angle;

typedef struct
{
    float32 measSpeedRPM;               /**< @brief Speed acquired from position sensor */
    float32 refSpeedRPM;                /**< @brief Speed reference in rpm */
    float32 maxSpeedRPM;                /**< @brief Absolute value of the max allowed speed reference in rpm. Range=[0, +INF] */
    float32 RefIq;
    boolean enabled;                 	/**< @brief Speed control enable flag. TRUE: the speed control is enabled. FALSE the speed control is disabled */
} SpeedControl;

typedef struct
{
    float32  fbk_Turns;
    float32  ref_Turns;
    boolean	 startFlag;
    boolean  enabled;                 	/**< @brief Speed control enable flag. TRUE: the speed control is enabled. FALSE the speed control is disabled */
} PositionControl;

typedef struct
{
	boolean	 startFlag;
    boolean enabled;                 	/**< @brief Speed control enable flag. TRUE: the speed control is enabled. FALSE the speed control is disabled */
} PressureControl;

/* Flux Weakening Control Mode */
typedef enum
{
    FwMode_MTPA = 0,            /* Maximum Torque Per Ampere - low speed */
    FwMode_Enable,              /* Flux weakening enabled - constant power */
    FwMode_MTPV,                /* Maximum Torque Per Volt - high speed */
    FwMode_MaxCurrent           /* Maximum current limited */
} FwControlMode;

typedef struct
{
    /* Control Parameters */
    float32 Kp;                     /* Flux weakening PI controller Kp */
    float32 Ki;                     /* Flux weakening PI controller Ki */
    float32 Ki_Integral;            /* Integral term for Ki calculation */
    
    /* Voltage Limits */
    float32 Vdc;                    /* DC bus voltage */
    float32 Vmax;                   /* Maximum voltage (Vdc * 0.577 * utilization) */
    float32 Vs_ref;                 /* Voltage magnitude reference */
    float32 Vs_fbk;                 /* Voltage magnitude feedback */
    float32 Vs_err;                 /* Voltage error */
    
    /* Current References */
    float32 Id_ref;                 /* D-axis current reference (negative for FW) */
    float32 Iq_ref;                 /* Q-axis current reference */
    float32 Id_ref_fw;              /* Flux weakening Id reference */
    
    /* Current Limits */
    float32 Is_max;                 /* Maximum stator current */
    float32 Id_max;                 /* Maximum d-axis current (typically 0 or negative) */
    float32 Id_min;                 /* Minimum d-axis current (most negative allowed) */
    
    /* Operating Point */
    float32 Iq_max_fw;              /* Maximum q-axis current under flux weakening */
    float32 angleMTPA;              /* Current vector angle for MTPA trajectory */
    float32 angleMTPV;              /* Current vector angle for MTPV trajectory */
    
    /* Speed Thresholds */
    float32 speedRPM;               /* Current mechanical speed [r/min] */
    float32 baseSpeedRPM;           /* Base speed where MTPA hits voltage limit */
    float32 cornerSpeedRPM;         /* Corner speed where MTPV starts */
    
    /* Status */
    FwControlMode mode;             /* Current control mode */
    boolean fwActive;               /* Flux weakening active flag */
    float32 fwDepth;                /* Flux weakening depth (0.0 ~ 1.0) */
    
} FluxWeakeningControl;

typedef struct
{
	CplxStdReal		idqMaxIntergral;
	CplxStdReal		idqIntergral;
	CplxStdReal 	idqMax;
	CplxStdReal		vdqMax;
	CplxStdReal	 	idqMeas;
	CplxStdReal	 	vdqMeas;
	uint8			falutCount;
	T3Phase  		bemf;
} FocMonitor;


typedef struct
{
    T3Phase  iPhaseMeas;                        /**< \brief Current of motor phase U, V and W */
    CplxStdReal idqRef;                         /**< \brief Reference DQ-axis values of current space vector */
    CplxStdReal idqMeas;                        /**< \brief Measured DQ-axis values of current space vector */
    CplxStdReal idqError;                       /**< \brief Difference between DQ-axis measured and reference values of current space vector */
    CplxStdReal vdqRef;                         /**< \brief Reference DQ-axis values of voltage space vector */
    CplxStdReal iab;                            /**< \brief Alpha/Beta values of current space vector */
    CplxStdReal vabRef;                         /**< \brief Reference Alpha/Beta values of voltage space vector */
    CplxStdReal vabBemf;						/**< \brief Reconstruction Alpha/Beta values of voltage space vector with TLE9180 SHx*/

    CurrentPIDDef 	piId;						/**< \brief PI controller for the direct current */
    CurrentPIDDef 	piIq;						/**< \brief PI controller for the quadrature current */
    SpeedPIDDef 	piSpeed;
    PositionPIDDef 	piPosition;
    PressurePIDDef  piPressure;

    float32 vdc;
    float32 vdcMax;
    float32 Tpwm;
    float32 tle9183_gain;
    FocMonitor focMonitor;

    Angle angle;

    NumberOfTurns Turns;

    SpeedControl speedControl;                  /**< \brief Speed control object */
    PositionControl positionControl;			/**< \brief Position control object */
    PressureControl pressureControl;			/**< \brief Pressure control object */

    float32 DisTimer;

    float cos;
    float sin;

} PmsmFoc;

typedef struct
{
    uint32 state;                               /**< \brief Motor state (e.g.: V/f, FOC) */
    boolean RotorZeroPositionInitialized;
    uint32  RotorZeroDelayLoop;
    uint8 	HFI_EnFlag;
} ControlParameters;

typedef struct
{
    boolean    swapped;                         /**< \brief if true and in @ref DIAG mode, the phases A and B are swapped (FALSE: ABC; TRUE: ACB)  */
    uint16     rotate;                          /**< \brief range[0,2] (for Swapped=FALSE => 0: ABC; 1: CAB, 2: BCA. for Swapped=TRUE => 0: ACB; 1: BAC, 2: CBA.)  */
    boolean    focControlEnabled;               /**< \brief Specifies if the F.O.C. is enabled or disabled */
    boolean    encoderEnabled;                  /**< \brief Specifies if the position sensor is enabled */
    uint16     maxTurn;                         /**< \brief Specifies that the control should stop after the MaxTurn have been detected. In @ref DIAG mode only. */
    sint32     electricalAngleOffset;
    sint32     electricalAngleSensor;
    boolean    encCalStatus;
}Diagnostic;

typedef struct
{
	uint32				ReadData[10][2];			/**< \brief One page is 64bits or 8 bytes */
	uint32				WriteData[10][2];
	uint32				addressOffsetPage;

}DFlash;

typedef struct
{
    Interfaces          interface;              /**< \brief Interface parameters object */
    ControlParameters   controlParameters;      /**< \brief Control parameters object */
    Diagnostic          diagnostic;             /**< \brief Diagnostic object */
    Inverter            inverter;               /**< \brief Inverter object */
    PmsmFoc             pmsmFoc;                /**< \brief FOC object */
    OpenLoop            openLoop;               /**< \brief Open loop object */
    MotorParameters     motor;                  /**< \brief Motor parameters object */
    Hal3930 			hal3930;
    WheelSpeed 			wheelSpeed;
    DFlash				dflash;
    Tle5012 			tle5012;
    PhaseCurrentSense   phaseCurrentSense;      /**< \brief Phase current sense object */
    FPT183Sense         fptSense;               /**< \brief PFT183 sense object */
    Fpt183				fpt183;
    TAS2143             tas2143;
    TempBatterySense    tempBatterySense;       /**< \brief Temperature and battery voltage sense object */
    App_Sent            motorSentPressure;
    App_Sent            displacementSentPressure;
    FluxWeakeningControl fwControl;             /**< \brief Flux weakening control object */

//    struct MotorControl		*pNext;
} MotorControl;

extern MotorControl g_motorControl;


/******************************************************************************/
/*-------------------------Global Function Prototypes-------------------------*/
/******************************************************************************/
IFX_EXTERN void PmsmFoc_tuneCurrentRegulator(MotorControl* const motorCtrl);
IFX_EXTERN void PmsmFoc_tuneCurrentRegulator_HF_SIN(MotorControl* const motorCtrl);
IFX_EXTERN void PmsmFoc_tuneCurrentRegulator_HF_Pulse(MotorControl* const motorCtrl);
void MTPA(MotorControl* const motorCtrl);
void current_feedforword(MotorControl* const motorCtrl);
#endif /* PMSMFOC_FUNCTIONS_H_ */
