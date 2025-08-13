#include <ap_axi_sdata.h>
#include <ap_int.h>
#include <hls_stream.h>
#include "SpikerStream.h"

extern "C" void dummyAxon_produce(
    hls::stream<stream2048u_t> &SpikeOut0,
    hls::stream<stream2048u_t> &SpikeOut1,
    hls::stream<stream2048u_t> &SpikeOut2,
    hls::stream<stream2048u_t> &SpikeOut3,
    hls::stream<stream2048u_t> &SpikeOut4,
    hls::stream<stream2048u_t> &SpikeOut5,
    hls::stream<stream2048u_t> &SpikeOut6,
    hls::stream<stream2048u_t> &SpikeOut7,
    hls::stream<stream2048u_t> &SpikeOut8,
    hls::stream<stream2048u_t> &SpikeOut9,
    hls::stream<stream2048u_t> &SpikeOut10,
    hls::stream<stream2048u_t> &SpikeOut11,
    hls::stream<stream2048u_t> &SpikeOut12,
    hls::stream<stream2048u_t> &SpikeOut13,
    hls::stream<stream2048u_t> &SpikeOut14,
    hls::stream<stream2048u_t> &SpikeOut15,
    hls::stream<stream2048u_t> &SpikeOut16,
    hls::stream<stream2048u_t> &SpikeOut17,
    hls::stream<stream2048u_t> &SpikeOut18,
    hls::stream<stream2048u_t> &SpikeOut19,
    hls::stream<stream2048u_t> &SpikeOut20,
    hls::stream<stream2048u_t> &SpikeOut21,
    hls::stream<stream2048u_t> &SpikeOut22,
    hls::stream<stream2048u_t> &SpikeOut23,
    hls::stream<stream2048u_t> &SpikeOut24,
    hls::stream<stream2048u_t> &SpikeOut25,
    hls::stream<stream2048u_t> &SpikeOut26,
    hls::stream<stream2048u_t> &SpikeOut27,
    hls::stream<stream2048u_t> &SpikeOut28,
    hls::stream<stream2048u_t> &SpikeOut29,
    hls::stream<stream2048u_t> &SpikeOut30,
    hls::stream<stream2048u_t> &SpikeOut31,
    hls::stream<stream2048u_t> &SpikeOut32,
    hls::stream<stream2048u_t> &SpikeOut33,
    hls::stream<stream2048u_t> &SpikeOut34,
    hls::stream<stream2048u_t> &SpikeOut35,
    hls::stream<stream2048u_t> &SpikeOut36,
    hls::stream<stream2048u_t> &SpikeOut37,
    hls::stream<stream2048u_t> &SpikeOut38,
    hls::stream<stream2048u_t> &SpikeOut39
) {
// For free running kernel, user needs to specify ap_ctrl_none for return port.
// This will create the kernel without AXI lite interface. Kernel will always be
// in running states.
#pragma HLS interface ap_ctrl_none port = return

    stream2048u_t spike;
    spike.data = 3;
    SpikeOut0.write_nb(spike);
    SpikeOut1.write_nb(spike);
    SpikeOut2.write_nb(spike);
    SpikeOut3.write_nb(spike);
    SpikeOut4.write_nb(spike);
    SpikeOut5.write_nb(spike);
    SpikeOut6.write_nb(spike);
    SpikeOut7.write_nb(spike);
    SpikeOut8.write_nb(spike);
    SpikeOut9.write_nb(spike);
    SpikeOut10.write_nb(spike);
    SpikeOut11.write_nb(spike);
    SpikeOut12.write_nb(spike);
    SpikeOut13.write_nb(spike);
    SpikeOut14.write_nb(spike);
    SpikeOut15.write_nb(spike);
    SpikeOut16.write_nb(spike);
    SpikeOut17.write_nb(spike);
    SpikeOut18.write_nb(spike);
    SpikeOut19.write_nb(spike);
    SpikeOut20.write_nb(spike);
    SpikeOut21.write_nb(spike);
    SpikeOut22.write_nb(spike);
    SpikeOut23.write_nb(spike);
    SpikeOut24.write_nb(spike);
    SpikeOut25.write_nb(spike);
    SpikeOut26.write_nb(spike);
    SpikeOut27.write_nb(spike);
    SpikeOut28.write_nb(spike);
    SpikeOut29.write_nb(spike);
    SpikeOut30.write_nb(spike);
    SpikeOut31.write_nb(spike);
    SpikeOut32.write_nb(spike);
    SpikeOut33.write_nb(spike);
    SpikeOut34.write_nb(spike);
    SpikeOut35.write_nb(spike);
    SpikeOut36.write_nb(spike);
    SpikeOut37.write_nb(spike);
    SpikeOut38.write_nb(spike);
    SpikeOut39.write_nb(spike);
}
