/* Audition render of the playing techniques, as pads would play them: chords
 * hit all at once on an eighth-note grid, with a 100 bpm transport running,
 * and a lead line where legato notes overlap. Writes mono int16 raw.
 *   c++ -Isrc/dsp tests/demo_techniques.cpp -o build/demo && build/demo out.raw <strum 0|1> <chords|lead> [legato 0|1] */
#include "../src/dsp/hatchet_plugin.cpp"
#include <vector>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm;
static double g_beat = -1;
static void until_ms(double t) { int16_t b[256]; while (pcm.size() < (size_t)(t * 44.1)) { g_beat = pcm.size() / 44100.0 * 100.0 / 60.0; api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
int main(int argc, char **argv) {
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    api = move_plugin_init_v2(&host); inst = api->create_instance(NULL, NULL);
    api->set_param(inst, "strum", argv[2]);
    std::string part = argv[3];
    const double e8 = 300.0;                                   /* an eighth at 100 bpm, ms */
    if (part == "chords") {
        api->set_param(inst, "pickup", "3");
        const std::vector<std::vector<int>> prog = {{43,47,50,55,59,67}, {48,52,55,60,64}, {50,57,62,66}, {40,47,52,55,59,64}};
        const int hits[6] = {0, 2, 3, 5, 6, 7};                /* down, down-up, up-down-up */
        const int vel[6]  = {110, 100, 80, 85, 100, 80};
        for (int bar = 0; bar < 8; bar++) {
            const std::vector<int> &ch = prog[bar / 2];
            for (int h = 0; h < 6; h++) {
                double t = 400 + (bar * 8 + hits[h]) * e8;
                until_ms(t - 20); for (int n : ch) midi(0x80, n, 0);        /* fingers stay, the hand lifts */
                until_ms(t);      for (int n : ch) midi(0x90, n, vel[h]);
            }
        }
        until_ms(400 + 64 * e8); for (int n : prog[3]) midi(0x80, n, 0); until_ms(400 + 64 * e8 + 1200);
    } else {
        api->set_param(inst, "pickup", "7");
        /* {note, start (in 16ths), length (16ths)}: a note whose start falls before the last one ends is legato */
        struct N { int n; double at, len; };
        const std::vector<N> line = {
            {69,0,2},{72,2,2},{74,4,1.2},{76,5,3},                   /* picked */
            {74,8,1.3},{76,9,1.3},{74,10,2},                           /* hammer-on, pull-off (overlapping) */
            {72,12,1},{69,13,3},
            {69,16,1.5},{76,17,5},                                     /* overlapping a fifth up: a slide */
            {74,24,1},{72,25,1},{74,26,1},{72,27,1},{69,28,4}};
        for (const N &x : line) {
            until_ms(400 + x.at * e8 / 2); midi(0x90, x.n, 105);
            (void)x;
        }
        /* releases, in time order, interleaved properly */
        pcm.clear(); api->destroy_instance(inst); inst = api->create_instance(NULL, NULL); api->set_param(inst, "pickup", "7"); api->set_param(inst, "strum", argv[2]);
        if (argc > 4) api->set_param(inst, "legato", argv[4]);
        std::vector<std::pair<double, std::pair<int,int>>> ev;
        for (const N &x : line) { ev.push_back({400 + x.at * e8 / 2, {0x90, x.n}}); ev.push_back({400 + (x.at + x.len) * e8 / 2, {0x80, x.n}}); }
        std::sort(ev.begin(), ev.end(), [](auto &a, auto &b) { return a.first < b.first || (a.first == b.first && a.second.first < b.second.first); });
        for (auto &e : ev) { until_ms(e.first); midi(e.second.first, e.second.second, e.second.first == 0x90 ? 105 : 0); }
        until_ms(ev.back().first + 1500);
    }
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
