/* Offline: mono 16-bit WAV -> lightweight amp -> WAV, with a realtime factor.
 * amp_run in out voice gain cab bass mid treble presence [os=2]
 * The gain stages run at os x the sample rate between two half-band filters. */
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <vector>
#include "faust_shim.h"
#include "generated/dsp_amp_pre.hpp"
#include "generated/dsp_amp_post.hpp"
enum { HB = 47 };
struct Halfband {            /* windowed-sinc half-band FIR, used for both directions */
    float h[HB], z[HB]; int p = 0;
    Halfband() { for (int i = 0; i < HB; i++) { int k = i - HB / 2; double s = k ? sin(M_PI * k / 2) / (M_PI * k) : 0.5;
                     h[i] = (float)(s * (0.42 - 0.5 * cos(2 * M_PI * i / (HB - 1)) + 0.08 * cos(4 * M_PI * i / (HB - 1)))); z[i] = 0; } }
    float run(float x) { z[p] = x; float a = 0; int q = p; for (int i = 0; i < HB; i++) { a += h[i] * z[q]; if (--q < 0) q = HB - 1; } if (++p == HB) p = 0; return a; }
};
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); fseek(f, 44, SEEK_SET);
    std::vector<int16_t> pcm; int16_t v; while (fread(&v, 2, 1, f) == 1) pcm.push_back(v); fclose(f);
    int os = argc > 10 ? atoi(argv[10]) : 2;
    DSP_AmpPre pre; DSP_AmpPost post; ZoneMap zp, zq; pre.init(44100 * os); pre.buildUserInterface(&zp); post.init(44100); post.buildUserInterface(&zq);
    const char *names[7] = {"Voice", "Gain", "Cab", "Bass", "Mid", "Treble", "Presence"};
    for (int i = 0; i < 7; i++) for (ZoneMap *z : {&zp, &zq}) { FAUSTFLOAT *p = z->find(names[i]); if (p) *p = atof(argv[3 + i]); }
    Halfband up, down;
    size_t n = pcm.size() / 128 * 128; std::vector<float> out(n); float in[256], mid[256], dn[128];
    clock_t t0 = clock(); const int REP = 10;
    for (int rep = 0; rep < REP; rep++)
        for (size_t i = 0; i < n; i += 128) {
            if (os == 2) {
                for (int k = 0; k < 128; k++) { float x = pcm[i + k] / 32768.0f; in[2 * k] = up.run(2 * x); in[2 * k + 1] = up.run(0); }
                FAUSTFLOAT *ci[1] = {in}, *co[1] = {mid}; pre.compute(256, ci, co);
                for (int k = 0; k < 128; k++) { down.run(mid[2 * k]); dn[k] = down.run(mid[2 * k + 1]); }
            } else {
                for (int k = 0; k < 128; k++) in[k] = pcm[i + k] / 32768.0f;
                FAUSTFLOAT *ci[1] = {in}, *co[1] = {dn}; pre.compute(128, ci, co);
            }
            FAUSTFLOAT *ci[1] = {dn}, *co[1] = {&out[i]}; post.compute(128, ci, co);
        }
    double cpu = (double)(clock() - t0) / CLOCKS_PER_SEC;
    float peak = 1e-9f; for (float x : out) { if (x != x) { printf("NaN!\n"); return 1; } peak = fmaxf(peak, fabsf(x)); }
    f = fopen(argv[2], "wb");
    uint32_t bytes = n * 2, rate = 44100, br = rate * 2, riff = 36 + bytes, fs = 16; uint16_t ch = 1, bits = 16, fmt = 1, al = 2;
    fwrite("RIFF",1,4,f); fwrite(&riff,4,1,f); fwrite("WAVEfmt ",1,8,f); fwrite(&fs,4,1,f); fwrite(&fmt,2,1,f); fwrite(&ch,2,1,f);
    fwrite(&rate,4,1,f); fwrite(&br,4,1,f); fwrite(&al,2,1,f); fwrite(&bits,2,1,f); fwrite("data",1,4,f); fwrite(&bytes,4,1,f);
    for (float x : out) { int16_t q = (int16_t)(x / peak * 0.89f * 32767); fwrite(&q, 2, 1, f); }
    fclose(f); printf("%s: peak %.2f, %.0fx realtime (os %d)\n", argv[2], peak, n * (double)REP / 44100.0 / cpu, os); return 0;
}
