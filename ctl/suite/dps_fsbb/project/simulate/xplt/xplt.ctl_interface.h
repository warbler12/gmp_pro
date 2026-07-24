//
// FSBB SIL controller interface for the Windows Simulink target.
//

#ifndef _FILE_CTL_INTERFACE_H_
#define _FILE_CTL_INTERFACE_H_

#include <xplt.peripheral.h>

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

//=================================================================================================
// Simulink buffer mapping

typedef enum _tag_dcdc_adc_index_items
{
    DCDC_ADC_ID_VIN = 0,
    DCDC_ADC_ID_VOUT = 1,
    DCDC_ADC_ID_IL = 2,
    DCDC_ADC_ID_ILOAD = 3,

    DCDC_ADC_SENSOR_NUMBER = 4
} dcdc_adc_index_items;

//=================================================================================================
// Controller interface

GMP_STATIC_INLINE void ctl_input_callback(void)
{
    ctl_step_adc_channel(&adc_v_in, simulink_rx_buffer.adc_result[DCDC_ADC_ID_VIN]);
    ctl_step_adc_channel(&adc_v_out, simulink_rx_buffer.adc_result[DCDC_ADC_ID_VOUT]);
    ctl_step_adc_channel(&adc_i_L, simulink_rx_buffer.adc_result[DCDC_ADC_ID_IL]);
    ctl_step_adc_channel(&adc_i_load, simulink_rx_buffer.adc_result[DCDC_ADC_ID_ILOAD]);
}

GMP_STATIC_INLINE void ctl_output_callback(void)
{
    simulink_tx_buffer.pwm_cmp[0] = ctl_get_fsbb_buck_cmp(&fsbb_mod);
    simulink_tx_buffer.pwm_cmp[1] = ctl_get_fsbb_boost_cmp(&fsbb_mod);

    simulink_tx_buffer.monitor[0] = adc_v_in.control_port.value;
    simulink_tx_buffer.monitor[1] = adc_v_out.control_port.value;
    simulink_tx_buffer.monitor[2] = adc_i_L.control_port.value;
    simulink_tx_buffer.monitor[3] = adc_i_load.control_port.value;
    simulink_tx_buffer.monitor[4] = dcdc_core.v_out_formal;
    simulink_tx_buffer.monitor[5] = (double)dcdc_core.is_current_dominant;
}

GMP_STATIC_INLINE void ctl_fast_enable_output(void)
{
    ctl_clear_dcdc_core(&dcdc_core);
    csp_sl_enable_output();
}

GMP_STATIC_INLINE void ctl_fast_disable_output(void)
{
    csp_sl_disable_output();
}

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _FILE_CTL_INTERFACE_H_
