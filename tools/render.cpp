/* Offline: a 16-bit WAV (mono or stereo, 44.1 kHz) through HATCHET AMP to a
 * stereo 16-bit WAV.  render in.wav out.wav [key=value ...] */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "render in.wav out.wav [key=value ...]\n"); return 2; }
    FILE *f = fopen(argv[1], "rb"); if (!f) return 1;
    uint8_t h[44]; if (fread(h, 1, 44, f) != 44) return 1;
    int ch = h[22];
    std::vector<int16_t> in; int16_t v; while (fread(&v, 2, 1, f) == 1) in.push_back(v); fclose(f);
    size_t n = in.size() / ch; n = (n + 127) / 128 * 128 + 44100;   /* plus a second of tail */
    std::vector<int16_t> io(2 * n, 0);
    for (size_t i = 0; i < in.size() / ch; i++) io[2 * i] = io[2 * i + 1] = ch == 2 ? (int16_t)((in[2 * i] + in[2 * i + 1]) / 2) : in[i];
    audio_fx_api_v2_t *api = move_audio_fx_init_v2(NULL);
    void *inst = api->create_instance(NULL, NULL);
    for (int i = 3; i < argc; i++) { char k[32]; const char *eq = strchr(argv[i], '='); if (!eq) continue;
        snprintf(k, sizeof k, "%.*s", (int)(eq - argv[i]), argv[i]); api->set_param(inst, k, eq + 1); }
    for (size_t i = 0; i < n; i += 128) api->process_block(inst, &io[2 * i], 128);
    f = fopen(argv[2], "wb");
    uint32_t bytes = (uint32_t)(io.size() * 2), rate = 44100, br = rate * 4, riff = 36 + bytes, fs = 16; uint16_t c2 = 2, bits = 16, fmt = 1, al = 4;
    fwrite("RIFF",1,4,f); fwrite(&riff,4,1,f); fwrite("WAVEfmt ",1,8,f); fwrite(&fs,4,1,f); fwrite(&fmt,2,1,f); fwrite(&c2,2,1,f);
    fwrite(&rate,4,1,f); fwrite(&br,4,1,f); fwrite(&al,2,1,f); fwrite(&bits,2,1,f); fwrite("data",1,4,f); fwrite(&bytes,4,1,f);
    fwrite(io.data(), 2, io.size(), f); fclose(f);
    return 0;
}
