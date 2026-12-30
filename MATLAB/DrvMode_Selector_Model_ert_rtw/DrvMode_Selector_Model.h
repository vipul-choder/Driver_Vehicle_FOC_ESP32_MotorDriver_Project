/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: DrvMode_Selector_Model.h
 *
 * Code generated for Simulink model 'DrvMode_Selector_Model'.
 *
 * Model version                  : 1.10
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Wed Dec 30 01:14:09 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef DrvMode_Selector_Model_h_
#define DrvMode_Selector_Model_h_
#ifndef DrvMode_Selector_Model_COMMON_INCLUDES_
#define DrvMode_Selector_Model_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                             /* DrvMode_Selector_Model_COMMON_INCLUDES_ */

#include "DrvMode_Selector_Model_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  uint8_T is_active_c1_DrvMode_Selector_M;/* '<Root>/Drive_Mode_Selector_Chart' */
  uint8_T is_c1_DrvMode_Selector_Model;/* '<Root>/Drive_Mode_Selector_Chart' */
  uint8_T is_NEUTRAL;                  /* '<Root>/Drive_Mode_Selector_Chart' */
  uint8_T temporalCounter_i1;          /* '<Root>/Drive_Mode_Selector_Chart' */
} DW_DrvMode_Selector_Model_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  uint8_T DrvModeReq;                  /* '<Root>/DrvModeReq' */
} ExtU_DrvMode_Selector_Model_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  uint8_T DrvMode;                     /* '<Root>/DrvMode' */
  uint8_T LEDStatus;                   /* '<Root>/LEDStatus' */
} ExtY_DrvMode_Selector_Model_T;

/* Real-time Model Data Structure */
struct tag_RTM_DrvMode_Selector_Mode_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_DrvMode_Selector_Model_T DrvMode_Selector_Model_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_DrvMode_Selector_Model_T DrvMode_Selector_Model_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_DrvMode_Selector_Model_T DrvMode_Selector_Model_Y;

/* Model entry point functions */
extern void DrvMode_Selector_Model_initialize(void);
extern void DrvMode_Selector_Model_step(void);
extern void DrvMode_Selector_Model_terminate(void);

/* Real-time Model object */
extern RT_MODEL_DrvMode_Selector_Mod_T *const DrvMode_Selector_Model_M;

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
 * '<Root>' : 'DrvMode_Selector_Model'
 * '<S1>'   : 'DrvMode_Selector_Model/Drive_Mode_Selector_Chart'
 */
#endif                                 /* DrvMode_Selector_Model_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
