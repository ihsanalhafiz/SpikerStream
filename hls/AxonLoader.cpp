#include <hls_stream.h>
#include <ap_int.h>
#include <ap_fixed.h>
#include <stdint.h>
#include <hls_vector.h>
#include <ap_axi_sdata.h>
#include "SpikerStream.h"

// Forward declaration so group loaders can use it before its definition
static inline stream512u_t pack512(const uint32_t w[16]);

//void AxonLoader_group0(
//    uint32_t                    *SynapseList0,
//    uint32_t                    SimulationTime,
//    uint32_t                    DCstimStart,
//    uint32_t                    DCstimTotal,
//    hls::stream<stream512u_t>    &SynapseStream0,
//    hls::stream<stream2048u_t>   &SpikeOutIn0,
//    hls::stream<stream2048u_t>   &SpikeOutIn1,
//    hls::stream<stream2048u_t>   &SpikeOutIn2,
//    hls::stream<stream2048u_t>   &SpikeOutIn3,
//    hls::stream<stream2048u_t>   &SpikeOut0,
//    hls::stream<stream2048u_t>   &SpikeOut1,
//    hls::stream<stream2048u_t>   &SpikeOut2,
//    hls::stream<stream2048u_t>   &SpikeOut3,
//)
//{
//    #pragma HLS INTERFACE m_axi port=SynapseList0 offset=slave bundle=gmem0
//    #pragma HLS INTERFACE axis port=SpikeOutIn0 bundle=AXIS_IN
//    #pragma HLS INTERFACE axis port=SpikeOutIn1 bundle=AXIS_IN
//    #pragma HLS INTERFACE axis port=SpikeOutIn2 bundle=AXIS_IN
//    #pragma HLS INTERFACE axis port=SpikeOutIn3 bundle=AXIS_IN
//
//    uint32_t NeuronStart = SynapseList0[2];
//    uint32_t NeuronTotal = SynapseList0[3];
//    float DCstim_amp[8192];
//    hls::vector<bool, 4> status_neuron = {false, false, false, false};
//    status_neuron[0] = (NeuronTotal > 0);
//    status_neuron[1] = (NeuronTotal > 2048);
//    status_neuron[2] = (NeuronTotal > 4096);
//    status_neuron[3] = (NeuronTotal > 6144);
//    stream2048u_t spike_in0, spike_in1, spike_in2, spike_in3;
//
//    time_loop: for (uint32_t t = 0; t < SimulationTime; t++) {
//        if(status_neuron[0]) {
//            bool read_spike_in0 = false;
//            while (!read_spike_in0) {
//                read_spike_in0 = SpikeOutIn0.read_nb(spike_in0);
//            }
//            SpikeOut0.write(spike_in0);
//            for(int i = 0; i < 2048; i++) {
//                if(spike_in0.data.range(i, i) == 1) {
//                    // read data from SynapseList0
//                    uint32_t data[16];
//                    #pragma HLS ARRAY_PARTITION variable=data complete dim=1
//                    for(int j = 0; j < 16; j++) {
//                        #pragma HLS UNROLL
//                        data[j] = SynapseList0[(i*10000) + j];
//                    }
//                    uint32_t synapse_number = data[0];
//                    DCstim_amp[i] = data[1];
//                    stream512u_t synapse_data;
//                    for(int j = 0; j < (synapse_number+15)/16; j++) {
//                        for(int k = 0; k < 16; k++) {
//                            data[k] = SynapseList0[(i*10000) + (j*16) + k + 16];
//                        }
//                        synapse_data.data.range(31, 0) = data[0];
//                        synapse_data.data.range(63, 32) = data[1];
//                        synapse_data.data.range(95, 64) = data[2];
//                        synapse_data.data.range(127, 96) = data[3];
//                        synapse_data.data.range(159, 128) = data[4];
//                        synapse_data.data.range(191, 160) = data[5];
//                        synapse_data.data.range(223, 192) = data[6];
//                        synapse_data.data.range(255, 224) = data[7];
//                        synapse_data.data.range(287, 256) = data[8];
//                        synapse_data.data.range(319, 288) = data[9];
//                        synapse_data.data.range(351, 320) = data[10];
//                        synapse_data.data.range(383, 352) = data[11];
//                        synapse_data.data.range(415, 384) = data[12];
//                        synapse_data.data.range(447, 416) = data[13];
//                        synapse_data.data.range(479, 448) = data[14];
//                        synapse_data.data.range(511, 480) = data[15];
//                        bool write_synapse_data = false;
//                        while (!write_synapse_data) {
//                            write_synapse_data = SynapseStream0.write_nb(synapse_data);
//                        }
//                    }
//                }
//            }
//        }
//        if(status_neuron[1]) {
//            bool read_spike_in1 = false;
//            while (!read_spike_in1) {
//                read_spike_in1 = SpikeOutIn1.read_nb(spike_in1);
//            }
//            SpikeOut1.write(spike_in1);
//            for(int i = 0; i < 2048; i++) {
//                if(spike_in1.data.range(i, i) == 1) {
//                    // read data from SynapseList1
//                    uint32_t data[16];
//                    #pragma HLS ARRAY_PARTITION variable=data complete dim=1
//                    for(int j = 0; j < 16; j++) {
//                        #pragma HLS UNROLL
//                        data[j] = SynapseList0[((i+2048)*10000) + j];
//                    }
//                    uint32_t synapse_number = data[0];
//                    DCstim_amp[i+2048] = data[1];
//                    stream512u_t synapse_data;
//                    for(int j = 0; j < (synapse_number+15)/16; j++) {
//                        for(int k = 0; k < 16; k++) {
//                            data[k] = SynapseList0[((i+2048)*10000) + (j*16) + k + 16];
//                        }
//                        synapse_data.data.range(31, 0) = data[0];
//                        synapse_data.data.range(63, 32) = data[1];
//                        synapse_data.data.range(95, 64) = data[2];
//                        synapse_data.data.range(127, 96) = data[3];
//                        synapse_data.data.range(159, 128) = data[4];
//                        synapse_data.data.range(191, 160) = data[5];
//                        synapse_data.data.range(223, 192) = data[6];
//                        synapse_data.data.range(255, 224) = data[7];
//                        synapse_data.data.range(287, 256) = data[8];
//                        synapse_data.data.range(319, 288) = data[9];
//                        synapse_data.data.range(351, 320) = data[10];
//                        synapse_data.data.range(383, 352) = data[11];
//                        synapse_data.data.range(415, 384) = data[12];
//                        synapse_data.data.range(447, 416) = data[13];
//                        synapse_data.data.range(479, 448) = data[14];
//                        synapse_data.data.range(511, 480) = data[15];
//                        bool write_synapse_data = false;
//                        while (!write_synapse_data) {
//                            write_synapse_data = SynapseStream0.write_nb(synapse_data);
//                        }
//                    }
//                }
//            }
//        }
//        if(status_neuron[2]) {
//            bool read_spike_in2 = false;
//            while (!read_spike_in2) {
//                read_spike_in2 = SpikeOutIn2.read_nb(spike_in2);
//            }
//            SpikeOut2.write(spike_in2);
//            for(int i = 0; i < 2048; i++) {
//                if(spike_in2.data.range(i, i) == 1) {
//                    // read data from SynapseList2
//                    uint32_t data[16];
//                    #pragma HLS ARRAY_PARTITION variable=data complete dim=1
//                    for(int j = 0; j < 16; j++) {
//                        #pragma HLS UNROLL
//                        data[j] = SynapseList0[((i+4096)*10000) + j];
//                    }
//                    uint32_t synapse_number = data[0];
//                    DCstim_amp[i+4096] = data[1];
//                    stream512u_t synapse_data;
//                    for(int j = 0; j < (synapse_number+15)/16; j++) {
//                        for(int k = 0; k < 16; k++) {
//                            data[k] = SynapseList0[((i+4096)*10000) + (j*16) + k + 16];
//                        }
//                        synapse_data.data.range(31, 0) = data[0];
//                        synapse_data.data.range(63, 32) = data[1];
//                        synapse_data.data.range(95, 64) = data[2];
//                        synapse_data.data.range(127, 96) = data[3];
//                        synapse_data.data.range(159, 128) = data[4];
//                        synapse_data.data.range(191, 160) = data[5];
//                        synapse_data.data.range(223, 192) = data[6];
//                        synapse_data.data.range(255, 224) = data[7];
//                        synapse_data.data.range(287, 256) = data[8];
//                        synapse_data.data.range(319, 288) = data[9];
//                        synapse_data.data.range(351, 320) = data[10];
//                        synapse_data.data.range(383, 352) = data[11];
//                        synapse_data.data.range(415, 384) = data[12];
//                        synapse_data.data.range(447, 416) = data[13];
//                        synapse_data.data.range(479, 448) = data[14];
//                        synapse_data.data.range(511, 480) = data[15];
//                        bool write_synapse_data = false;
//                        while (!write_synapse_data) {
//                            write_synapse_data = SynapseStream0.write_nb(synapse_data);
//                        }
//                    }
//                }
//            }
//        }
//        if(status_neuron[3]) {
//            bool read_spike_in3 = false;
//            while (!read_spike_in3) {
//                read_spike_in3 = SpikeOutIn3.read_nb(spike_in3);
//            }
//            SpikeOut3.write(spike_in3);
//            for(int i = 0; i < 2048; i++) {
//                if(spike_in3.data.range(i, i) == 1) {
//                    // read data from SynapseList3
//                    uint32_t data[16];
//                    #pragma HLS ARRAY_PARTITION variable=data complete dim=1
//                    for(int j = 0; j < 16; j++) {
//                        #pragma HLS UNROLL
//                        data[j] = SynapseList0[((i+6144)*10000) + j];
//                    }
//                    uint32_t synapse_number = data[0];
//                    DCstim_amp[i+6144] = data[1];
//                    stream512u_t synapse_data;  
//                    for(int j = 0; j < (synapse_number+15)/16; j++) {
//                        for(int k = 0; k < 16; k++) {
//                            data[k] = SynapseList0[((i+6144)*10000) + (j*16) + k + 16];
//                        }
//                        synapse_data.data.range(31, 0) = data[0];
//                        synapse_data.data.range(63, 32) = data[1];
//                        synapse_data.data.range(95, 64) = data[2];
//                        synapse_data.data.range(127, 96) = data[3];
//                        synapse_data.data.range(159, 128) = data[4];
//                        synapse_data.data.range(191, 160) = data[5];
//                        synapse_data.data.range(223, 192) = data[6];
//                        synapse_data.data.range(255, 224) = data[7];
//                        synapse_data.data.range(287, 256) = data[8];
//                        synapse_data.data.range(319, 288) = data[9];
//                        synapse_data.data.range(351, 320) = data[10];
//                        synapse_data.data.range(383, 352) = data[11];
//                        synapse_data.data.range(415, 384) = data[12];
//                        synapse_data.data.range(447, 416) = data[13];
//                        synapse_data.data.range(479, 448) = data[14];
//                        synapse_data.data.range(511, 480) = data[15];
//                        bool write_synapse_data = false;
//                        while (!write_synapse_data) {
//                            write_synapse_data = SynapseStream0.write_nb(synapse_data);
//                        }
//                    }
//                }
//            }
//        }
//        if(t >= DCstimStart && t < DCstimStart + DCstimTotal) {
//            for(int i = 0; i < NeuronTotal; i+=8) {
//                stream512u_t synapse_data;
//                synapse_data.data.range(31, 0) = (i << 8) & 0xFFFFFF00 ;
//                synapse_data.data.range(63, 32) = DCstim_amp[i];
//                synapse_data.data.range(95, 64) = ((i+1) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(127, 96) = DCstim_amp[i+1];
//                synapse_data.data.range(159, 128) = ((i+2) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(191, 160) = DCstim_amp[i+2];
//                synapse_data.data.range(223, 192) = ((i+3) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(255, 224) = DCstim_amp[i+3];
//                synapse_data.data.range(287, 256) = ((i+4) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(319, 288) = DCstim_amp[i+4];
//                synapse_data.data.range(351, 320) = ((i+5) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(383, 352) = DCstim_amp[i+5];
//                synapse_data.data.range(415, 384) = ((i+6) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(447, 416) = DCstim_amp[i+6];
//                synapse_data.data.range(479, 448) = ((i+7) << 8) & 0xFFFFFF00;
//                synapse_data.data.range(511, 480) = DCstim_amp[i+7];
//                bool write_synapse_data = false;
//                while (!write_synapse_data) {
//                    write_synapse_data = SynapseStream0.write_nb(synapse_data);
//                }
//            }
//        }
//        stream512u_t sync_data;
//        sync_data.data = 0;
//        sync_data.data.range(31, 0) = 0xFFFFFFFE;
//        bool write_sync_data = false;
//        while (!write_sync_data) {
//            write_sync_data = SynapseStream0.write_nb(sync_data);
//        }
//    }
//}

// Utility : pack 16 × 32-bit words into one 512-bit AXI beat
static inline stream512u_t pack512(const uint32_t w[16]) {
    #pragma HLS INLINE
    stream512u_t pkt;
    for (int i = 0; i < 16; ++i) {
        #pragma HLS UNROLL
        pkt.data.range((i + 1) * 32 - 1, i * 32) = w[i];
    }
    return pkt;
}

// Consume one 2048-bit spike stream and optionally record it
static inline void consume_and_record_stream(
    hls::stream<ap_uint<2048>> &in_stream,
    uint32_t                   *rec_array,
    uint32_t                    record_status,
    int                         stream_index)
{
    #pragma HLS INLINE
    const int WORDS_PER_SEG = 2048 / 32; // 64

    ap_uint<2048> spike;
    bool got_spike = false;
    while (!got_spike) {
        got_spike = in_stream.read_nb(spike);
    }

    if (record_status == 1) {
        for (int i = 0; i < WORDS_PER_SEG; ++i) {
            #pragma HLS UNROLL
            rec_array[stream_index * WORDS_PER_SEG + i] = spike.range((i + 1) * 32 - 1, i * 32);
        }
    }
}

// Synthesizable helper used by AxonLoader_group* functions to avoid lambdas
static inline void process_segment_impl(
    uint32_t                         *synapseList,
    int                                base,
    bool                               segment_enabled,
    hls::stream<stream2048u_t>       &in_s,
    hls::stream<ap_uint<2048>>       &out_s,
    hls::stream<stream512u_t>        &synapseStream,
    float                             *dcstim_amp)
{
    #pragma HLS INLINE
    const int SEG_SIZE = 2048;

    if (!segment_enabled) {
        ap_uint<2048> zero_spike;
        zero_spike = 0;
        bool sent_spike = false;
        while (!sent_spike) { sent_spike = out_s.write_nb(zero_spike); }
        return;
    }

    stream2048u_t spike;
    bool got_spike = false;
    while (!got_spike) { got_spike = in_s.read_nb(spike); }
    bool sent_spike = false;
    while (!sent_spike) { sent_spike = out_s.write_nb(spike.data); }

    for (int i = 0; i < SEG_SIZE; ++i) {
        #pragma HLS LOOP_TRIPCOUNT min=2048 max=2048
        if (!spike.data.bit(i)) continue;

        uint32_t offset = (base + i) * 10000;
        uint32_t header[16];
        #pragma HLS ARRAY_PARTITION variable=header complete dim=1
        for (int j = 0; j < 16; ++j) {
            #pragma HLS UNROLL
            header[j] = synapseList[offset + j];
        }
        uint32_t syn_cnt = header[0];
        float_to_uint32 conv_header; conv_header.u = header[1];
        dcstim_amp[base + i] = conv_header.f;

        int pkt_cnt = (syn_cnt + 15) >> 4;
        for (int p = 0; p < pkt_cnt; ++p) {
            uint32_t buf[16];
            #pragma HLS ARRAY_PARTITION variable=buf complete dim=1
            for (int k = 0; k < 16; ++k) {
                #pragma HLS UNROLL
                buf[k] = synapseList[offset + 16 + p * 16 + k];
            }
            bool sent_pkt = false;
            while (!sent_pkt) { sent_pkt = synapseStream.write_nb(pack512(buf)); }
        }
    }
}

void AxonLoader_group0(
    uint32_t                   *SynapseList0,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream0,
    hls::stream<stream2048u_t> &SpikeOutIn0,
    hls::stream<stream2048u_t> &SpikeOutIn1,
    hls::stream<stream2048u_t> &SpikeOutIn2,
    hls::stream<stream2048u_t> &SpikeOutIn3,
    hls::stream<ap_uint<2048>> &SpikeOut0,
    hls::stream<ap_uint<2048>> &SpikeOut1,
    hls::stream<ap_uint<2048>> &SpikeOut2,
    hls::stream<ap_uint<2048>> &SpikeOut3)        // ←-- trailing comma removed
{
    // Interface pragmas are only needed on the top kernel; remove here

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    // Prefer BRAM for storage instead of full partitioning
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList0[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // ─────────────────────────────────────────────
    // Compact processing for one 2 048-neuron segment
    // ─────────────────────────────────────────────
    // remove lambda for HLS; handled by process_segment_impl
    // ─────────────────────────────────────────────

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList0, 0           , seg_enable[0], SpikeOutIn0, SpikeOut0, SynapseStream0, DCstim_amp);
        process_segment_impl(SynapseList0, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn1, SpikeOut1, SynapseStream0, DCstim_amp);
        process_segment_impl(SynapseList0, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn2, SpikeOut2, SynapseStream0, DCstim_amp);
        process_segment_impl(SynapseList0, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn3, SpikeOut3, SynapseStream0, DCstim_amp);

        // DC-stimulus window
        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream0.write_nb(pack512(word)); }
            }
        }

        // sync marker
        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream0.write_nb(sync); }
    }
}

void AxonLoader_group1(
    uint32_t                   *SynapseList1,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream1,
    hls::stream<stream2048u_t> &SpikeOutIn4,
    hls::stream<stream2048u_t> &SpikeOutIn5,
    hls::stream<stream2048u_t> &SpikeOutIn6,
    hls::stream<stream2048u_t> &SpikeOutIn7,
    hls::stream<ap_uint<2048>> &SpikeOut4,
    hls::stream<ap_uint<2048>> &SpikeOut5,
    hls::stream<ap_uint<2048>> &SpikeOut6,
    hls::stream<ap_uint<2048>> &SpikeOut7)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList1[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList1, 0           , seg_enable[0], SpikeOutIn4 , SpikeOut4 , SynapseStream1, DCstim_amp);
        process_segment_impl(SynapseList1, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn5 , SpikeOut5 , SynapseStream1, DCstim_amp);
        process_segment_impl(SynapseList1, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn6 , SpikeOut6 , SynapseStream1, DCstim_amp);
        process_segment_impl(SynapseList1, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn7 , SpikeOut7 , SynapseStream1, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream1.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream1.write_nb(sync); }
    }
}

void AxonLoader_group2(
    uint32_t                   *SynapseList2,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream2,
    hls::stream<stream2048u_t> &SpikeOutIn8,
    hls::stream<stream2048u_t> &SpikeOutIn9,
    hls::stream<stream2048u_t> &SpikeOutIn10,
    hls::stream<stream2048u_t> &SpikeOutIn11,
    hls::stream<ap_uint<2048>> &SpikeOut8,
    hls::stream<ap_uint<2048>> &SpikeOut9,
    hls::stream<ap_uint<2048>> &SpikeOut10,
    hls::stream<ap_uint<2048>> &SpikeOut11)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList2[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList2, 0           , seg_enable[0], SpikeOutIn8 , SpikeOut8 , SynapseStream2, DCstim_amp);
        process_segment_impl(SynapseList2, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn9 , SpikeOut9 , SynapseStream2, DCstim_amp);
        process_segment_impl(SynapseList2, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn10, SpikeOut10, SynapseStream2, DCstim_amp);
        process_segment_impl(SynapseList2, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn11, SpikeOut11, SynapseStream2, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream2.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream2.write_nb(sync); }
    }
}

void AxonLoader_group3(
    uint32_t                   *SynapseList3,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream3,
    hls::stream<stream2048u_t> &SpikeOutIn12,
    hls::stream<stream2048u_t> &SpikeOutIn13,
    hls::stream<stream2048u_t> &SpikeOutIn14,
    hls::stream<stream2048u_t> &SpikeOutIn15,
    hls::stream<ap_uint<2048>> &SpikeOut12,
    hls::stream<ap_uint<2048>> &SpikeOut13,
    hls::stream<ap_uint<2048>> &SpikeOut14,
    hls::stream<ap_uint<2048>> &SpikeOut15)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList3[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList3, 0           , seg_enable[0], SpikeOutIn12, SpikeOut12, SynapseStream3, DCstim_amp);
        process_segment_impl(SynapseList3, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn13, SpikeOut13, SynapseStream3, DCstim_amp);
        process_segment_impl(SynapseList3, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn14, SpikeOut14, SynapseStream3, DCstim_amp);
        process_segment_impl(SynapseList3, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn15, SpikeOut15, SynapseStream3, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream3.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream3.write_nb(sync); }
    }
}

void AxonLoader_group4(
    uint32_t                   *SynapseList4,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream4,
    hls::stream<stream2048u_t> &SpikeOutIn16,
    hls::stream<stream2048u_t> &SpikeOutIn17,
    hls::stream<stream2048u_t> &SpikeOutIn18,
    hls::stream<stream2048u_t> &SpikeOutIn19,
    hls::stream<ap_uint<2048>> &SpikeOut16,
    hls::stream<ap_uint<2048>> &SpikeOut17,
    hls::stream<ap_uint<2048>> &SpikeOut18,
    hls::stream<ap_uint<2048>> &SpikeOut19)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList4[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList4, 0           , seg_enable[0], SpikeOutIn16, SpikeOut16, SynapseStream4, DCstim_amp);
        process_segment_impl(SynapseList4, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn17, SpikeOut17, SynapseStream4, DCstim_amp);
        process_segment_impl(SynapseList4, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn18, SpikeOut18, SynapseStream4, DCstim_amp);
        process_segment_impl(SynapseList4, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn19, SpikeOut19, SynapseStream4, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream4.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream4.write_nb(sync); }
    }
}
void AxonLoader_group5(
    uint32_t                   *SynapseList5,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream5,
    hls::stream<stream2048u_t> &SpikeOutIn20,
    hls::stream<stream2048u_t> &SpikeOutIn21,
    hls::stream<stream2048u_t> &SpikeOutIn22,
    hls::stream<stream2048u_t> &SpikeOutIn23,
    hls::stream<ap_uint<2048>> &SpikeOut20,
    hls::stream<ap_uint<2048>> &SpikeOut21,
    hls::stream<ap_uint<2048>> &SpikeOut22,
    hls::stream<ap_uint<2048>> &SpikeOut23)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList5[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList5, 0           , seg_enable[0], SpikeOutIn20, SpikeOut20, SynapseStream5, DCstim_amp);
        process_segment_impl(SynapseList5, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn21, SpikeOut21, SynapseStream5, DCstim_amp);
        process_segment_impl(SynapseList5, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn22, SpikeOut22, SynapseStream5, DCstim_amp);
        process_segment_impl(SynapseList5, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn23, SpikeOut23, SynapseStream5, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream5.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream5.write_nb(sync); }
    }
}
void AxonLoader_group6(
    uint32_t                   *SynapseList6,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream6,
    hls::stream<stream2048u_t> &SpikeOutIn24,
    hls::stream<stream2048u_t> &SpikeOutIn25,
    hls::stream<stream2048u_t> &SpikeOutIn26,
    hls::stream<stream2048u_t> &SpikeOutIn27,
    hls::stream<ap_uint<2048>> &SpikeOut24,
    hls::stream<ap_uint<2048>> &SpikeOut25,
    hls::stream<ap_uint<2048>> &SpikeOut26,
    hls::stream<ap_uint<2048>> &SpikeOut27)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList6[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList6, 0           , seg_enable[0], SpikeOutIn24, SpikeOut24, SynapseStream6, DCstim_amp);
        process_segment_impl(SynapseList6, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn25, SpikeOut25, SynapseStream6, DCstim_amp);
        process_segment_impl(SynapseList6, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn26, SpikeOut26, SynapseStream6, DCstim_amp);
        process_segment_impl(SynapseList6, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn27, SpikeOut27, SynapseStream6, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream6.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream6.write_nb(sync); }
    }
}
void AxonLoader_group7(
    uint32_t                   *SynapseList7,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream7,
    hls::stream<stream2048u_t> &SpikeOutIn28,
    hls::stream<stream2048u_t> &SpikeOutIn29,
    hls::stream<stream2048u_t> &SpikeOutIn30,
    hls::stream<stream2048u_t> &SpikeOutIn31,
    hls::stream<ap_uint<2048>> &SpikeOut28,
    hls::stream<ap_uint<2048>> &SpikeOut29,
    hls::stream<ap_uint<2048>> &SpikeOut30,
    hls::stream<ap_uint<2048>> &SpikeOut31)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList7[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList7, 0           , seg_enable[0], SpikeOutIn28, SpikeOut28, SynapseStream7, DCstim_amp);
        process_segment_impl(SynapseList7, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn29, SpikeOut29, SynapseStream7, DCstim_amp);
        process_segment_impl(SynapseList7, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn30, SpikeOut30, SynapseStream7, DCstim_amp);
        process_segment_impl(SynapseList7, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn31, SpikeOut31, SynapseStream7, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream7.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream7.write_nb(sync); }
    }
}

void AxonLoader_group8(
    uint32_t                   *SynapseList8,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream8,
    hls::stream<stream2048u_t> &SpikeOutIn32,
    hls::stream<stream2048u_t> &SpikeOutIn33,
    hls::stream<stream2048u_t> &SpikeOutIn34,
    hls::stream<stream2048u_t> &SpikeOutIn35,
    hls::stream<ap_uint<2048>> &SpikeOut32,
    hls::stream<ap_uint<2048>> &SpikeOut33,
    hls::stream<ap_uint<2048>> &SpikeOut34,
    hls::stream<ap_uint<2048>> &SpikeOut35)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList8[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList8, 0           , seg_enable[0], SpikeOutIn32, SpikeOut32, SynapseStream8, DCstim_amp);
        process_segment_impl(SynapseList8, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn33, SpikeOut33, SynapseStream8, DCstim_amp);
        process_segment_impl(SynapseList8, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn34, SpikeOut34, SynapseStream8, DCstim_amp);
        process_segment_impl(SynapseList8, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn35, SpikeOut35, SynapseStream8, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream8.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream8.write_nb(sync); }
    }
}

void AxonLoader_group9(
    uint32_t                   *SynapseList9,
    uint32_t                    SimulationTime,
    uint32_t                    DCstimStart,
    uint32_t                    DCstimTotal,
    hls::stream<stream512u_t>  &SynapseStream9,
    hls::stream<stream2048u_t> &SpikeOutIn36,
    hls::stream<stream2048u_t> &SpikeOutIn37,
    hls::stream<stream2048u_t> &SpikeOutIn38,
    hls::stream<stream2048u_t> &SpikeOutIn39,
    hls::stream<ap_uint<2048>> &SpikeOut36,
    hls::stream<ap_uint<2048>> &SpikeOut37,
    hls::stream<ap_uint<2048>> &SpikeOut38,
    hls::stream<ap_uint<2048>> &SpikeOut39)
{
    // No interface pragmas in sub-functions

    const int SEG_SIZE = 2048;
    const int MAX_NEURON = 8192;

    float DCstim_amp[MAX_NEURON];
    #pragma HLS BIND_STORAGE variable=DCstim_amp type=ram_1p impl=bram

    uint32_t NeuronTotal = SynapseList9[3];
    bool seg_enable[4] = {NeuronTotal > 0,
                          NeuronTotal > 2048,
                          NeuronTotal > 4096,
                          NeuronTotal > 6144};

    // remove lambda for HLS; handled by process_segment_impl

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        process_segment_impl(SynapseList9, 0           , seg_enable[0], SpikeOutIn36, SpikeOut36, SynapseStream9, DCstim_amp);
        process_segment_impl(SynapseList9, 1 * SEG_SIZE, seg_enable[1], SpikeOutIn37, SpikeOut37, SynapseStream9, DCstim_amp);
        process_segment_impl(SynapseList9, 2 * SEG_SIZE, seg_enable[2], SpikeOutIn38, SpikeOut38, SynapseStream9, DCstim_amp);
        process_segment_impl(SynapseList9, 3 * SEG_SIZE, seg_enable[3], SpikeOutIn39, SpikeOut39, SynapseStream9, DCstim_amp);

        if (t >= DCstimStart && t < DCstimStart + DCstimTotal) {
            for (uint32_t i = 0; i < NeuronTotal; i += 8) {
                #pragma HLS LOOP_TRIPCOUNT min=1 max=1024
                uint32_t word[16];
                #pragma HLS ARRAY_PARTITION variable=word complete dim=1
                for (int k = 0; k < 8; ++k) {
                    word[k * 2]     = ((i + k) << 8) & 0xFFFFFF00;
                    float_to_uint32 conv; conv.f = DCstim_amp[i + k];
                    word[k * 2 + 1] = conv.u;
                }
                bool sent_dc = false;
                while (!sent_dc) { sent_dc = SynapseStream9.write_nb(pack512(word)); }
            }
        }

        stream512u_t sync{};
        sync.data.range(31, 0) = 0xFFFFFFFE;
        bool sent_sync = false;
        while (!sent_sync) { sent_sync = SynapseStream9.write_nb(sync); }
    }
}

void SpikeRecorder_group0(
    uint32_t                    *SpikeRecorder0,
    uint32_t                     SimulationTime,
    uint32_t                     record_status,
    hls::stream<ap_uint<2048>>   &SpikeOut0,
    hls::stream<ap_uint<2048>>   &SpikeOut1,
    hls::stream<ap_uint<2048>>   &SpikeOut2,
    hls::stream<ap_uint<2048>>   &SpikeOut3,
    hls::stream<ap_uint<2048>>   &SpikeOut4,
    hls::stream<ap_uint<2048>>   &SpikeOut5,
    hls::stream<ap_uint<2048>>   &SpikeOut6,
    hls::stream<ap_uint<2048>>   &SpikeOut7,
    hls::stream<ap_uint<2048>>   &SpikeOut8,
    hls::stream<ap_uint<2048>>   &SpikeOut9
){
    // No interface pragmas in sub-functions

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        consume_and_record_stream(SpikeOut0, SpikeRecorder0, record_status, 0);
        consume_and_record_stream(SpikeOut1, SpikeRecorder0, record_status, 1);
        consume_and_record_stream(SpikeOut2, SpikeRecorder0, record_status, 2);
        consume_and_record_stream(SpikeOut3, SpikeRecorder0, record_status, 3);
        consume_and_record_stream(SpikeOut4, SpikeRecorder0, record_status, 4);
        consume_and_record_stream(SpikeOut5, SpikeRecorder0, record_status, 5);
        consume_and_record_stream(SpikeOut6, SpikeRecorder0, record_status, 6);
        consume_and_record_stream(SpikeOut7, SpikeRecorder0, record_status, 7);
        consume_and_record_stream(SpikeOut8, SpikeRecorder0, record_status, 8);
        consume_and_record_stream(SpikeOut9, SpikeRecorder0, record_status, 9);
    }
}

void SpikeRecorder_group1(
    uint32_t                    *SpikeRecorder1,
    uint32_t                     SimulationTime,
    uint32_t                     record_status,
    hls::stream<ap_uint<2048>>   &SpikeOut10,
    hls::stream<ap_uint<2048>>   &SpikeOut11,
    hls::stream<ap_uint<2048>>   &SpikeOut12,
    hls::stream<ap_uint<2048>>   &SpikeOut13,
    hls::stream<ap_uint<2048>>   &SpikeOut14,
    hls::stream<ap_uint<2048>>   &SpikeOut15,
    hls::stream<ap_uint<2048>>   &SpikeOut16,
    hls::stream<ap_uint<2048>>   &SpikeOut17,
    hls::stream<ap_uint<2048>>   &SpikeOut18,
    hls::stream<ap_uint<2048>>   &SpikeOut19
)
{
    // No interface pragmas in sub-functions

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        consume_and_record_stream(SpikeOut10, SpikeRecorder1, record_status, 0);
        consume_and_record_stream(SpikeOut11, SpikeRecorder1, record_status, 1);
        consume_and_record_stream(SpikeOut12, SpikeRecorder1, record_status, 2);
        consume_and_record_stream(SpikeOut13, SpikeRecorder1, record_status, 3);
        consume_and_record_stream(SpikeOut14, SpikeRecorder1, record_status, 4);
        consume_and_record_stream(SpikeOut15, SpikeRecorder1, record_status, 5);
        consume_and_record_stream(SpikeOut16, SpikeRecorder1, record_status, 6);
        consume_and_record_stream(SpikeOut17, SpikeRecorder1, record_status, 7);
        consume_and_record_stream(SpikeOut18, SpikeRecorder1, record_status, 8);
        consume_and_record_stream(SpikeOut19, SpikeRecorder1, record_status, 9);
    }
}

void SpikeRecorder_group2(
    uint32_t                    *SpikeRecorder2,
    uint32_t                     SimulationTime,
    uint32_t                     record_status,
    hls::stream<ap_uint<2048>>   &SpikeOut20,
    hls::stream<ap_uint<2048>>   &SpikeOut21,
    hls::stream<ap_uint<2048>>   &SpikeOut22,
    hls::stream<ap_uint<2048>>   &SpikeOut23,
    hls::stream<ap_uint<2048>>   &SpikeOut24,
    hls::stream<ap_uint<2048>>   &SpikeOut25,
    hls::stream<ap_uint<2048>>   &SpikeOut26,
    hls::stream<ap_uint<2048>>   &SpikeOut27,
    hls::stream<ap_uint<2048>>   &SpikeOut28,
    hls::stream<ap_uint<2048>>   &SpikeOut29
)
{   
    // No interface pragmas in sub-functions

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        consume_and_record_stream(SpikeOut20, SpikeRecorder2, record_status, 0);
        consume_and_record_stream(SpikeOut21, SpikeRecorder2, record_status, 1);
        consume_and_record_stream(SpikeOut22, SpikeRecorder2, record_status, 2);
        consume_and_record_stream(SpikeOut23, SpikeRecorder2, record_status, 3);
        consume_and_record_stream(SpikeOut24, SpikeRecorder2, record_status, 4);
        consume_and_record_stream(SpikeOut25, SpikeRecorder2, record_status, 5);
        consume_and_record_stream(SpikeOut26, SpikeRecorder2, record_status, 6);
        consume_and_record_stream(SpikeOut27, SpikeRecorder2, record_status, 7);
        consume_and_record_stream(SpikeOut28, SpikeRecorder2, record_status, 8);
        consume_and_record_stream(SpikeOut29, SpikeRecorder2, record_status, 9);
    }
}   

void SpikeRecorder_group3(
    uint32_t                    *SpikeRecorder3,
    uint32_t                     SimulationTime,
    uint32_t                     record_status,
    hls::stream<ap_uint<2048>>   &SpikeOut30,
    hls::stream<ap_uint<2048>>   &SpikeOut31,
    hls::stream<ap_uint<2048>>   &SpikeOut32,
    hls::stream<ap_uint<2048>>   &SpikeOut33,
    hls::stream<ap_uint<2048>>   &SpikeOut34,
    hls::stream<ap_uint<2048>>   &SpikeOut35,
    hls::stream<ap_uint<2048>>   &SpikeOut36,
    hls::stream<ap_uint<2048>>   &SpikeOut37,
    hls::stream<ap_uint<2048>>   &SpikeOut38,
    hls::stream<ap_uint<2048>>   &SpikeOut39
)
{
    // No interface pragmas in sub-functions

    for (uint32_t t = 0; t < SimulationTime; ++t) {
        consume_and_record_stream(SpikeOut30, SpikeRecorder3, record_status, 0);
        consume_and_record_stream(SpikeOut31, SpikeRecorder3, record_status, 1);
        consume_and_record_stream(SpikeOut32, SpikeRecorder3, record_status, 2);
        consume_and_record_stream(SpikeOut33, SpikeRecorder3, record_status, 3);
        consume_and_record_stream(SpikeOut34, SpikeRecorder3, record_status, 4);
        consume_and_record_stream(SpikeOut35, SpikeRecorder3, record_status, 5);
        consume_and_record_stream(SpikeOut36, SpikeRecorder3, record_status, 6);
        consume_and_record_stream(SpikeOut37, SpikeRecorder3, record_status, 7);
        consume_and_record_stream(SpikeOut38, SpikeRecorder3, record_status, 8);
        consume_and_record_stream(SpikeOut39, SpikeRecorder3, record_status, 9);
    }
}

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
)
{
    #pragma HLS INTERFACE m_axi port=SynapseList0 offset=slave bundle=gmem0
    #pragma HLS INTERFACE m_axi port=SynapseList1 offset=slave bundle=gmem1
    #pragma HLS INTERFACE m_axi port=SynapseList2 offset=slave bundle=gmem2
    #pragma HLS INTERFACE m_axi port=SynapseList3 offset=slave bundle=gmem3
    #pragma HLS INTERFACE m_axi port=SynapseList4 offset=slave bundle=gmem4
    #pragma HLS INTERFACE m_axi port=SynapseList5 offset=slave bundle=gmem5
    #pragma HLS INTERFACE m_axi port=SynapseList6 offset=slave bundle=gmem6
    #pragma HLS INTERFACE m_axi port=SynapseList7 offset=slave bundle=gmem7
    #pragma HLS INTERFACE m_axi port=SynapseList8 offset=slave bundle=gmem8
    #pragma HLS INTERFACE m_axi port=SynapseList9 offset=slave bundle=gmem9
    #pragma HLS INTERFACE m_axi port=SpikeRecorder0 offset=slave bundle=gmem10
    #pragma HLS INTERFACE m_axi port=SpikeRecorder1 offset=slave bundle=gmem11
    #pragma HLS INTERFACE m_axi port=SpikeRecorder2 offset=slave bundle=gmem12
    #pragma HLS INTERFACE m_axi port=SpikeRecorder3 offset=slave bundle=gmem13

    #pragma HLS INTERFACE axis port=SpikeOutIn0 bundle=AXIS_IN
    #pragma HLS INTERFACE axis port=SpikeOutIn1
    #pragma HLS INTERFACE axis port=SpikeOutIn2
    #pragma HLS INTERFACE axis port=SpikeOutIn3
    #pragma HLS INTERFACE axis port=SpikeOutIn4
    #pragma HLS INTERFACE axis port=SpikeOutIn5
    #pragma HLS INTERFACE axis port=SpikeOutIn6
    #pragma HLS INTERFACE axis port=SpikeOutIn7
    #pragma HLS INTERFACE axis port=SpikeOutIn8
    #pragma HLS INTERFACE axis port=SpikeOutIn9
    #pragma HLS INTERFACE axis port=SpikeOutIn10
    #pragma HLS INTERFACE axis port=SpikeOutIn11
    #pragma HLS INTERFACE axis port=SpikeOutIn12
    #pragma HLS INTERFACE axis port=SpikeOutIn13
    #pragma HLS INTERFACE axis port=SpikeOutIn14
    #pragma HLS INTERFACE axis port=SpikeOutIn15
    #pragma HLS INTERFACE axis port=SpikeOutIn16
    #pragma HLS INTERFACE axis port=SpikeOutIn17
    #pragma HLS INTERFACE axis port=SpikeOutIn18
    #pragma HLS INTERFACE axis port=SpikeOutIn19
    #pragma HLS INTERFACE axis port=SpikeOutIn20
    #pragma HLS INTERFACE axis port=SpikeOutIn21
    #pragma HLS INTERFACE axis port=SpikeOutIn22
    #pragma HLS INTERFACE axis port=SpikeOutIn23
    #pragma HLS INTERFACE axis port=SpikeOutIn24
    #pragma HLS INTERFACE axis port=SpikeOutIn25
    #pragma HLS INTERFACE axis port=SpikeOutIn26
    #pragma HLS INTERFACE axis port=SpikeOutIn27
    #pragma HLS INTERFACE axis port=SpikeOutIn28
    #pragma HLS INTERFACE axis port=SpikeOutIn29
    #pragma HLS INTERFACE axis port=SpikeOutIn30
    #pragma HLS INTERFACE axis port=SpikeOutIn31
    #pragma HLS INTERFACE axis port=SpikeOutIn32
    #pragma HLS INTERFACE axis port=SpikeOutIn33
    #pragma HLS INTERFACE axis port=SpikeOutIn34
    #pragma HLS INTERFACE axis port=SpikeOutIn35
    #pragma HLS INTERFACE axis port=SpikeOutIn36
    #pragma HLS INTERFACE axis port=SpikeOutIn37
    #pragma HLS INTERFACE axis port=SpikeOutIn38
    #pragma HLS INTERFACE axis port=SpikeOutIn39
    #pragma HLS INTERFACE axis port=SynapseStream0 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream1 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream2 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream3 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream4 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream5 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream6 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream7 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream8 bundle=AXIS_OUT
    #pragma HLS INTERFACE axis port=SynapseStream9 bundle=AXIS_OUT

    hls::stream<ap_uint<2048>> SpikeOut0, SpikeOut1, SpikeOut2, SpikeOut3, SpikeOut4, SpikeOut5, SpikeOut6, SpikeOut7, SpikeOut8, SpikeOut9;
    hls::stream<ap_uint<2048>> SpikeOut10, SpikeOut11, SpikeOut12, SpikeOut13, SpikeOut14, SpikeOut15, SpikeOut16, SpikeOut17, SpikeOut18, SpikeOut19;
    hls::stream<ap_uint<2048>> SpikeOut20, SpikeOut21, SpikeOut22, SpikeOut23, SpikeOut24, SpikeOut25, SpikeOut26, SpikeOut27, SpikeOut28, SpikeOut29;
    hls::stream<ap_uint<2048>> SpikeOut30, SpikeOut31, SpikeOut32, SpikeOut33, SpikeOut34, SpikeOut35, SpikeOut36, SpikeOut37, SpikeOut38, SpikeOut39;

    #pragma HLS STREAM variable=SpikeOut0 depth=128
    #pragma HLS STREAM variable=SpikeOut1 depth=128
    #pragma HLS STREAM variable=SpikeOut2 depth=128
    #pragma HLS STREAM variable=SpikeOut3 depth=128
    #pragma HLS STREAM variable=SpikeOut4 depth=128
    #pragma HLS STREAM variable=SpikeOut5 depth=128
    #pragma HLS STREAM variable=SpikeOut6 depth=128
    #pragma HLS STREAM variable=SpikeOut7 depth=128
    #pragma HLS STREAM variable=SpikeOut8 depth=128
    #pragma HLS STREAM variable=SpikeOut9 depth=128
    #pragma HLS STREAM variable=SpikeOut10 depth=128
    #pragma HLS STREAM variable=SpikeOut11 depth=128
    #pragma HLS STREAM variable=SpikeOut12 depth=128
    #pragma HLS STREAM variable=SpikeOut13 depth=128
    #pragma HLS STREAM variable=SpikeOut14 depth=128
    #pragma HLS STREAM variable=SpikeOut15 depth=128
    #pragma HLS STREAM variable=SpikeOut16 depth=128
    #pragma HLS STREAM variable=SpikeOut17 depth=128
    #pragma HLS STREAM variable=SpikeOut18 depth=128
    #pragma HLS STREAM variable=SpikeOut19 depth=128
    #pragma HLS STREAM variable=SpikeOut20 depth=128
    #pragma HLS STREAM variable=SpikeOut21 depth=128
    #pragma HLS STREAM variable=SpikeOut22 depth=128
    #pragma HLS STREAM variable=SpikeOut23 depth=128
    #pragma HLS STREAM variable=SpikeOut24 depth=128
    #pragma HLS STREAM variable=SpikeOut25 depth=128
    #pragma HLS STREAM variable=SpikeOut26 depth=128
    #pragma HLS STREAM variable=SpikeOut27 depth=128
    #pragma HLS STREAM variable=SpikeOut28 depth=128
    #pragma HLS STREAM variable=SpikeOut29 depth=128
    #pragma HLS STREAM variable=SpikeOut30 depth=128
    #pragma HLS STREAM variable=SpikeOut31 depth=128
    #pragma HLS STREAM variable=SpikeOut32 depth=128
    #pragma HLS STREAM variable=SpikeOut33 depth=128
    #pragma HLS STREAM variable=SpikeOut34 depth=128
    #pragma HLS STREAM variable=SpikeOut35 depth=128
    #pragma HLS STREAM variable=SpikeOut36 depth=128
    #pragma HLS STREAM variable=SpikeOut37 depth=128
    #pragma HLS STREAM variable=SpikeOut38 depth=128
    #pragma HLS STREAM variable=SpikeOut39 depth=128

    #pragma HLS DATAFLOW
    AxonLoader_group0(SynapseList0, SimulationTime, DCstimStart, DCstimTotal, SynapseStream0, SpikeOutIn0, SpikeOutIn1, SpikeOutIn2, SpikeOutIn3, SpikeOut0, SpikeOut1, SpikeOut2, SpikeOut3);
    AxonLoader_group1(SynapseList1, SimulationTime, DCstimStart, DCstimTotal, SynapseStream1, SpikeOutIn4, SpikeOutIn5, SpikeOutIn6, SpikeOutIn7, SpikeOut4, SpikeOut5, SpikeOut6, SpikeOut7);
    AxonLoader_group2(SynapseList2, SimulationTime, DCstimStart, DCstimTotal, SynapseStream2, SpikeOutIn8, SpikeOutIn9, SpikeOutIn10, SpikeOutIn11, SpikeOut8, SpikeOut9, SpikeOut10, SpikeOut11);
    AxonLoader_group3(SynapseList3, SimulationTime, DCstimStart, DCstimTotal, SynapseStream3, SpikeOutIn12, SpikeOutIn13, SpikeOutIn14, SpikeOutIn15, SpikeOut12, SpikeOut13, SpikeOut14, SpikeOut15);
    AxonLoader_group4(SynapseList4, SimulationTime, DCstimStart, DCstimTotal, SynapseStream4, SpikeOutIn16, SpikeOutIn17, SpikeOutIn18, SpikeOutIn19, SpikeOut16, SpikeOut17, SpikeOut18, SpikeOut19);
    AxonLoader_group5(SynapseList5, SimulationTime, DCstimStart, DCstimTotal, SynapseStream5, SpikeOutIn20, SpikeOutIn21, SpikeOutIn22, SpikeOutIn23, SpikeOut20, SpikeOut21, SpikeOut22, SpikeOut23);
    AxonLoader_group6(SynapseList6, SimulationTime, DCstimStart, DCstimTotal, SynapseStream6, SpikeOutIn24, SpikeOutIn25, SpikeOutIn26, SpikeOutIn27, SpikeOut24, SpikeOut25, SpikeOut26, SpikeOut27);
    AxonLoader_group7(SynapseList7, SimulationTime, DCstimStart, DCstimTotal, SynapseStream7, SpikeOutIn28, SpikeOutIn29, SpikeOutIn30, SpikeOutIn31, SpikeOut28, SpikeOut29, SpikeOut30, SpikeOut31);
    AxonLoader_group8(SynapseList8, SimulationTime, DCstimStart, DCstimTotal, SynapseStream8, SpikeOutIn32, SpikeOutIn33, SpikeOutIn34, SpikeOutIn35, SpikeOut32, SpikeOut33, SpikeOut34, SpikeOut35);
    AxonLoader_group9(SynapseList9, SimulationTime, DCstimStart, DCstimTotal, SynapseStream9, SpikeOutIn36, SpikeOutIn37, SpikeOutIn38, SpikeOutIn39, SpikeOut36, SpikeOut37, SpikeOut38, SpikeOut39);
    SpikeRecorder_group0(SpikeRecorder0, SimulationTime, record_status, SpikeOut0, SpikeOut1, SpikeOut2, SpikeOut3, SpikeOut4, SpikeOut5, SpikeOut6, SpikeOut7, SpikeOut8, SpikeOut9);
    SpikeRecorder_group1(SpikeRecorder1, SimulationTime, record_status, SpikeOut10, SpikeOut11, SpikeOut12, SpikeOut13, SpikeOut14, SpikeOut15, SpikeOut16, SpikeOut17, SpikeOut18, SpikeOut19);
    SpikeRecorder_group2(SpikeRecorder2, SimulationTime, record_status, SpikeOut20, SpikeOut21, SpikeOut22, SpikeOut23, SpikeOut24, SpikeOut25, SpikeOut26, SpikeOut27, SpikeOut28, SpikeOut29);
    SpikeRecorder_group3(SpikeRecorder3, SimulationTime, record_status, SpikeOut30, SpikeOut31, SpikeOut32, SpikeOut33, SpikeOut34, SpikeOut35, SpikeOut36, SpikeOut37, SpikeOut38, SpikeOut39);
}