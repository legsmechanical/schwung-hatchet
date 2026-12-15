/* Offline: mono 16-bit WAV -> a .nam model (NeuralAudio, 128-frame blocks, as the Move module runs it) -> stand-in cab -> WAV. */
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <ctime>
#include "NeuralAudio/NeuralModel.h"
#include "faust_shim.h"
#include "generated/dsp_cab.hpp"
int main(int argc, char **argv) {
    if (argc < 5) { printf("nam_run in.wav model.nam out.wav in_dB\n"); return 1; }
    FILE *f = fopen(argv[1], "rb"); fseek(f, 44, SEEK_SET);
    std::vector<int16_t> pcm; int16_t v; while (fread(&v, 2, 1, f) == 1) pcm.push_back(v); fclose(f);
    NeuralAudio::NeuralModel::SetDefaultMaxAudioBufferSize(128);
    NeuralAudio::NeuralModel *m = NeuralAudio::NeuralModel::CreateFromFile(argv[2]);
    if (!m) { printf("model failed to load\n"); return 1; }
    printf("model rate %.0f Hz, recommended in %+.1f dB\n", m->GetSampleRate(), m->GetRecommendedInputDBAdjustment());
    float ig = powf(10, atof(argv[4]) / 20);
    DSP_Cab cab; cab.init(44100);
    size_t n = pcm.size() / 128 * 128; std::vector<float> out(n);
    float in[128], tmp[128];
    clock_t t0 = clock();
    for (size_t i = 0; i < n; i += 128) {
        for (int k = 0; k < 128; k++) in[k] = pcm[i + k] / 32768.0f * ig;
        m->Process(in, tmp, 128);
        if (argc > 5) { for (int k = 0; k < 128; k++) out[i + k] = tmp[k]; } else { FAUSTFLOAT *ci[1] = {tmp}, *co[1] = {&out[i]}; cab.compute(128, ci, co); }
    }
    printf("%.0fx realtime\n", n / 44100.0 / ((double)(clock() - t0) / CLOCKS_PER_SEC));
    float peak = 1e-9f; for (float x : out) peak = fmaxf(peak, fabsf(x));
    f = fopen(argv[3], "wb");
    uint32_t bytes = n * 2, rate = 44100, br = rate * 2, riff = 36 + bytes, fs = 16; uint16_t ch = 1, bits = 16, fmt = 1, al = 2;
    fwrite("RIFF",1,4,f); fwrite(&riff,4,1,f); fwrite("WAVEfmt ",1,8,f); fwrite(&fs,4,1,f); fwrite(&fmt,2,1,f); fwrite(&ch,2,1,f);
    fwrite(&rate,4,1,f); fwrite(&br,4,1,f); fwrite(&al,2,1,f); fwrite(&bits,2,1,f); fwrite("data",1,4,f); fwrite(&bytes,4,1,f);
    for (float x : out) { int16_t q = (int16_t)(x / peak * 0.89f * 32767); fwrite(&q, 2, 1, f); }
    fclose(f); printf("wrote %s (peak before normalising %.2f)\n", argv[3], peak); return 0;
}
