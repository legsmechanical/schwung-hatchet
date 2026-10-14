/* The SAME pad performance through a style: a riff of single low notes in
 * eighths with accents, two bars of triads in eighths, then a held lead note.
 * 120 bpm transport running. Writes mono int16 raw.
 *   build/demo_styles out.raw "<style name>" */
#include "../src/dsp/hatchet_plugin.cpp"
#include <vector>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm; static double g_beat = -1;
static void until_ms(double t) { int16_t b[256]; while (pcm.size() < (size_t)(t * 44.1)) { g_beat = pcm.size() / 44100.0 * 2.0; api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
static void hit(double t, std::vector<int> n, int vel, double len) { until_ms(t); for (int x : n) midi(0x90, x, vel); until_ms(t + len); for (int x : n) midi(0x80, x, 0); }
int main(int, char **argv) {
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100; host.get_beat_position = []() -> double { return g_beat; };
    api = move_plugin_init_v2(&host); inst = api->create_instance(NULL, NULL);
    api->set_param(inst, "style", argv[2]);
    const double e = 250;                                      /* an eighth at 120 bpm */
    double t = 250;
    const int riff[16] = {40,40,40,43, 40,40,45,43, 40,40,40,43, 40,40,47,45};
    for (int i = 0; i < 16; i++) hit(t + i * e, {riff[i]}, (i % 4 == 0 || i % 8 == 7) ? 120 : 82, e * 0.9);
    t += 16 * e;
    const std::vector<std::vector<int>> tri = {{52,55,59}, {55,59,62}, {57,60,64}, {52,55,59}};
    for (int bar = 0; bar < 2; bar++) for (int i = 0; i < 8; i++) {
        int c = bar * 2 + i / 4; int vel = (i == 0 || i == 3 || i == 6) ? 118 : 76;
        hit(t + (bar * 8 + i) * e, tri[c], vel, e * 0.9); }
    t += 16 * e;
    hit(t, {74}, 110, e * 0.9); hit(t + e, {76}, 110, 7 * e);
    until_ms(t + 8 * e + 800);
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
