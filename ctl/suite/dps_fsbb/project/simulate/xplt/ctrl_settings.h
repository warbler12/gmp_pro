/**
 * @file ctrl_settings.h
 * @brief Global settings for the FSBB Windows SIL target.
 */

#ifndef _FILE_CTRL_SETTINGS_H_
#define _FILE_CTRL_SETTINGS_H_

//=================================================================================================
// Incremental Debug Options

// BUILD_LEVEL 1: open-loop / hardware validation
// BUILD_LEVEL 2: current loop
// BUILD_LEVEL 3: voltage loop
#define BUILD_LEVEL (1)

//=================================================================================================
// Controller Basic Parameters

#define CTRL_STARTUP_DELAY (100)
#define CONTROLLER_FREQUENCY (20e3)

// PWM depth, e.g. 120 MHz / 20 kHz / 2 = 3000 for up-down count.
#define CTRL_PWM_CMP_MAX (3000 - 1)
#define CTRL_PWM_DEADBAND_CMP (50)

// System tick divider.
#define DSP_C2000_DSP_TIME_DIV (120000 / CTRL_PWM_CMP_MAX / 2)

// ADC voltage reference.
#define CTRL_ADC_VOLTAGE_REF (3.3f)

//=================================================================================================
// FSBB Plant Parameters

#define FSBB_RLOAD_MIN (20.0f)

#define FSBB_CIN (440e-6f)
#define FSBB_COUT (440e-6f)
#define FSBB_COUT_ESR (0.1f)

#define FSBB_L (1.5e-3f)
#define FSBB_L_ESR (0.05f)

#define FSBB_INPUT_VOLTAGE (24.0f)
#define FSBB_INPUT_VOLTAGE_MIN (12.0f)

#define FSBB_OUTPUT_CURRENT_LIM (10.0f)
#define FSBB_OUTPUT_VOLTAGE (12.0f)
#define FSBB_OUTPUT_VOLTAGE_MAX (100.0f)
#define FSBB_OUTPUT_VOLTAGE_MIN (6.0f)

#define FSBB_PROTECT_IL_MAX (25.0f)
#define FSBB_PROTECT_IL_MIN (-2.0f)

//=================================================================================================
// Power System Ratings

// Windows SIL mirrors the F280039C Iris target-board ratings and PU bases.
#define CTRL_DCBUS_VOLTAGE (60.0f)
#define CTRL_DCBUS_VOLTAGE_MAX CTRL_DCBUS_VOLTAGE
#define CTRL_DCBUS_VOLTAGE_NOM CTRL_DCBUS_VOLTAGE
#define CTRL_VIN_NOM FSBB_INPUT_VOLTAGE
#define CTRL_RATED_CURRENT_RMS (10.0f)
#define CTRL_RATED_CURRENT CTRL_RATED_CURRENT_RMS

#define CTRL_VOLTAGE_BASE (34.0f)
#define CTRL_CURRENT_BASE (14.14f)

//=================================================================================================
// FSBB SIL Loop Tuning

#define FSBB_CURRENT_REF_MAX_PU (FSBB_OUTPUT_CURRENT_LIM / CTRL_CURRENT_BASE)
#define FSBB_CURRENT_REF_MIN_PU (-(FSBB_CURRENT_REF_MAX_PU))

#define FSBB_VREF_SLOPE_PU_PER_S (1.0f)
#define FSBB_IREF_SLOPE_PU_PER_S (1.0f)

#define FSBB_CURRENT_LOOP_FC (800.0f)
#define FSBB_VOLTAGE_LOOP_FC (40.0f)

//=================================================================================================
// Hardware Abstraction Mapping

#include <ctl/component/hardware_preset/inverter_HB/GMP_LVFB_150_2ph_v2.h>
#include <ctl/component/hardware_preset/current_sensor/GMP_Quad_Sensor_Docker.h>

#define CTRL_INDUCTOR_CURRENT_SENSITIVITY GMP_LVFB_SENSOR_I_SENSITIVE
#define CTRL_INDUCTOR_CURRENT_BIAS GMP_LVFB_CURRENT_BIAS_V

#define CTRL_VIN_VOLTAGE_SENSITIVITY GMP_LVFB_SENSOR_V_SENSITIVE
#define CTRL_VIN_VOLTAGE_BIAS GMP_LVFB_VOLTAGE_BIAS_V

#define CTRL_VOUT_VOLTAGE_SENSITIVITY GMP_LVFB_SENSOR_V_SENSITIVE
#define CTRL_VOUT_VOLTAGE_BIAS GMP_LVFB_VOLTAGE_BIAS_V

#define CTRL_LOAD_CURRENT_SENSITIVITY GMP_LVFB_SENSOR_I_SENSITIVE
#define CTRL_LOAD_CURRENT_BIAS GMP_LVFB_CURRENT_BIAS_V

//=================================================================================================
// System Protection Bounds

#define CTRL_MAX_HW_VOLTAGE GMP_LVFB_VBUS_MAX_V
#define CTRL_MAX_HW_CURRENT GMP_LVFB_CURRENT_MAX_RMS_A

#define CTRL_PROT_VOUT_MAX (65.0f)
#define CTRL_PROT_VIN_MAX (40.0f)
#define CTRL_PROT_IL_MAX (25.0f)

//=================================================================================================
// Controller Settings

#define _USE_DEBUG_DISCRETE_PID

#define SPECIFY_ENABLE_ADC_CALIBRATE
#define TIMEOUT_ADC_CALIB_MS (3000)

#define PWM_MODULATOR_USING_NEGATIVE_LOGIC (0)

//=================================================================================================
// Board peripheral mapping placeholders

#define PHASE_BUCK_BASE IRIS_EPWM1_BASE
#define PHASE_BOOST_BASE IRIS_EPWM2_BASE

#define PWM_ENABLE_PORT IRIS_GPIO1
#define PWM_RESET_PORT IRIS_GPIO3

#define SYSTEM_LED IRIS_LED1
#define CONTROLLER_LED IRIS_LED2

#endif // _FILE_CTRL_SETTINGS_H_
