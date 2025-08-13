#include <ap_axi_sdata.h>
#include <ap_int.h>
#include <hls_stream.h>
#include "SpikerStream.h"

extern "C" void dummyAxon_consume(
    hls::stream<stream512u_t> &SynapseStream0,
    hls::stream<stream512u_t> &SynapseStream1,
    hls::stream<stream512u_t> &SynapseStream2,
    hls::stream<stream512u_t> &SynapseStream3,
    hls::stream<stream512u_t> &SynapseStream4,
    hls::stream<stream512u_t> &SynapseStream5,
    hls::stream<stream512u_t> &SynapseStream6,
    hls::stream<stream512u_t> &SynapseStream7,
    hls::stream<stream512u_t> &SynapseStream8,
    hls::stream<stream512u_t> &SynapseStream9
) {
    #pragma HLS interface ap_ctrl_none port = return

    stream512u_t synapse;
    bool got_synapse0 = SynapseStream0.read_nb(synapse);
    bool got_synapse1 = SynapseStream1.read_nb(synapse);
    bool got_synapse2 = SynapseStream2.read_nb(synapse);
    bool got_synapse3 = SynapseStream3.read_nb(synapse);
    bool got_synapse4 = SynapseStream4.read_nb(synapse);
    bool got_synapse5 = SynapseStream5.read_nb(synapse);
    bool got_synapse6 = SynapseStream6.read_nb(synapse);
    bool got_synapse7 = SynapseStream7.read_nb(synapse);
    bool got_synapse8 = SynapseStream8.read_nb(synapse);
    bool got_synapse9 = SynapseStream9.read_nb(synapse);
}