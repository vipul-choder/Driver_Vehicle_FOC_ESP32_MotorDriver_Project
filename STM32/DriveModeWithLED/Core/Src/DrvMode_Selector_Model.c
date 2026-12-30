/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: DrvMode_Selector_Model.c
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

#include "DrvMode_Selector_Model.h"
#include "rtwtypes.h"

/* Named constants for Chart: '<Root>/Drive_Mode_Selector_Chart' */
#define DrvMode_Sele_IN_NO_ACTIVE_CHILD ((uint8_T)0U)
#define DrvMode_Selector_Mod_IN_LED_OFF ((uint8_T)1U)
#define DrvMode_Selector_Mod_IN_NEUTRAL ((uint8_T)2U)
#define DrvMode_Selector_Mod_IN_REVERSE ((uint8_T)3U)
#define DrvMode_Selector_Mode_IN_LED_ON ((uint8_T)2U)
#define DrvMode_Selector_Model_IN_DRIVE ((uint8_T)1U)

/* Block states (default storage) */
DW_DrvMode_Selector_Model_T DrvMode_Selector_Model_DW;

/* External inputs (root inport signals with default storage) */
ExtU_DrvMode_Selector_Model_T DrvMode_Selector_Model_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_DrvMode_Selector_Model_T DrvMode_Selector_Model_Y;

/* Real-time model */
static RT_MODEL_DrvMode_Selector_Mod_T DrvMode_Selector_Model_M_;
RT_MODEL_DrvMode_Selector_Mod_T *const DrvMode_Selector_Model_M =
  &DrvMode_Selector_Model_M_;

/* Model step function */
void DrvMode_Selector_Model_step(void)
{
  /* Chart: '<Root>/Drive_Mode_Selector_Chart' incorporates:
   *  Inport: '<Root>/DrvModeReq'
   */
  if (DrvMode_Selector_Model_DW.temporalCounter_i1 < 127) {
    DrvMode_Selector_Model_DW.temporalCounter_i1++;
  }

  if (DrvMode_Selector_Model_DW.is_active_c1_DrvMode_Selector_M == 0) {
    DrvMode_Selector_Model_DW.is_active_c1_DrvMode_Selector_M = 1U;
    DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model =
      DrvMode_Selector_Mod_IN_NEUTRAL;

    /* Outport: '<Root>/DrvMode' */
    DrvMode_Selector_Model_Y.DrvMode = 0U;
    DrvMode_Selector_Model_DW.temporalCounter_i1 = 0U;
    DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Selector_Mod_IN_LED_OFF;

    /* Outport: '<Root>/LEDStatus' */
    DrvMode_Selector_Model_Y.LEDStatus = 0U;
  } else {
    switch (DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model) {
     case DrvMode_Selector_Model_IN_DRIVE:
      if (DrvMode_Selector_Model_U.DrvModeReq == 0) {
        DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model =
          DrvMode_Selector_Mod_IN_NEUTRAL;

        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 0U;
        DrvMode_Selector_Model_DW.temporalCounter_i1 = 0U;
        DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Selector_Mod_IN_LED_OFF;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 0U;
      } else {
        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 1U;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 0U;
      }
      break;

     case DrvMode_Selector_Mod_IN_NEUTRAL:
      switch (DrvMode_Selector_Model_U.DrvModeReq) {
       case 2U:
        DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Sele_IN_NO_ACTIVE_CHILD;
        DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model =
          DrvMode_Selector_Mod_IN_REVERSE;

        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 2U;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 1U;
        break;

       case 1U:
        DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Sele_IN_NO_ACTIVE_CHILD;
        DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model =
          DrvMode_Selector_Model_IN_DRIVE;

        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 1U;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 0U;
        break;

       default:
        if (DrvMode_Selector_Model_DW.is_NEUTRAL ==
            DrvMode_Selector_Mod_IN_LED_OFF) {
          if (DrvMode_Selector_Model_DW.temporalCounter_i1 >= 100) {
            DrvMode_Selector_Model_DW.temporalCounter_i1 = 0U;
            DrvMode_Selector_Model_DW.is_NEUTRAL =
              DrvMode_Selector_Mode_IN_LED_ON;

            /* Outport: '<Root>/LEDStatus' */
            DrvMode_Selector_Model_Y.LEDStatus = 1U;
          } else {
            /* Outport: '<Root>/LEDStatus' */
            DrvMode_Selector_Model_Y.LEDStatus = 0U;
          }

          /* case IN_LED_ON: */
        } else if (DrvMode_Selector_Model_DW.temporalCounter_i1 >= 100) {
          DrvMode_Selector_Model_DW.temporalCounter_i1 = 0U;
          DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Selector_Mod_IN_LED_OFF;

          /* Outport: '<Root>/LEDStatus' */
          DrvMode_Selector_Model_Y.LEDStatus = 0U;
        } else {
          /* Outport: '<Root>/LEDStatus' */
          DrvMode_Selector_Model_Y.LEDStatus = 1U;
        }
        break;
      }
      break;

     default:
      /* case IN_REVERSE: */
      if (DrvMode_Selector_Model_U.DrvModeReq == 0) {
        DrvMode_Selector_Model_DW.is_c1_DrvMode_Selector_Model =
          DrvMode_Selector_Mod_IN_NEUTRAL;

        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 0U;
        DrvMode_Selector_Model_DW.temporalCounter_i1 = 0U;
        DrvMode_Selector_Model_DW.is_NEUTRAL = DrvMode_Selector_Mod_IN_LED_OFF;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 0U;
      } else {
        /* Outport: '<Root>/DrvMode' */
        DrvMode_Selector_Model_Y.DrvMode = 2U;

        /* Outport: '<Root>/LEDStatus' */
        DrvMode_Selector_Model_Y.LEDStatus = 1U;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Drive_Mode_Selector_Chart' */
}

/* Model initialize function */
void DrvMode_Selector_Model_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void DrvMode_Selector_Model_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
