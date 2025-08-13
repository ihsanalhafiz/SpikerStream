#ifndef SPIKERSTREAM_H
#define SPIKERSTREAM_H

#include <hls_stream.h>
#include <ap_int.h>
#include <ap_fixed.h>
#include <ap_float.h>
#include <stdint.h>
#include <hls_vector.h>
#include <ap_axi_sdata.h>

#define NEURON_MAX 81920

typedef ap_axiu<2048, 0, 0, 0> stream2048u_t;
typedef ap_axiu<512, 0, 0, 0> stream512u_t;
typedef ap_axiu<64, 0, 0, 0> stream64u_t;

union float_to_uint32 {
    float f;
    uint32_t u;
};

extern "C" void AxonLoader(
    uint32_t                    *SynapseList0,
    uint32_t                    *SynapseList1,
    uint32_t                    *SynapseList2,
    uint32_t                    *SynapseList3,
    uint32_t                    *SynapseList4,
    uint32_t                    *SynapseList5,
    uint32_t                    *SynapseList6,
    uint32_t                    *SynapseList7,
    uint32_t                    *SynapseList8,
    uint32_t                    *SynapseList9,
    uint32_t                    *SpikeRecorder0,
    uint32_t                    *SpikeRecorder1,
    uint32_t                    *SpikeRecorder2,
    uint32_t                    *SpikeRecorder3,
    uint32_t                     DCstimStart,
    uint32_t                     DCstimTotal,
    uint32_t                     SimulationTime,
    uint32_t                     record_status,
    hls::stream<stream512u_t>    &SynapseStream0,
    hls::stream<stream512u_t>    &SynapseStream1,
    hls::stream<stream512u_t>    &SynapseStream2,
    hls::stream<stream512u_t>    &SynapseStream3,
    hls::stream<stream512u_t>    &SynapseStream4,
    hls::stream<stream512u_t>    &SynapseStream5,
    hls::stream<stream512u_t>    &SynapseStream6,
    hls::stream<stream512u_t>    &SynapseStream7,
    hls::stream<stream512u_t>    &SynapseStream8,
    hls::stream<stream512u_t>    &SynapseStream9,

    hls::stream<stream2048u_t>   &SpikeOutIn0,
    hls::stream<stream2048u_t>   &SpikeOutIn1,
    hls::stream<stream2048u_t>   &SpikeOutIn2,
    hls::stream<stream2048u_t>   &SpikeOutIn3,
    hls::stream<stream2048u_t>   &SpikeOutIn4,
    hls::stream<stream2048u_t>   &SpikeOutIn5,
    hls::stream<stream2048u_t>   &SpikeOutIn6,
    hls::stream<stream2048u_t>   &SpikeOutIn7,
    hls::stream<stream2048u_t>   &SpikeOutIn8,
    hls::stream<stream2048u_t>   &SpikeOutIn9,
    hls::stream<stream2048u_t>   &SpikeOutIn10,
    hls::stream<stream2048u_t>   &SpikeOutIn11,
    hls::stream<stream2048u_t>   &SpikeOutIn12,
    hls::stream<stream2048u_t>   &SpikeOutIn13,
    hls::stream<stream2048u_t>   &SpikeOutIn14,
    hls::stream<stream2048u_t>   &SpikeOutIn15,
    hls::stream<stream2048u_t>   &SpikeOutIn16,
    hls::stream<stream2048u_t>   &SpikeOutIn17,
    hls::stream<stream2048u_t>   &SpikeOutIn18,
    hls::stream<stream2048u_t>   &SpikeOutIn19,
    hls::stream<stream2048u_t>   &SpikeOutIn20,
    hls::stream<stream2048u_t>   &SpikeOutIn21,
    hls::stream<stream2048u_t>   &SpikeOutIn22,
    hls::stream<stream2048u_t>   &SpikeOutIn23,
    hls::stream<stream2048u_t>   &SpikeOutIn24,
    hls::stream<stream2048u_t>   &SpikeOutIn25,
    hls::stream<stream2048u_t>   &SpikeOutIn26,
    hls::stream<stream2048u_t>   &SpikeOutIn27,
    hls::stream<stream2048u_t>   &SpikeOutIn28,
    hls::stream<stream2048u_t>   &SpikeOutIn29,
    hls::stream<stream2048u_t>   &SpikeOutIn30,
    hls::stream<stream2048u_t>   &SpikeOutIn31,
    hls::stream<stream2048u_t>   &SpikeOutIn32,
    hls::stream<stream2048u_t>   &SpikeOutIn33,
    hls::stream<stream2048u_t>   &SpikeOutIn34,
    hls::stream<stream2048u_t>   &SpikeOutIn35,
    hls::stream<stream2048u_t>   &SpikeOutIn36,
    hls::stream<stream2048u_t>   &SpikeOutIn37,
    hls::stream<stream2048u_t>   &SpikeOutIn38,
    hls::stream<stream2048u_t>   &SpikeOutIn39
);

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
);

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
);

#endif