//
// FSBB Windows Simulink peripheral setup.
//

#include <gmp_core.hpp>

#include "ctl_main.h"
#include "user_main.h"
#include <xplt.peripheral.h>

#include <csp.general.hpp>
#include <ctrl_rt_trace.h>

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

//=================================================================================================
// Trace RT objects

typedef enum _tag_trace_rt_nodes
{
    TRT_VOUT = 0,
    TRT_VOUT_FORMAL,
    TRT_BUCK_CMP,
    TRT_BOOST_CMP,
    TRT_NODE_NUMBER
} trace_rt_nodes;

static trace_rt_node_t* trt_node[TRT_NODE_NUMBER];

//=================================================================================================
// Peripheral setup

void setup_peripheral(void)
{
    ctl_init_adc_channel(&adc_v_in,
                         ctl_gain_calc_generic(CTRL_ADC_VOLTAGE_REF, CTRL_VIN_VOLTAGE_SENSITIVITY, CTRL_VOLTAGE_BASE),
                         ctl_bias_calc_via_Vref_Vbias(CTRL_ADC_VOLTAGE_REF, CTRL_VIN_VOLTAGE_BIAS),
                         12,
                         24);

    ctl_init_adc_channel(&adc_v_out,
                         ctl_gain_calc_generic(CTRL_ADC_VOLTAGE_REF, CTRL_VOUT_VOLTAGE_SENSITIVITY, CTRL_VOLTAGE_BASE),
                         ctl_bias_calc_via_Vref_Vbias(CTRL_ADC_VOLTAGE_REF, CTRL_VOUT_VOLTAGE_BIAS),
                         12,
                         24);

    ctl_init_adc_channel(&adc_i_L,
                         ctl_gain_calc_generic(CTRL_ADC_VOLTAGE_REF,
                                               CTRL_INDUCTOR_CURRENT_SENSITIVITY,
                                               CTRL_CURRENT_BASE),
                         ctl_bias_calc_via_Vref_Vbias(CTRL_ADC_VOLTAGE_REF, CTRL_INDUCTOR_CURRENT_BIAS),
                         12,
                         24);

    ctl_init_adc_channel(&adc_i_load,
                         ctl_gain_calc_generic(CTRL_ADC_VOLTAGE_REF, CTRL_LOAD_CURRENT_SENSITIVITY, CTRL_CURRENT_BASE),
                         ctl_bias_calc_via_Vref_Vbias(CTRL_ADC_VOLTAGE_REF, CTRL_LOAD_CURRENT_BIAS),
                         12,
                         24);

    trt_node[TRT_VOUT] = trace_rt_register_node(&trace_rt_context, "v_out", TRT_TYPE_DOUBLE);
    trt_node[TRT_VOUT_FORMAL] = trace_rt_register_node(&trace_rt_context, "v_out_formal", TRT_TYPE_DOUBLE);
    trt_node[TRT_BUCK_CMP] = trace_rt_register_node(&trace_rt_context, "buck_cmp", TRT_TYPE_DOUBLE);
    trt_node[TRT_BOOST_CMP] = trace_rt_register_node(&trace_rt_context, "boost_cmp", TRT_TYPE_DOUBLE);
}

//=================================================================================================
// Datalink task hooks

void flush_dl_tx_buffer(void)
{
}

void flush_dl_rx_buffer(void)
{
}

//=================================================================================================
// Runtime monitor hook

void send_monitor_data(void)
{
    GMP_UNUSED_VAR(trt_node);
}

#ifdef __cplusplus
} // extern "C"
#endif // __cplusplus
