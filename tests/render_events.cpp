/* Renders a MIDI event file ("<frame> <status> <d1> <d2>" per line, as written
 * by Hatchet PLAYER's tools/scenario) through Hatchet, to mono int16 raw.
 *   render_events events.txt out.raw [bpm] */
#include "../src/dsp/hatchet_plugin.cpp"
#include <vector>
static double g_beat = 0;
int main(int argc, char **argv) {
    double bpm = argc > 3 ? atof(argv[3]) : 120.0;
    static host_api_v1_t host; memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    plugin_api_v2_t *api = move_plugin_init_v2(&host);
    void *inst = api->create_instance(NULL, NULL);
    FILE *f = fopen(argv[1], "r");
    struct E { long fr; int s, a, b; }; std::vector<E> ev; E e;
    while (fscanf(f, "%ld %d %d %d", &e.fr, &e.s, &e.a, &e.b) == 4) ev.push_back(e);
    fclose(f);
    std::vector<int16_t> pcm; int16_t buf[256]; size_t k = 0;
    long end = ev.empty() ? 0 : ev.back().fr + 44100;
    for (long fr = 0; fr < end; fr += 128) {
        while (k < ev.size() && ev[k].fr <= fr) { uint8_t m[3] = {(uint8_t)ev[k].s, (uint8_t)ev[k].a, (uint8_t)ev[k].b}; api->on_midi(inst, m, 3, 0); k++; }
        g_beat = fr / 44100.0 * bpm / 60.0;
        api->render_block(inst, buf, 128);
        for (int i = 0; i < 128; i++) pcm.push_back(buf[2 * i]);
    }
    FILE *o = fopen(argv[2], "wb"); fwrite(pcm.data(), 2, pcm.size(), o); fclose(o);
    return 0;
}
