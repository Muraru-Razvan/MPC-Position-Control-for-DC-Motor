/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: test.h
 *
 * Code generated for Simulink model 'test'.
 *
 * Model version                  : 1.35
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Wed Jul 16 13:55:58 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef test_h_
#define test_h_
#ifndef test_COMMON_INCLUDES_
#define test_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_extmode.h"
#include "sysran_types.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#include "ext_mode.h"
#include "main.h"
#endif                                 /* test_COMMON_INCLUDES_ */

#include "test_types.h"
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetRTWExtModeInfo
#define rtmGetRTWExtModeInfo(rtm)      ((rtm)->extModeInfo)
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

/* Block signals (default storage) */
typedef struct {
  uint64_T countstorad;                /* '<Root>/counts to rad' */
  real_T Step1;                        /* '<Root>/Step1' */
  real_T radtocounts;                  /* '<Root>/rad to counts' */
  real_T umin_scale1;                  /* '<S14>/umin_scale1' */
  real_T Clock;                        /* '<Root>/Clock' */
  real_T xk1[3];                       /* '<S34>/optimizer' */
  real_T u;                            /* '<S34>/optimizer' */
  uint32_T Encoder;                    /* '<S2>/Encoder' */
  boolean_T iAout;                     /* '<S34>/optimizer' */
} B_test_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  stm32cube_blocks_PWMOutput_te_T obj; /* '<S13>/PWM Output' */
  stm32cube_blocks_EncoderBlock_T obj_p;/* '<S2>/Encoder' */
  real_T last_mv_DSTATE;               /* '<S14>/last_mv' */
  real_T last_x_PreviousInput[3];      /* '<S14>/last_x' */
  struct {
    void *LoggedData[2];
  } Scope3_PWORK;                      /* '<Root>/Scope3' */

  struct {
    void *LoggedData;
  } Scope_PWORK;                       /* '<S2>/Scope' */

  boolean_T Memory_PreviousInput;      /* '<S14>/Memory' */
} DW_test_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T MathFunction;           /* '<S14>/Math Function' */
  const real_T MathFunction1;          /* '<S14>/Math Function1' */
  const real_T MathFunction2;          /* '<S14>/Math Function2' */
} ConstB_test_T;

/* Real-time Model Data Structure */
struct tag_RTM_test_T {
  const char_T *errorStatus;
  RTWExtModeInfo *extModeInfo;
  RTWSolverInfo solverInfo;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    uint32_T checksums[4];
  } Sizes;

  /*
   * SpecialInfo:
   * The following substructure contains special information
   * related to other components that are dependent on RTW.
   */
  struct {
    const void *mappingInfo;
  } SpecialInfo;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    time_T stepSize0;
    uint32_T clockTick1;
    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block signals (default storage) */
extern B_test_T test_B;

/* Block states (default storage) */
extern DW_test_T test_DW;
extern const ConstB_test_T test_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void test_initialize(void);
extern void test_step(void);
extern void test_terminate(void);

/* Real-time Model object */
extern RT_MODEL_test_T *const test_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S14>/Constant' : Unused code path elimination
 * Block '<S14>/Floor' : Unused code path elimination
 * Block '<S14>/Floor1' : Unused code path elimination
 * Block '<S15>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S16>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S17>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S18>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S19>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S20>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S21>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S22>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S23>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S24>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S25>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S26>/Matrix Dimension Check' : Unused code path elimination
 * Block '<S27>/Vector Dimension Check' : Unused code path elimination
 * Block '<S28>/Vector Dimension Check' : Unused code path elimination
 * Block '<S29>/Vector Dimension Check' : Unused code path elimination
 * Block '<S30>/Vector Dimension Check' : Unused code path elimination
 * Block '<S31>/Vector Dimension Check' : Unused code path elimination
 * Block '<S32>/Vector Dimension Check' : Unused code path elimination
 * Block '<S14>/Min' : Unused code path elimination
 * Block '<S14>/constant' : Unused code path elimination
 * Block '<S33>/Vector Dimension Check' : Unused code path elimination
 * Block '<S14>/umin_scale2' : Unused code path elimination
 * Block '<S14>/umin_scale3' : Unused code path elimination
 * Block '<S14>/umin_scale5' : Unused code path elimination
 * Block '<S14>/ym_zero' : Unused code path elimination
 * Block '<S3>/m_zero' : Unused code path elimination
 * Block '<S3>/p_zero' : Unused code path elimination
 * Block '<S14>/Reshape' : Reshape block reduction
 * Block '<S14>/Reshape1' : Reshape block reduction
 * Block '<S14>/Reshape2' : Reshape block reduction
 * Block '<S14>/Reshape3' : Reshape block reduction
 * Block '<S14>/Reshape4' : Reshape block reduction
 * Block '<S14>/Reshape5' : Reshape block reduction
 * Block '<S14>/ext.mv_scale' : Eliminated nontunable gain of 1
 * Block '<S14>/ext.mv_scale1' : Eliminated nontunable gain of 1
 * Block '<S14>/umin_scale4' : Eliminated nontunable gain of 1
 * Block '<S14>/ymin_scale1' : Eliminated nontunable gain of 1
 * Block '<S14>/ymin_scale2' : Eliminated nontunable gain of 1
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'test'
 * '<S1>'   : 'test/DC Motor1'
 * '<S2>'   : 'test/Encoder Counting2'
 * '<S3>'   : 'test/MPC Controller'
 * '<S4>'   : 'test/DC Motor1/Digital Port Write'
 * '<S5>'   : 'test/DC Motor1/Digital Port Write1'
 * '<S6>'   : 'test/DC Motor1/MATLAB Function'
 * '<S7>'   : 'test/DC Motor1/PWM Output'
 * '<S8>'   : 'test/DC Motor1/Digital Port Write/ECSoC'
 * '<S9>'   : 'test/DC Motor1/Digital Port Write/ECSoC/ECSimCodegen'
 * '<S10>'  : 'test/DC Motor1/Digital Port Write1/ECSoC'
 * '<S11>'  : 'test/DC Motor1/Digital Port Write1/ECSoC/ECSimCodegen'
 * '<S12>'  : 'test/DC Motor1/PWM Output/ECSoC'
 * '<S13>'  : 'test/DC Motor1/PWM Output/ECSoC/ECSimCodegen'
 * '<S14>'  : 'test/MPC Controller/MPC'
 * '<S15>'  : 'test/MPC Controller/MPC/MPC Matrix Signal Check'
 * '<S16>'  : 'test/MPC Controller/MPC/MPC Matrix Signal Check1'
 * '<S17>'  : 'test/MPC Controller/MPC/MPC Matrix Signal Check2'
 * '<S18>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check'
 * '<S19>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check1'
 * '<S20>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check2'
 * '<S21>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check3'
 * '<S22>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check4'
 * '<S23>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check5'
 * '<S24>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check6'
 * '<S25>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check7'
 * '<S26>'  : 'test/MPC Controller/MPC/MPC Preview Signal Check8'
 * '<S27>'  : 'test/MPC Controller/MPC/MPC Scalar Signal Check'
 * '<S28>'  : 'test/MPC Controller/MPC/MPC Scalar Signal Check1'
 * '<S29>'  : 'test/MPC Controller/MPC/MPC Scalar Signal Check2'
 * '<S30>'  : 'test/MPC Controller/MPC/MPC Vector Signal Check'
 * '<S31>'  : 'test/MPC Controller/MPC/MPC Vector Signal Check1'
 * '<S32>'  : 'test/MPC Controller/MPC/MPC Vector Signal Check6'
 * '<S33>'  : 'test/MPC Controller/MPC/moorx'
 * '<S34>'  : 'test/MPC Controller/MPC/optimizer'
 * '<S35>'  : 'test/MPC Controller/MPC/optimizer/optimizer'
 */
#endif                                 /* test_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
