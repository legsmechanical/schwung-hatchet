/* On-device cost: the amp on a ringing chord, worst case (Width on).
 *   bench [voice 0-4] */
#define main amp_test_main
#include "amp_test.cpp"
#undef main
#include <time.h>
int main(int argc, char **argv) {
    api = move_audio_fx_init_v2(NULL); fresh();
    char v[8]; snprintf(v, sizeof v, "%d", argc > 1 ? atoi(argv[1]) : 3);
    api->set_param(inst, "voice", v); api->set_param(inst, "width", "50");
    auto x = chord(10.0); std::vector<int16_t> y = x;
    double worst = 0, total = 0; int blocks = 0;
    for (size_t i = 0; i + 256 <= y.size(); i += 256) {
        timespec a, b; clock_gettime(CLOCK_MONOTONIC, &a);
        api->process_block(inst, &y[i], 128);
        clock_gettime(CLOCK_MONOTONIC, &b);
        double us = (b.tv_sec - a.tv_sec) * 1e6 + (b.tv_nsec - a.tv_nsec) / 1e3;
        if (i > 256 * 50 && us > worst) worst = us; total += us; blocks++;
    }
    printf("voice %s: mean %.0f us, worst %.0f us per 128-frame block (budget 2900)\n", v, total / blocks, worst);
    return 0;
}
