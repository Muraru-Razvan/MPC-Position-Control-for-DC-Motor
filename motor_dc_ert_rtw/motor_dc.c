/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: motor_dc.c
 *
 * Code generated for Simulink model 'motor_dc'.
 *
 * Model version                  : 1.35
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Wed Jul 16 13:29:12 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "motor_dc.h"
#include "motor_dc_types.h"
#include <math.h>
#include "motor_dc_private.h"
#include "rtwtypes.h"
#include "stm_timer_ll.h"

/* Block signals (default storage) */
B_motor_dc_T motor_dc_B;

/* Block states (default storage) */
DW_motor_dc_T motor_dc_DW;

/* Real-time model */
static RT_MODEL_motor_dc_T motor_dc_M_;
RT_MODEL_motor_dc_T *const motor_dc_M = &motor_dc_M_;

/* Forward declaration for local functions */
static void motor_dc_SystemCore_setup(stm32cube_blocks_EncoderBlock_T *obj);
static void motor_dc_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_mo_T *obj);
real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

static void motor_dc_SystemCore_setup(stm32cube_blocks_EncoderBlock_T *obj)
{
  uint8_T ChannelInfo;
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;

  /* Start for MATLABSystem: '<S2>/Encoder' */
  obj->isInitialized = 1;
  b.PeripheralPtr = TIM3;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<S2>/Encoder' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  ChannelInfo = ENABLE_CH;

  /* Start for MATLABSystem: '<S2>/Encoder' */
  enableTimerChannel1(obj->TimerHandle, ChannelInfo);
  enableTimerChannel2(obj->TimerHandle, ChannelInfo);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<S2>/Encoder' */
    enableCounter(obj->TimerHandle, false);
  }

  obj->isSetupComplete = true;
}

static void motor_dc_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_mo_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;

  /* Start for MATLABSystem: '<S13>/PWM Output' */
  b.PeripheralPtr = TIM1;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<S13>/PWM Output' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel1(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<S13>/PWM Output' */
    enableCounter(obj->TimerHandle, false);
  }
}

/* Model step function */
void motor_dc_step(void)
{
  GPIO_TypeDef * portNameLoc;
  real_T rseq[20];
  real_T f[5];
  real_T zopt[5];
  real_T b_Kr;
  real_T xest_idx_0;
  real_T xest_idx_1;
  real_T xest_idx_2;
  real_T xk;
  real_T xk_idx_0;
  real_T xk_idx_1;
  real_T y_innov;
  int32_T INA1;
  int32_T INA2;
  uint32_T C1_DC;
  static const real_T b_Kx[15] = { 2.2004460329979557E-5, 8.235586597977928E-13,
    1.6457236813447553E-33, 1.9907947639524168E-5, -3.343936827232171E-19,
    1.4889875233944936E-33, 1.7916307546327349E-5, -3.0094011546040838E-19,
    1.3400255458185273E-33, 1.60295400503891E-5, -2.6924809261438417E-19,
    1.198907369707759E-33, 1.424764515170942E-5, -2.3931761418514446E-19,
    1.0656329950621889E-33 };

  static const real_T b_Ku1[5] = { 78.997874238192821, 73.219781004255765,
    67.469179492454487, 61.773561424924686, 56.160418523802136 };

  static const real_T b_Kr_0[100] = { -0.16432129302791049, -0.33012757196737186,
    -0.49593385090683317, -0.66174012984629449, -0.8275464087857558,
    -0.99335268772521712, -1.1591589666646784, -1.3249652456041399,
    -1.4907715245436013, -1.6565778034830627, -1.8223840824225241,
    -1.9881903613619856, -2.1539966403014468, -2.319802919240908,
    -2.4856091981803692, -2.6514154771198304, -2.8172217560592916,
    -2.9830280349987528, -3.148834313938214, -3.3146405928776752, -0.0,
    -0.16432129302791049, -0.33012757196737186, -0.49593385090683317,
    -0.66174012984629449, -0.8275464087857558, -0.99335268772521712,
    -1.1591589666646784, -1.3249652456041399, -1.4907715245436013,
    -1.6565778034830627, -1.8223840824225241, -1.9881903613619856,
    -2.1539966403014468, -2.319802919240908, -2.4856091981803692,
    -2.6514154771198304, -2.8172217560592916, -2.9830280349987528,
    -3.148834313938214, -0.0, -0.0, -0.16432129302791049, -0.33012757196737186,
    -0.49593385090683317, -0.66174012984629449, -0.8275464087857558,
    -0.99335268772521712, -1.1591589666646784, -1.3249652456041399,
    -1.4907715245436013, -1.6565778034830627, -1.8223840824225241,
    -1.9881903613619856, -2.1539966403014468, -2.319802919240908,
    -2.4856091981803692, -2.6514154771198304, -2.8172217560592916,
    -2.9830280349987528, -0.0, -0.0, -0.0, -0.16432129302791049,
    -0.33012757196737186, -0.49593385090683317, -0.66174012984629449,
    -0.8275464087857558, -0.99335268772521712, -1.1591589666646784,
    -1.3249652456041399, -1.4907715245436013, -1.6565778034830627,
    -1.8223840824225241, -1.9881903613619856, -2.1539966403014468,
    -2.319802919240908, -2.4856091981803692, -2.6514154771198304,
    -2.8172217560592916, -0.0, -0.0, -0.0, -0.0, -0.16432129302791049,
    -0.33012757196737186, -0.49593385090683317, -0.66174012984629449,
    -0.8275464087857558, -0.99335268772521712, -1.1591589666646784,
    -1.3249652456041399, -1.4907715245436013, -1.6565778034830627,
    -1.8223840824225241, -1.9881903613619856, -2.1539966403014468,
    -2.319802919240908, -2.4856091981803692, -2.6514154771198304 };

  static const real_T b_Hinv[25] = { 1.5884738872302664, -1.3956541942320946,
    -0.6089257332296637, -0.0418432665791558, 0.37348088486326908,
    -1.3956541942320946, 2.7561546008032591, -0.83100484101837324,
    -0.44672761389398574, -0.13424468591028257, -0.6089257332296637,
    -0.83100484101837324, 2.981448635726458, -0.86444365932571121,
    -0.68827954419553572, -0.0418432665791558, -0.44672761389398574,
    -0.86444365932571121, 2.742434290464046, -1.3365523739175071,
    0.37348088486326908, -0.13424468591028257, -0.68827954419553572,
    -1.3365523739175071, 1.9450185639047988 };

  static const real_T c_a[9] = { 1.0, 2.8421709430404007E-14, 0.0,
    -1.6796994284801604E-14, 0.0, 2.8421709430404007E-14, 7.4793622645376948E-29,
    0.0, 0.0 };

  static const int32_T d_a[3] = { 262144, 0, 0 };

  static const real_T e_a[3] = { 241337.75947981779, 6.8592316745201991E-9,
    1.375000145347322E-19 };

  /* MATLABSystem: '<S2>/Encoder' */
  motor_dc_B.Encoder = getTimerCounterValue(motor_dc_DW.obj_p.TimerHandle);

  /* Step: '<Root>/Step1' */
  if (motor_dc_M->Timing.t[0] < 1.0) {
    /* Step: '<Root>/Step1' */
    motor_dc_B.Step1 = 0.0;
  } else {
    /* Step: '<Root>/Step1' */
    motor_dc_B.Step1 = 18.849555921538759;
  }

  /* End of Step: '<Root>/Step1' */

  /* Gain: '<Root>/rad to counts' */
  motor_dc_B.radtocounts = 155.90563577373121 * motor_dc_B.Step1;

  /* MATLAB Function: '<S34>/optimizer' incorporates:
   *  Memory: '<S14>/Memory'
   *  Memory: '<S14>/last_x'
   *  UnitDelay: '<S14>/last_mv'
   */
  motor_dc_B.iAout = motor_dc_DW.Memory_PreviousInput;
  for (INA2 = 0; INA2 < 20; INA2++) {
    rseq[INA2] = motor_dc_B.radtocounts;
  }

  xk_idx_0 = motor_dc_DW.last_x_PreviousInput[0];
  xk_idx_1 = motor_dc_DW.last_x_PreviousInput[1];
  xk = motor_dc_DW.last_x_PreviousInput[2];
  y_innov = (real_T)motor_dc_B.Encoder - ((6.2683598719753451E-7 *
    motor_dc_DW.last_x_PreviousInput[0] + 199311.43516036621 *
    motor_dc_DW.last_x_PreviousInput[1]) + 176.33994227569062 *
    motor_dc_DW.last_x_PreviousInput[2]);
  xest_idx_0 = 241337.7594798177 * y_innov + motor_dc_DW.last_x_PreviousInput[0];
  xest_idx_1 = 5.8215726441773642E-9 * y_innov +
    motor_dc_DW.last_x_PreviousInput[1];
  xest_idx_2 = 0.0 * y_innov + motor_dc_DW.last_x_PreviousInput[2];
  for (INA2 = 0; INA2 < 5; INA2++) {
    b_Kr = 0.0;
    for (INA1 = 0; INA1 < 20; INA1++) {
      b_Kr += b_Kr_0[20 * INA2 + INA1] * rseq[INA1];
    }

    f[INA2] = (((b_Kx[3 * INA2 + 1] * xest_idx_1 + b_Kx[3 * INA2] * xest_idx_0)
                + b_Kx[3 * INA2 + 2] * xest_idx_2) + b_Kr) + b_Ku1[INA2] *
      motor_dc_DW.last_mv_DSTATE;
    zopt[INA2] = 0.0;
  }

  for (INA2 = 0; INA2 < 5; INA2++) {
    xest_idx_0 = zopt[INA2];
    for (INA1 = 0; INA1 < 5; INA1++) {
      xest_idx_0 -= b_Hinv[5 * INA1 + INA2] * f[INA1];
    }

    zopt[INA2] = xest_idx_0;
  }

  motor_dc_B.u = motor_dc_DW.last_mv_DSTATE + zopt[0];
  for (INA1 = 0; INA1 < 3; INA1++) {
    motor_dc_B.xk1[INA1] = (((c_a[INA1 + 3] * xk_idx_1 + c_a[INA1] * xk_idx_0) +
      c_a[INA1 + 6] * xk) + (real_T)d_a[INA1] * motor_dc_B.u) + e_a[INA1] *
      y_innov;
  }

  /* End of MATLAB Function: '<S34>/optimizer' */

  /* Gain: '<S14>/umin_scale1' */
  motor_dc_B.umin_scale1 = motor_dc_B.u;

  /* MATLAB Function: '<S1>/MATLAB Function' */
  if (motor_dc_B.umin_scale1 < 0.0) {
    INA1 = 0;
    INA2 = 1;
  } else if (motor_dc_B.umin_scale1 > 0.0) {
    INA1 = 1;
    INA2 = 0;
  } else {
    INA1 = 0;
    INA2 = 0;
  }

  /* End of MATLAB Function: '<S1>/MATLAB Function' */

  /* MATLABSystem: '<S9>/Digital Port Write' */
  portNameLoc = GPIOA;
  if (INA1 != 0) {
    INA1 = 64;
  } else {
    INA1 = 0;
  }

  LL_GPIO_SetOutputPin(portNameLoc, (uint32_T)INA1);
  LL_GPIO_ResetOutputPin(portNameLoc, ~(uint32_T)INA1 & 64U);

  /* End of MATLABSystem: '<S9>/Digital Port Write' */

  /* MATLABSystem: '<S11>/Digital Port Write' */
  portNameLoc = GPIOA;
  if (INA2 != 0) {
    INA1 = 128;
  } else {
    INA1 = 0;
  }

  LL_GPIO_SetOutputPin(portNameLoc, (uint32_T)INA1);
  LL_GPIO_ResetOutputPin(portNameLoc, ~(uint32_T)INA1 & 128U);

  /* End of MATLABSystem: '<S11>/Digital Port Write' */
  /* MATLABSystem: '<S13>/PWM Output' incorporates:
   *  Abs: '<S1>/Abs'
   */
  xk_idx_0 = rt_roundd_snf(fabs(motor_dc_B.umin_scale1));
  if (xk_idx_0 < 4.294967296E+9) {
    C1_DC = (uint32_T)xk_idx_0;
  } else {
    C1_DC = MAX_uint32_T;
  }

  C1_DC = checkFrequencyAndDutyCycleLimits(motor_dc_DW.obj.TimerHandle, C1_DC);
  setDutyCycleChannel1(motor_dc_DW.obj.TimerHandle, C1_DC);

  /* End of MATLABSystem: '<S13>/PWM Output' */

  /* Gain: '<Root>/counts to rad' */
  motor_dc_B.countstorad = 3526208730ULL * motor_dc_B.Encoder;

  /* Clock: '<Root>/Clock' */
  motor_dc_B.Clock = motor_dc_M->Timing.t[0];

  /* Update for Memory: '<S14>/last_x' */
  motor_dc_DW.last_x_PreviousInput[0] = motor_dc_B.xk1[0];
  motor_dc_DW.last_x_PreviousInput[1] = motor_dc_B.xk1[1];
  motor_dc_DW.last_x_PreviousInput[2] = motor_dc_B.xk1[2];

  /* Update for UnitDelay: '<S14>/last_mv' */
  motor_dc_DW.last_mv_DSTATE = motor_dc_B.u;

  /* Update for Memory: '<S14>/Memory' */
  motor_dc_DW.Memory_PreviousInput = motor_dc_B.iAout;

  {                                    /* Sample time: [0.05s, 0.0s] */
    extmodeErrorCode_T errorCode = EXTMODE_SUCCESS;
    extmodeSimulationTime_T extmodeTime = (extmodeSimulationTime_T)
      ((motor_dc_M->Timing.clockTick1) * 0.05);

    /* Trigger External Mode event */
    errorCode = extmodeEvent(1, extmodeTime);
    if (errorCode != EXTMODE_SUCCESS) {
      /* Code to handle External Mode event errors
         may be added here */
    }
  }

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The absolute time is the multiplication of "clockTick0"
   * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
   * overflow during the application lifespan selected.
   */
  motor_dc_M->Timing.t[0] =
    ((time_T)(++motor_dc_M->Timing.clockTick0)) * motor_dc_M->Timing.stepSize0;

  {
    /* Update absolute timer for sample time: [0.05s, 0.0s] */
    /* The "clockTick1" counts the number of times the code of this task has
     * been executed. The resolution of this integer timer is 0.05, which is the step size
     * of the task. Size of "clockTick1" ensures timer will not overflow during the
     * application lifespan selected.
     */
    motor_dc_M->Timing.clockTick1++;
  }
}

/* Model initialize function */
void motor_dc_initialize(void)
{
  /* Registration code */
  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&motor_dc_M->solverInfo,
                          &motor_dc_M->Timing.simTimeStep);
    rtsiSetTPtr(&motor_dc_M->solverInfo, &rtmGetTPtr(motor_dc_M));
    rtsiSetStepSizePtr(&motor_dc_M->solverInfo, &motor_dc_M->Timing.stepSize0);
    rtsiSetErrorStatusPtr(&motor_dc_M->solverInfo, (&rtmGetErrorStatus
      (motor_dc_M)));
    rtsiSetRTModelPtr(&motor_dc_M->solverInfo, motor_dc_M);
  }

  rtsiSetSimTimeStep(&motor_dc_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&motor_dc_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&motor_dc_M->solverInfo, false);
  rtsiSetSolverName(&motor_dc_M->solverInfo,"FixedStepDiscrete");
  rtmSetTPtr(motor_dc_M, &motor_dc_M->Timing.tArray[0]);
  rtmSetTFinal(motor_dc_M, -1);
  motor_dc_M->Timing.stepSize0 = 0.05;

  /* External mode info */
  motor_dc_M->Sizes.checksums[0] = (3827908207U);
  motor_dc_M->Sizes.checksums[1] = (3504378602U);
  motor_dc_M->Sizes.checksums[2] = (3726318365U);
  motor_dc_M->Sizes.checksums[3] = (2167560963U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[7];
    motor_dc_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = &rtAlwaysEnabled;
    systemRan[2] = &rtAlwaysEnabled;
    systemRan[3] = &rtAlwaysEnabled;
    systemRan[4] = &rtAlwaysEnabled;
    systemRan[5] = &rtAlwaysEnabled;
    systemRan[6] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr(motor_dc_M->extModeInfo,
      &motor_dc_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(motor_dc_M->extModeInfo, motor_dc_M->Sizes.checksums);
    rteiSetTPtr(motor_dc_M->extModeInfo, rtmGetTPtr(motor_dc_M));
  }

  /* Start for MATLABSystem: '<S2>/Encoder' */
  motor_dc_DW.obj_p.isInitialized = 0;
  motor_dc_DW.obj_p.matlabCodegenIsDeleted = false;
  motor_dc_SystemCore_setup(&motor_dc_DW.obj_p);

  /* Start for MATLABSystem: '<S13>/PWM Output' */
  motor_dc_DW.obj.matlabCodegenIsDeleted = false;
  motor_dc_DW.obj.isSetupComplete = false;
  motor_dc_DW.obj.isInitialized = 1;
  motor_dc_PWMOutput_setupImpl(&motor_dc_DW.obj);
  motor_dc_DW.obj.isSetupComplete = true;
}

/* Model terminate function */
void motor_dc_terminate(void)
{
  uint8_T ChannelInfo;

  /* Terminate for MATLABSystem: '<S2>/Encoder' */
  if (!motor_dc_DW.obj_p.matlabCodegenIsDeleted) {
    motor_dc_DW.obj_p.matlabCodegenIsDeleted = true;
    if ((motor_dc_DW.obj_p.isInitialized == 1) &&
        motor_dc_DW.obj_p.isSetupComplete) {
      disableCounter(motor_dc_DW.obj_p.TimerHandle);
      disableTimerInterrupts(motor_dc_DW.obj_p.TimerHandle, 0);
      ChannelInfo = ENABLE_CH;
      disableTimerChannel1(motor_dc_DW.obj_p.TimerHandle, ChannelInfo);
      disableTimerChannel2(motor_dc_DW.obj_p.TimerHandle, ChannelInfo);
    }
  }

  /* End of Terminate for MATLABSystem: '<S2>/Encoder' */
  /* Terminate for MATLABSystem: '<S13>/PWM Output' */
  if (!motor_dc_DW.obj.matlabCodegenIsDeleted) {
    motor_dc_DW.obj.matlabCodegenIsDeleted = true;
    if ((motor_dc_DW.obj.isInitialized == 1) && motor_dc_DW.obj.isSetupComplete)
    {
      disableCounter(motor_dc_DW.obj.TimerHandle);
      disableTimerInterrupts(motor_dc_DW.obj.TimerHandle, 0);
      disableTimerChannel1(motor_dc_DW.obj.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<S13>/PWM Output' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
