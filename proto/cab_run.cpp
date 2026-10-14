/* cab_run in.wav out.wav light|standin : a cabinet alone, no normalising */
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include "faust_shim.h"
#include "generated/dsp_cab.hpp"
#include "generated/dsp_cab_light.hpp"
int main(int, char **argv) {
    FILE *f = fopen(argv[1], "rb"); char hdr[44]; fread(hdr, 1, 44, f);
    std::vector<int16_t> pcm; int16_t v; while (fread(&v, 2, 1, f) == 1) pcm.push_back(v); fclose(f);
    DSP_Cab a; DSP_CabLight b; a.init(44100); b.init(44100); dsp *d = strcmp(argv[3], "light") ? (dsp *)&a : (dsp *)&b;
    std::vector<float> in(pcm.size()), out(pcm.size()); for (size_t i = 0; i < pcm.size(); i++) in[i] = pcm[i] / 32768.0f * 0.25f;
    FAUSTFLOAT *ci[1] = {in.data()}, *co[1] = {out.data()}; d->compute((int)pcm.size(), ci, co);
    float pk = 1e-9f; for (float x : out) if (x > pk) pk = x; else if (-x > pk) pk = -x;
    f = fopen(argv[2], "wb"); fwrite(hdr, 1, 44, f); for (float x : out) { int16_t q = (int16_t)(x / pk * 0.89f * 32767); fwrite(&q, 2, 1, f); } fclose(f); return 0;
}
