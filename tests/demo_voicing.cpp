/* Voicing audition: build/demo_voicing out.raw <part> ; parts: stax, twin, lift, drones */
#include "../src/dsp/hatchet_plugin.cpp"
#include <vector>
#include <string>
static plugin_api_v2_t *api; static void *inst; static std::vector<int16_t> pcm; static double g_beat = -1;
static void until_ms(double t) { int16_t b[256]; while (pcm.size() < (size_t)(t * 44.1)) { g_beat = pcm.size() / 44100.0 * 1.6667; api->render_block(inst, b, 128); for (int k = 0; k < 128; k++) pcm.push_back(b[2 * k]); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
struct N { int n; double at, len; int vel; };
static void play(std::vector<N> v, double e) {          /* notes at/len in eighths; overlapping notes are legato */
    std::vector<std::pair<double, std::pair<int,int>>> ev;
    for (auto &x : v) { ev.push_back({300 + x.at * e, {x.n, x.vel}}); ev.push_back({300 + (x.at + x.len) * e, {x.n, 0}}); }
    std::stable_sort(ev.begin(), ev.end(), [](auto &a, auto &b) { return a.first < b.first || (a.first == b.first && a.second.second < b.second.second); });
    for (auto &x : ev) { until_ms(x.first); midi(x.second.second ? 0x90 : 0x80, x.second.first, x.second.second); }
    until_ms(ev.back().first + 1500);
}
int main(int, char **argv) {
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100; host.get_beat_position = []() -> double { return g_beat; };
    api = move_plugin_init_v2(&host); inst = api->create_instance(NULL, NULL);
    std::string p = argv[2]; const double e = 300;       /* 100 bpm eighths */
    if (p == "stax") { api->set_param(inst, "style", "Stax"); api->set_param(inst, "key", "G"); api->set_param(inst, "pickup", "2");
        play({{71,0,1,100},{74,1,1,100},{76,2,1.2,110},{74,3,1,95},{71,4,1,100},{67,5,2,105},{71,8,1,100},{74,9,1,100},{76,10,1,110},{79,11,2,112},{76,13,1,100},{74,14,2,105}}, e); }
    if (p == "twin") { api->set_param(inst, "style", "NWOBHM"); api->set_param(inst, "key", "E"); api->set_param(inst, "scale", "Minor"); api->set_param(inst, "pickup", "7");
        play({{76,0,0.6,110},{78,0.5,0.6,105},{79,1,0.6,108},{81,1.5,0.6,105},{83,2,2.2,115},{81,4,0.6,105},{79,4.5,0.6,105},{78,5,0.6,105},{76,5.5,2.5,112}}, e); }
    if (p == "lift") { api->set_param(inst, "style", "New Wave");
        std::vector<N> v; const int ch[4][3] = {{48,52,55},{53,57,60},{55,59,62},{48,52,55}};
        for (int c = 0; c < 4; c++) for (int i = 0; i < 8; i++) for (int k = 0; k < 3; k++) v.push_back({ch[c][k], c * 8.0 + i, 0.85, (i % 4 == 0) ? 112 : 80});
        play(v, e / 1.0); }
    if (p == "drones") { api->set_param(inst, "style", "Jangle");
        std::vector<N> v; const int ch[4][3] = {{52,56,59},{57,61,64},{50,54,57},{52,56,59}};
        for (int c = 0; c < 4; c++) for (int i = 0; i < 4; i++) for (int k = 0; k < 3; k++) v.push_back({ch[c][k], c * 8.0 + i * 2, 1.8, i == 0 ? 110 : 90});
        play(v, e); }
    FILE *f = fopen(argv[1], "wb"); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f); return 0;
}
