/* Before/after renders for weight, palm mute, bends and slides. Mono int16 raw.
 *   demo_feel out.raw chug|lead|riff      (compile with -DENGINE to pick the engine) */
#ifndef ENGINE
#define ENGINE "../src/dsp/hatchet_plugin.cpp"
#endif
#include ENGINE
#include <vector>
#include <string>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm;
static void ms(int m) { int16_t b[256]; for (int i = 0; i < 44100 * m / 1000 / 128; i++) { api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
static void hit(std::vector<int> n, int v, int len, int gap) { for (int x : n) midi(0x90, x, v); ms(len); for (int x : n) midi(0x80, x, 0); ms(gap); }
int main(int, char **argv) {
    api = move_plugin_init_v2(NULL); inst = api->create_instance(NULL, NULL);
    std::string c = argv[2]; ms(100);
    if (c == "chug") {            /* E5 eighths at 140 bpm: palm mute 70%, then 100%, then open accents in between */
        api->set_param(inst, "pickup", "5");
        for (int d : {70, 100}) { api->set_param(inst, "mute", "1"); api->set_param(inst, "mute_dep", d == 70 ? "70" : "100");
            for (int i = 0; i < 12; i++) hit({40, 47, 52}, 112, 190, 24); ms(250); }
        for (int bar = 0; bar < 2; bar++) { api->set_param(inst, "mute", "1"); for (int i = 0; i < 6; i++) hit({40, 47, 52}, 110, 190, 24);
            api->set_param(inst, "mute", "0"); hit({43, 50, 55}, 120, 400, 30); hit({45, 52, 57}, 120, 400, 30); }
        ms(500);
    } else if (c == "lead") {     /* a bend inside a ringing chord, a bend-and-release lick, a slide, hammer-ons */
        api->set_param(inst, "pickup", "7"); api->set_param(inst, "ring", "60");
        for (int n : {50, 57, 62, 66}) midi(0x90, n, 100); ms(500);
        midi(0x90, 69, 110); ms(250);
        for (int i = 0; i <= 60; i++) { int v = 8192 + i * 8191 / 60; midi(0xE0, v & 0x7f, v >> 7); ms(5); } ms(700);
        for (int i = 60; i >= 0; i--) { int v = 8192 + i * 8191 / 60; midi(0xE0, v & 0x7f, v >> 7); ms(4); }
        ms(300); for (int n : {50, 57, 62, 66, 69}) midi(0x80, n, 0); api->set_param(inst, "ring", "0"); ms(300);
        midi(0x90, 74, 112); ms(150); for (int i = 0; i <= 50; i++) { int v = 8192 + i * 8191 / 50; midi(0xE0, v & 0x7f, v >> 7); ms(5); }
        ms(400); for (int i = 50; i >= 0; i--) { int v = 8192 + i * 8191 / 50; midi(0xE0, v & 0x7f, v >> 7); ms(5); } ms(150); midi(0x80, 74, 0); ms(200);
        midi(0x90, 69, 110); ms(300); midi(0x90, 76, 100); ms(60); midi(0x80, 69, 0); ms(700); midi(0x80, 76, 0); ms(200);
        midi(0x90, 76, 110); ms(160); midi(0x90, 79, 100); ms(160); midi(0x80, 79, 0); ms(160); midi(0x90, 81, 100); ms(160); midi(0x80, 81, 0); ms(400); midi(0x80, 76, 0);
        ms(800);
    } else if (c == "riff") {     /* open low E riff with power chords, unmuted, through a heavy amp */
        api->set_param(inst, "pickup", "5");
        int r[16] = {40, 40, 52, 40, 50, 40, 47, 48, 40, 40, 52, 40, 55, 53, 52, 50};
        for (int i = 0; i < 16; i++) hit({r[i]}, (i % 4 == 0) ? 118 : 100, 200, 30);
        hit({40, 47, 52}, 120, 900, 50); hit({43, 50, 55}, 120, 900, 50); ms(400);
    }
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
