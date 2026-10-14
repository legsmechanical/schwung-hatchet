/* Native tests for HATCHET PLAYER: drive it with a mock transport and check the
 * MIDI it sends — when, what, and in what order. */
#include "../src/dsp/player.cpp"
#include <vector>
#include <string>

struct Ev { double beat; uint8_t s, a, b; };
static midi_fx_api_v1_t *api; static void *inst; static int fails = 0;
static double g_beat = -1.0; static double g_bpm = 120.0; static double g_clock = 0.0;   /* test's own clock, for free-run */
static std::vector<Ev> evs;
static host_api_v1_t host;

static void check(bool ok, const char *what) { printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }
static void fresh(bool transport = true) {
    if (inst) api->destroy_instance(inst);
    inst = api->create_instance(NULL, NULL); evs.clear();
    g_beat = transport ? 0.0 : -1.0; g_clock = 0.0;
}
static void send(uint8_t s, uint8_t a, uint8_t b) {
    uint8_t in[3] = {s, a, b}, out[16][3]; int lens[16];
    int n = api->process_midi(inst, in, 3, out, lens, 16);
    for (int i = 0; i < n; i++) evs.push_back({g_beat, out[i][0], out[i][1], out[i][2]});
}
/* run for `beats`, one 128-frame block at a time */
static void run(double beats) {
    double per_block = 128.0 / 44100.0 * g_bpm / 60.0;
    for (double b = 0; b < beats; b += per_block) {
        uint8_t out[16][3]; int lens[16];
        int n = api->tick(inst, 128, 44100, out, lens, 16);
        if (n > 16) { printf("FAIL  more than 16 messages in one block\n"); fails++; }
        for (int i = 0; i < n; i++) evs.push_back({g_beat < 0 ? g_clock : g_beat, out[i][0], out[i][1], out[i][2]});
        if (g_beat >= 0) g_beat += per_block;
        g_clock += per_block;
    }
}
static std::vector<double> hit_beats() {          /* beats at which note-ons happened, one per hit */
    std::vector<double> v;
    for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.b > 0 && (v.empty() || e.beat - v.back() > 0.05)) v.push_back(e.beat);
    return v;
}
static int count(uint8_t st, int a = -1, int b = -1) {
    int n = 0; for (auto &e : evs) if ((e.s & 0xF0) == st && (a < 0 || e.a == a) && (b < 0 || e.b == b)) n++; return n;
}
static void chord_on(std::vector<int> c) { for (int n : c) send(0x90, (uint8_t)n, 100); }
static void chord_off(std::vector<int> c) { for (int n : c) send(0x80, (uint8_t)n, 0); }
static bool balanced() {                           /* every note-on has had its note-off */
    int on[128] = {0};
    for (auto &e : evs) { if ((e.s & 0xF0) == 0x90 && e.b > 0) on[e.a]++; if ((e.s & 0xF0) == 0x80) on[e.a] = 0; }
    for (int i = 0; i < 128; i++) if (on[i]) return false;
    return true;
}

int main() {
    memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    api = move_midi_fx_init(&host);
    const std::vector<int> E = {52, 56, 59};

    fresh(); api->set_param(inst, "pattern", "Punk 8ths");
    chord_on(E); run(2.0);
    auto h = hit_beats();
    bool eighths = h.size() >= 4; for (size_t i = 1; i < h.size(); i++) if (fabs(h[i] - h[i - 1] - 0.5) > 0.03) eighths = false;
    check(eighths, "Punk 8ths: a hit every eighth note, on the transport");
    check(count(0xB0, CC_NEXT_STROKE, 127) == 0 && count(0xB0, CC_NEXT_STROKE, 1) >= 4, "Punk 8ths: every stroke is a downstroke");
    check(count(0x90) >= 12, "each hit sends the whole chord");
    bool released_first = true; { int on[128] = {0};
        for (auto &e : evs) { if ((e.s & 0xF0) == 0x80) on[e.a] = 0; if ((e.s & 0xF0) == 0x90 && e.b > 0) { if (on[e.a]) released_first = false; on[e.a] = 1; } } }
    check(released_first, "a note is let go before it is struck again");
    check(count(0xB0, CC_STYLE, S_PUNK) >= 1, "Set Style: the pattern sends HATCHET its style");
    chord_off(E); run(0.5);
    size_t after = evs.size(); run(1.0);
    check(balanced() && evs.size() == after, "letting go stops it, and every note is released");

    fresh(); api->set_param(inst, "pattern", "Punk 8ths"); api->set_param(inst, "intensity", "0");
    chord_on(E); run(2.0); h = hit_beats();
    check(h.size() >= 2 && h.size() <= 3, "Intensity 0 drops the weak hits (only the accents are left)");

    fresh(); api->set_param(inst, "pattern", "Buzzcocks 16ths"); chord_on(E); run(1.0);
    check(count(0xB0, CC_NEXT_STROKE, 127) >= 1, "Buzzcocks 16ths: upstrokes are sent as upstrokes");

    fresh(); api->set_param(inst, "pattern", "Downstrums"); api->set_param(inst, "section", "Verse"); chord_on(E); run(1.0);
    bool verse_mute = false; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_MUTE_DEPTH && e.b > 0) verse_mute = true;
    check(verse_mute, "Section Verse: the strums are palm-muted");
    api->set_param(inst, "section", "Chorus"); evs.clear(); run(2.0);
    bool chorus_open = false; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_MUTE_DEPTH && e.b == 0) chorus_open = true;
    check(chorus_open, "Section Chorus: the mute comes off");

    fresh(); api->set_param(inst, "pattern", "Maiden Gallop"); chord_on({40, 47, 52}); run(1.0);
    bool chug = false, open = false;
    for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_MUTE_DEPTH) { if (e.b > 0) chug = true; else open = true; }
    check(chug && open, "Maiden Gallop: muted chugs with open accents");
    check(count(0xB0, CC_NEXT_RANGE, RANGE_LOW) >= 3, "Maiden Gallop: played on the low strings");

    fresh(); api->set_param(inst, "pattern", "Cure Arpeggio"); chord_on({52, 55, 59, 64}); run(3.0);
    std::vector<int> seq; for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.b > 0) seq.push_back(e.a);
    check(seq.size() >= 6 && seq[0] == 52 && seq[1] == 55 && seq[2] == 59 && seq[3] == 64 && seq[4] == 59, "Cure Arpeggio: chord tones picked 1-2-3-4-3 in order");

    fresh(); api->set_param(inst, "pattern", "Lizzy Shuffle"); chord_on(E); run(1.0);
    double up_at = -1; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_NEXT_STROKE && e.b == 127) { up_at = e.beat; break; }
    check(up_at > 0.5 + 0.06, "Lizzy Shuffle: its swing pushes the off-16th late");

    fresh(false); api->set_param(inst, "pattern", "Down-Up 8ths"); api->set_param(inst, "bpm", "120");
    chord_on(E); run(0.1);
    check(count(0x90) >= 3, "no transport: it starts the moment the chord is held");
    run(2.0); h = hit_beats();
    check(h.size() >= 4 && fabs(h[1] - h[0] - 0.5) < 0.03, "no transport: it keeps its own tempo");

    fresh(); api->set_param(inst, "mode", "Off"); send(0x90, 60, 100);
    check(evs.size() == 1 && evs[0].a == 60, "Mode Off: notes pass straight through");
    fresh(); send(0xE0, 0, 80); check(evs.size() == 1 && evs[0].s == 0xE0, "Play: pitch bend still passes through");

    fresh(); api->set_param(inst, "pattern", "Downstrums"); api->set_param(inst, "latch", "On");
    chord_on(E); run(0.3); chord_off(E); run(2.0);
    check(hit_beats().size() >= 3, "Latch: it keeps playing after the keys are let go");
    chord_on({57, 61, 64}); run(1.1); bool newchord = false;
    for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.a == 61) newchord = true;
    check(newchord, "Latch: a new chord replaces the old one");

    fresh(); api->set_param(inst, "pattern", "Chicken Scratch"); chord_on({64, 67, 71, 76}); run(1.0);
    check(count(0xB0, CC_NEXT_GHOST) >= 2 && count(0xB0, CC_NEXT_RANGE, RANGE_HIGH) >= 1, "Chicken Scratch: dead-note strums and high stabs");

    fresh(); api->set_param(inst, "pattern", "Hardcore"); api->set_param(inst, "humanize", "100");
    chord_on({40, 47, 52, 55, 59, 64}); run(2.0);   /* the busiest case: six notes on every 16th */
    chord_off({40, 47, 52, 55, 59, 64}); run(0.5);
    check(balanced(), "six-note chords on every 16th: no note is left hanging");

    for (int i = 0; i < N_PATTERNS; i++) {
        fresh(); api->set_param(inst, "pattern", kPatterns[i].name); chord_on({52, 56, 59, 64}); run(4.0);
        chord_off({52, 56, 59, 64}); run(0.5);
        if (count(0x90) == 0 || !balanced()) { printf("FAIL  pattern %s\n", kPatterns[i].name); fails++; }
    }
    check(true, "every pattern plays and releases cleanly (failures listed above)");

    fresh(); api->set_param(inst, "pattern", "Stax 2 and 4"); api->set_param(inst, "swing", "33");
    char st[1024]; api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); char b[32];
    api->get_param(inst, "pattern", b, sizeof b); int pat = atoi(b); api->get_param(inst, "swing", b, sizeof b);
    check(!strcmp(kPatterns[pat].name, "Stax 2 and 4") && atoi(b) == 33, "state: pattern and an edited swing both come back");

    printf(fails ? "\n%d FAILED\n" : "\nall passed\n", fails);
    return fails ? 1 : 0;
}
