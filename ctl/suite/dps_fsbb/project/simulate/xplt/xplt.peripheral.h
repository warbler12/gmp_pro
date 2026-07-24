//
// FSBB Windows Simulink peripheral declarations.
//

#ifndef _FILE_XPLT_PERIPHERAL_H_
#define _FILE_XPLT_PERIPHERAL_H_

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

#include <gmp_core.h>

#include "ctrl_settings.h"

#include <ctl/component/digital_power/basic/std_sil_dp_interface.h>
#include <ctl/component/digital_power/dcdc/dcdc_core.h>
#include <ctl/component/digital_power/dcdc/fsbb.h>
#include <ctl/component/interface/adc_channel.h>

//=================================================================================================
// Simulink communication buffers

extern gmp_pc_simulink_rx_buffer_t simulink_rx_buffer;
extern gmp_pc_simulink_tx_buffer_t simulink_tx_buffer;

//=================================================================================================
// FSBB controller objects

extern adc_channel_t adc_v_in;
extern adc_channel_t adc_v_out;
extern adc_channel_t adc_i_L;
extern adc_channel_t adc_i_load;

extern ctl_dcdc_core_t dcdc_core;
extern fsbb_modulator_t fsbb_mod;

//=================================================================================================
// PC simulation stubs for the datalink task

void flush_dl_tx_buffer(void);
void flush_dl_rx_buffer(void);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _FILE_XPLT_PERIPHERAL_H_
