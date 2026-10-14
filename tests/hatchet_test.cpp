/* Native checks on the built wrapper. They test the AUDIO, not the readback:
 * a parameter that reads back correctly and changes nothing is the failure
 * these exist to catch. */
#include "../src/dsp/hatchet_plugin.cpp"
#include <vector>
#include <ctime>

static plugin_api_v2_t *api; static void *inst; static int fails = 0;
static std::vector<int16_t> pcm;
static void render_ms(int ms) { int16_t b[256]; for (int i = 0; i < MOVE_SAMPLE_RATE * ms / 1000 / 128; i++) { api->render_block(inst, b, 128); pcm.insert(pcm.end(), b, b + 256); } }
static void midi(uint8_t a, uint8_t b, uint8_t c) { uint8_t m[3] = {a, b, c}; api->on_midi(inst, m, 3, 0); }
static double rms(size_t from) { double s = 0; for (size_t i = from; i < pcm.size(); i += 2) s += (double)pcm[i] * pcm[i]; return sqrt(s / ((pcm.size() - from) / 2 + 1)) / 32768.0; }
static void check(bool ok, const char *what) { printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }
static void fresh() { if (inst) api->destroy_instance(inst); inst = api->create_instance(NULL, NULL); pcm.clear(); }
static std::vector<int16_t> take(const char *key, const char *val, const int *notes, int n) {
    fresh(); if (key) api->set_param(inst, key, val); api->set_param(inst, "loose", "0");
    render_ms(50); for (int i = 0; i < n; i++) midi(0x90, notes[i], 100); render_ms(600); return pcm;
}
static double diff(const std::vector<int16_t> &a, const std::vector<int16_t> &b) { double s = 0; for (size_t i = 0; i < a.size(); i += 2) { double d = a[i] - b[i]; s += d * d; } return sqrt(s / (a.size() / 2)) / 32768.0; }

int main() {
    api = move_plugin_init_v2(NULL);
    const int E[6] = {40, 47, 52, 56, 59, 64};

    fresh(); render_ms(100); check(rms(0) < 1e-5, "silent with nothing played");
    for (int i = 0; i < 6; i++) midi(0x90, E[i], 100);
    char b[64]; api->get_param(inst, "polyphony", b, sizeof b); check(atoi(b) == 6, "an E chord lands on six different strings");
    size_t mark = pcm.size(); render_ms(500); check(rms(mark) > 0.02, "the chord is audible");
    for (int i = 0; i < 6; i++) midi(0x80, E[i], 0);
    render_ms(300); mark = pcm.size(); render_ms(300); check(rms(mark) < 0.002, "released strings stop (Ring 0)");
    api->get_param(inst, "polyphony", b, sizeof b); check(atoi(b) == 0, "all strings free after release");

    /* allocation */
    fresh(); hatchet_t *a = (hatchet_t *)inst;
    midi(0x90, 64, 100); check(a->s[5].note == 64, "E4 goes to the open high string, not the 5th fret of B");
    midi(0x90, 64, 100); check(held_count(a) == 1, "the same note again re-picks its string");
    midi(0x90, 65, 100); check(a->s[4].note == 65, "F4 with the high string busy goes to the B string");
    midi(0x90, 38, 100); check(a->s[0].note == 38, "drop-D low D plays on the low string");
    midi(0x90, 20, 100); check(held_count(a) == 3, "a note below every string is ignored");

    /* every parameter with a zone has to change the SOUND, in the middle of its range too */
    auto base = take(NULL, NULL, E, 6);
    check(diff(base, take(NULL, NULL, E, 6)) == 0, "Loose 0 renders identically twice");
    check(diff(base, take("pickup", "0", E, 6)) > 1e-3, "pickup: Strat bridge differs from Strat neck");
    check(diff(base, take("pickup", "HB Bridge", E, 6)) > 1e-3, "pickup accepts its option name");
    check(diff(base, take("tone", "40", E, 6)) > 1e-3, "tone 40 differs from 85");
    check(diff(base, take("bright", "40", E, 6)) > 1e-4, "brightness 40 differs from 70");
    check(diff(base, take("pickpos", "70", E, 6)) > 1e-3, "pick position 70 differs from 40");
    check(diff(base, take("mute", "1", E, 6)) > 1e-3, "palm mute changes the sound");
    check(diff(base, take("strike", "90", E, 6)) > 1e-4, "pick hardness 90 differs from 50");
    check(diff(base, take("gain", "-6", E, 6)) > 1e-3, "volume -6 dB changes the level");
    check(diff(base, take("sustain", "50", E, 6)) > 1e-4, "sustain 50 differs from 100");
    { fresh(); api->set_param(inst, "loose", "60"); render_ms(50); for (int i = 0; i < 6; i++) midi(0x90, E[i], 100); render_ms(600);
      check(diff(base, pcm) > 1e-3, "Loose 60 differs from Loose 0"); }
    { fresh(); api->set_param(inst, "loose", "0"); render_ms(50); midi(0xE0, 0, 0x60); for (int i = 0; i < 6; i++) midi(0x90, E[i], 100); render_ms(600);
      check(diff(base, pcm) > 1e-3, "pitch bend moves the strings"); }

    /* state round trip */
    fresh(); api->set_param(inst, "pickup", "7"); api->set_param(inst, "tone", "33");
    char st[2048]; api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); api->get_param(inst, "pickup", b, sizeof b); check(atoi(b) == 7, "state restores the pickup");
    api->get_param(inst, "tone", b, sizeof b); check(atoi(b) == 33, "state restores tone");
    check(api->get_param(inst, "nope", b, sizeof b) < 0, "an unknown key reads back negative");
    char big[8192]; int n = api->get_param(inst, "chain_params", big, sizeof big); check(n > 0 && big[n - 1] == ']', "chain_params is complete");

    /* cost: six strings, worst case, all ringing */
    fresh(); api->set_param(inst, "ring", "100"); for (int i = 0; i < 6; i++) midi(0x90, E[i], 110);
    clock_t t0 = clock(); render_ms(20000); double cpu = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("six strings: %.0fx realtime on this machine (%.0f us per 128-frame block)\n", 20.0 / cpu, cpu / (20.0 * 44100 / 128) * 1e6);
    printf(fails ? "\n%d FAILED\n" : "\nall passed\n", fails);
    return fails ? 1 : 0;
}
