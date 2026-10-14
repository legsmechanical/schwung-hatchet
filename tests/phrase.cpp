/* Renders one fixed performance (Loose 0, so it is deterministic) to raw
 * int16 mono, for comparing two builds of the engine sample by sample:
 *   c++ -Isrc/dsp tests/phrase.cpp -o build/phrase && build/phrase out.raw
 * Include path picks the engine: -DENGINE='"path/to/hatchet_plugin.cpp"'. */
#ifndef ENGINE
#define ENGINE "../src/dsp/hatchet_plugin.cpp"
#endif
#include ENGINE
#include <vector>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm;
static void ms(int m) { int16_t b[256]; for (int i = 0; i < 44100 * m / 1000 / 128; i++) { api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
int main(int argc, char **argv) {
    api = move_plugin_init_v2(NULL); inst = api->create_instance(NULL, NULL);
    api->set_param(inst, "loose", argc > 2 ? argv[2] : "0");
    const int E[6] = {40, 47, 52, 56, 59, 64}, Am[5] = {45, 52, 57, 60, 64};
    ms(100);
    for (int i = 0; i < 6; i++) { midi(0x90, E[i], 105 - 2 * i); ms(14); } ms(900);          /* strum, hold */
    for (int i = 0; i < 6; i++) midi(0x80, E[i], 0); ms(300);
    api->set_param(inst, "ring", "100");
    for (int r = 0; r < 2; r++) for (int i = 0; i < 5; i++) { midi(0x90, Am[i], 95); ms(180); midi(0x80, Am[i], 0); }   /* arpeggio, let ring */
    ms(900); api->set_param(inst, "ring", "0"); ms(300);
    api->set_param(inst, "mute", "1");                                                         /* palm mutes */
    for (int i = 0; i < 8; i++) { midi(0x90, 40, 112); midi(0x90, 47, 110); ms(150); midi(0x80, 40, 0); midi(0x80, 47, 0); ms(40); }
    api->set_param(inst, "mute", "0"); ms(200);
    midi(0x90, 74, 110); ms(200);                                                              /* a bend */
    for (int i = 0; i <= 50; i++) { int v = 8192 + i * 8191 / 50; midi(0xE0, v & 0x7f, v >> 7); ms(6); }
    ms(600); midi(0xE0, 0, 0x40); midi(0x80, 74, 0); ms(300);
    api->set_param(inst, "pickup", "5"); midi(0x90, 88, 110); ms(500); midi(0x80, 88, 0); ms(200);   /* top note, another pickup */
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
