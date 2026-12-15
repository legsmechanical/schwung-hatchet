/* On-device cost of the string engine, outside any host: render N blocks with
 * all six strings ringing and report microseconds per 128-frame block.
 *   scripts/bench.sh        (cross-compiles, copies to the Move, runs it)
 * The budget on Move is about 2400 us per block for everything. */
#include "../src/dsp/hatchet_plugin.cpp"
#include <time.h>
#include <algorithm>
#include <vector>
static double now_us() { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e6 + t.tv_nsec / 1e3; }
int main(int argc, char **argv) {
    int strings_ringing = argc > 1 ? atoi(argv[1]) : 6;
    plugin_api_v2_t *api = move_plugin_init_v2(NULL);
    void *inst = api->create_instance(NULL, NULL);
    /* Ring up lets the free strings answer the played ones, which keeps them awake. */
    const char *ring = argc > 2 ? argv[2] : "0";
    api->set_param(inst, "ring", ring);
    const int E[6] = {40, 47, 52, 56, 59, 64};
    int16_t buf[256];
    std::vector<double> t;
    for (int rep = 0; rep < 20; rep++) {                 /* re-strum every 1000 blocks (~2.9 s) */
        for (int i = 0; i < strings_ringing; i++) { uint8_t m[3] = {0x90, (uint8_t)E[i], 110}; api->on_midi(inst, m, 3, 0); }
        for (int b = 0; b < 1000; b++) { double a = now_us(); api->render_block(inst, buf, 128); t.push_back(now_us() - a); }
    }
    std::sort(t.begin(), t.end());
    double sum = 0; for (double v : t) sum += v;
    printf("%d strings held, Ring %s, %zu blocks: median %.0f us  mean %.0f  p99 %.0f  max %.0f  (budget ~2400 us/block)\n",
           strings_ringing, ring, t.size(), t[t.size() / 2], sum / t.size(), t[t.size() * 99 / 100], t.back());
    return 0;
}
