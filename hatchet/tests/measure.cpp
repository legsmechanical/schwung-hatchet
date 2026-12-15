/* Renders single test cases to mono int16 raw, for tone measurements.
 *   measure out.raw note <midi> <pickup> [mute 0-100]     one pick, 1.5 s
 *   measure out.raw bend <pickup>                          G3 chord ringing, then a bend on the top note
 *   measure out.raw slide <pickup>                         A4 picked, slid up to E5 (7 frets) legato */
#ifndef ENGINE
#define ENGINE "../src/dsp/hatchet_plugin.cpp"
#endif
#include ENGINE
#include <vector>
#include <string>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm;
static void ms(int m) { int16_t b[256]; for (int i = 0; i < 44100 * m / 1000 / 128; i++) { api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
int main(int argc, char **argv) {
    api = move_plugin_init_v2(NULL); inst = api->create_instance(NULL, NULL);
    api->set_param(inst, "loose", "0"); api->set_param(inst, "stroke", "Down Only");
    std::string c = argv[2];
    if (c == "note") {
        api->set_param(inst, "pickup", argv[4]);
        if (argc > 5 && atoi(argv[5]) > 0) { api->set_param(inst, "mute", "1"); api->set_param(inst, "mute_dep", argv[5]); }
        ms(50); midi(0x90, (uint8_t)atoi(argv[3]), 110); ms(1500);
    } else if (c == "bend") {
        api->set_param(inst, "pickup", argv[3]); api->set_param(inst, "ring", "100");
        ms(50); for (int n : {43, 47, 50, 55, 59, 67}) midi(0x90, n, 105); ms(600);
        for (int i = 0; i <= 50; i++) { int v = 8192 + i * 8191 / 50; midi(0xE0, v & 0x7f, v >> 7); ms(6); }
        ms(1200);
    } else if (c == "slide") {
        api->set_param(inst, "pickup", argv[3]);
        ms(50); midi(0x90, 69, 110); ms(400); midi(0x90, 76, 100); ms(60); midi(0x80, 69, 0); ms(1500);
    }
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
