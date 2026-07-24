
//
// Deprecated compatibility header.
//
// The FSBB Windows SIL target uses the standard digital-power SIL buffers from
// std_sil_dp_interface.h. Keep these aliases for older tooling that still opens
// pc_simulate_buffer.h from the Visual Studio project.
//

#ifndef _FILE_PC_SIMULATE_BUFFER_H_
#define _FILE_PC_SIMULATE_BUFFER_H_

#include <ctl/component/digital_power/basic/std_sil_dp_interface.h>

#define GMP_PC_SIMULINK_TX_STRUCT dp_sil_tx_buf_t
#define GMP_PC_SIMULINK_RX_STRUCT dp_sil_rx_buf_t

#endif // _FILE_PC_SIMULATE_BUFFER_H_
