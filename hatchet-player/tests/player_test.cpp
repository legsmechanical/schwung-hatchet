/* Native tests for Hatchet PLAYER: drive it with a mock transport and check the
 * MIDI it sends — when, what, and in what order. */
#include "../src/dsp/player.cpp"
#include <vector>
#include <string>

/* Stands in for the shim's export, found by move_info_read() through dlsym
 * (the test binary is linked -rdynamic). g_info_ok 0 = a host that does not
 * provide it, like dAVEBOx's stub today. */
static int g_info_ok = 0; static int g_info_root = -1; static char g_info_scale[24] = "";
extern "C" int schwung_move_info(move_info_t *out, size_t cap) {
    if (!g_info_ok) return 0;
    memset(out, 0, cap); out->size = sizeof(move_info_t); out->version = 1; out->valid = 1;
    out->root_note = (int8_t)g_info_root; strncpy(out->scale, g_info_scale, sizeof out->scale - 1);
    return 1;
}

struct Ev { double beat; uint8_t s, a, b; };
static midi_fx_api_v1_t *api; static void *inst; static int fails = 0;
static double g_beat = -1.0; static double g_bpm = 120.0; static float g_host_bpm = 0.0f; static double g_clock = 0.0;   /* test's own clock, for free-run */
static std::vector<Ev> evs;
static host_api_v1_t host;

static void check(bool ok, const char *what) { printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }
/* What Pattern is on, as the screen shows it: Groove reads the full name,
 * "1B Gallop", or "---" for a code the style lacks. */
static void full_pattern(char *out, int len) {
    char g[64]; api->get_param(inst, "groove", g, sizeof g);
    snprintf(out, len, "%s", g);
}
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
static std::vector<Ev> since(size_t m) { return std::vector<Ev>(evs.begin() + (long)m, evs.end()); }
static std::vector<int> ons_since(size_t m) { std::vector<int> v; for (size_t i = m; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0) v.push_back(evs[i].a); return v; }
static int last_cc(int num, size_t m = 0) { int v = -1; for (size_t i = m; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0xB0 && evs[i].a == num) v = evs[i].b; return v; }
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
    host.get_bpm = []() -> float { return g_host_bpm; };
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
    check(val((player_t *)inst, "style") == S_PUNK, "Set Style: the pattern chooses its style (PLAYER's own)");
    check(last_cc(CC_STRUM_SPEED) == (85 * 127 + 50) / 100, "... and Hatchet is told that style's feel (Punk strum speed)");
    chord_off(E); run(0.5);
    size_t after = evs.size(); run(1.0);
    check(balanced() && evs.size() == after, "letting go stops it, and every note is released");

    fresh(); api->set_param(inst, "pattern", "Punk 8ths"); api->set_param(inst, "intensity", "0");
    chord_on(E); run(2.0); h = hit_beats();
    check(h.size() >= 2 && h.size() <= 3, "Intensity 0 drops the weak hits (only the accents are left)");

    fresh(); api->set_param(inst, "pattern", "Buzzcocks 16ths"); chord_on(E); run(1.0);
    check(count(0xB0, CC_NEXT_STROKE, 127) >= 1, "Buzzcocks 16ths: upstrokes are sent as upstrokes");

    /* No Section: a pattern says what is muted. An open groove plays open; a muted one, muted. */
    fresh(); api->set_param(inst, "pattern", "Downstrums"); chord_on(E); run(1.0);
    bool open_ok = true, any = false; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_NOTE_MUTE) { any = true; if (e.b) open_ok = false; }
    check(any && open_ok, "an open groove (Downstrums) is played open");
    fresh(); api->set_param(inst, "pattern", "New Wave: 1A Muted 8ths"); chord_on(E); run(1.0);
    bool muted_ok = false; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_NOTE_MUTE && e.b > 0) muted_ok = true;
    check(muted_ok, "a muted groove (New Wave 1A Muted 8ths) is palm-muted");
    { char hj[65536]; api->get_param(inst, "ui_hierarchy", hj, sizeof hj); check(strstr(hj, "\"section\"") == NULL, "Section is gone from the pages"); }

    fresh(); api->set_param(inst, "pattern", "Maiden Gallop"); chord_on({40, 47, 52}); run(1.0);
    bool chug = false, open = false;
    for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_NOTE_MUTE) { if (e.b > 0) chug = true; else open = true; }
    check(chug && open, "Maiden Gallop: muted chugs with open accents");
    check(count(0xB0, CC_NEXT_RANGE, RANGE_LOW) >= 3, "Maiden Gallop: played on the low strings");

    fresh(); api->set_param(inst, "pattern", "Cure Arpeggio"); chord_on({52, 55, 59, 64}); run(3.0);
    std::vector<int> seq; for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.b > 0) seq.push_back(e.a);
    check(seq.size() >= 6 && seq[0] == 52 && seq[1] == 55 && seq[2] == 59 && seq[3] == 64 && seq[4] == 59, "Cure Arpeggio: chord tones picked 1-2-3-4-3 in order");

    fresh(); api->set_param(inst, "pattern", "Lizzy Shuffle"); chord_on(E); run(1.0);
    double up_at = -1; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == CC_NEXT_STROKE && e.b == 127) { up_at = e.beat; break; }
    check(up_at > 0.5 + 0.06, "Lizzy Shuffle: its swing pushes the off-16th late");

    fresh(false); api->set_param(inst, "pattern", "Down-Up 8ths"); api->set_param(inst, "tempo_src", "Manual"); api->set_param(inst, "bpm", "120");
    chord_on(E); run(0.1);
    check(count(0x90) >= 3, "no transport: it starts the moment the chord is held");
    run(2.0); h = hit_beats();
    check(h.size() >= 4 && fabs(h[1] - h[0] - 0.5) < 0.03, "no transport: it keeps its own tempo");

    fresh(); api->set_param(inst, "mode", "Off"); send(0x90, 60, 100);
    check(evs.size() == 1 && evs[0].a == 60, "Mode Off: notes pass straight through");
    run(0.05); check(count(0xB0) == 0, "Mode Off from the start: nothing is sent to Hatchet");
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
        char full[96]; snprintf(full, sizeof full, "%s: %s", kPatterns[i].style, kPatterns[i].name);
        fresh(); api->set_param(inst, "pattern", full); chord_on({52, 56, 59, 64}); run(4.0);
        chord_off({52, 56, 59, 64}); run(0.5);
        char b[64]; full_pattern(b, sizeof b);
        if (strcmp(b, kPatterns[i].name) || count(0x90) == 0 || !balanced()) { printf("FAIL  pattern %s\n", full); fails++; }
    }
    check(true, "every pattern of every style can be chosen, plays and releases cleanly (failures listed above)");
    { int few = 0, many = 0;
      for (int st = 0; st < N_STYLES; st++) { int n = 0; for (int i = 0; i < N_PATTERNS; i++) n += g_pstyle[i] == st;
          if (n == 0 && st != S_LITERAL && st != S_SHRED && st != S_CUSTOM) few++;
          if (n > 0 && n < 6) few++; if (n > N_CODES) many++; }
      for (int i = 0; i < N_PATTERNS; i++) if (g_pstyle[i] < 0) many++;
      check(few == 0 && many == 0, "the library: every genre style has 6+ patterns, none more than the knob holds, all on real styles"); }

    fresh(); api->set_param(inst, "style", "Stax"); api->set_param(inst, "pattern", "2A Picked Figure"); api->set_param(inst, "swing", "33"); api->set_param(inst, "mute_dep", "77");
    char st[2048]; api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); char b[64], b2[64];
    full_pattern(b, sizeof b); api->get_param(inst, "swing", b2, sizeof b2); int sw = atoi(b2);
    api->get_param(inst, "mute_dep", b2, sizeof b2);
    check(!strcmp(b, "2A Picked Figure") && val((player_t *)inst, "style") == S_STAX && sw == 33 && atoi(b2) == 77, "state: style, pattern, and a swing and chug depth edited after them, all come back");
    fresh(); api->set_param(inst, "state", "{\"mode\":1,\"pattern\":3}"); api->get_param(inst, "mode", b, sizeof b); full_pattern(b2, sizeof b2);
    check(atoi(b) == 2, "a state saved before Shape existed: its Play mode loads as Pattern");
    check(val((player_t *)inst, "style") == S_POPPUNK && !strcmp(b2, "1A 16th Down-Up"), "... and its pattern (Buzzcocks 16ths) loads as Pop-Punk's 1A 16th Down-Up");
    fresh(); api->set_param(inst, "state", "{\"v\":2,\"mode\":2,\"link\":1,\"pattern\":18,\"style\":15,\"mute_dep\":66}"); full_pattern(b, sizeof b);
    check(val((player_t *)inst, "style") == S_NWOBHM && !strcmp(b, "1A Gallop") && val((player_t *)inst, "mute_dep") == 66, "a v2 state (Maiden Gallop, an edited mute depth) loads as NWOBHM: 1A Gallop, its edit kept");
    fresh(); api->set_param(inst, "state", "{\"v\":3,\"mode\":2,\"style\":15,\"pattern\":1}"); full_pattern(b, sizeof b);
    check(val((player_t *)inst, "style") == S_NWOBHM && !strcmp(b, "2A Chug & Accents"), "a v3 state (old style list, NWOBHM's 2nd pattern) loads as NWOBHM: 2A Chug & Accents");
    fresh(); api->set_param(inst, "style", "Thrash"); api->set_param(inst, "pattern", "2B Reverse Gallop"); api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); full_pattern(b, sizeof b);
    check(val((player_t *)inst, "style") == S_THRASH && !strcmp(b, "2B Reverse Gallop"), "state saves style and pattern by name (a new style's pattern comes back)");

    /* ---- Style -> Pattern ---- */
    fresh(); api->set_param(inst, "style", "Hard Rock"); full_pattern(b, sizeof b);
    check(!strcmp(b, "1A Riff with Rests"), "choosing a style picks its first pattern, shown by code and name");
    { char cp[16384]; api->get_param(inst, "chain_params", cp, sizeof cp);
      check(strstr(cp, "\"key\":\"pattern\",\"name\":\"Pattern\",\"type\":\"enum\",\"options\":[\"1A\",\"1B\",\"1C\",\"1D\",\"2A\"") != NULL
            && strstr(cp, "\"4D\"]") != NULL && strstr(cp, "Gallop") == NULL, "Pattern's options are the fixed codes 1A-4D, the same for every style");
      const char *gk = strstr(cp, "\"key\":\"groove\",\"name\":\"Pattern\",\"type\":\"enum\",\"options\":[\"1A Riff with Rests\"");
      check(gk != NULL, "Groove (named Pattern) lists the style's own patterns by full name");
      check(gk && strstr(gk, "\"2D") == NULL && strstr(cp, "custom:hatchetpattern") != NULL, "... only those, and the pair declares its widget"); }
    api->set_param(inst, "pattern", "2"); full_pattern(b, sizeof b); check(!strcmp(b, "1C Riff with Rests"), "Pattern by code index (one of the sixteen); Groove names it");
    api->set_param(inst, "pattern", "1D"); full_pattern(b, sizeof b);
    check(!strcmp(b, "---"), "a code the style lacks (1D) is kept and EMPTY: reads ---");
    { char c[8]; api->get_param(inst, "pattern", c, sizeof c); check(!strcmp(c, "1D"), "... Pattern still reads 1D (the knob walks on past it)"); }
    api->set_param(inst, "pattern", "15"); full_pattern(b, sizeof b); check(!strcmp(b, "---"), "15 = 4D, empty in Hard Rock: never wraps to 1A");
    api->set_param(inst, "groove", "2A Ring Out"); full_pattern(b, sizeof b); check(!strcmp(b, "2A Ring Out"), "Groove chooses by full name");
    api->set_param(inst, "groove", "0"); full_pattern(b, sizeof b); check(!strcmp(b, "1A Riff with Rests"), "... or by index into the style's list");
    { char st[2048]; api->set_param(inst, "pattern", "1D"); api->get_param(inst, "state", st, sizeof st);
      check(strstr(st, "\"pat\":\"1D\"") != NULL, "an empty code saves as its code");
      api->set_param(inst, "pattern", "1A"); api->set_param(inst, "state", st); full_pattern(b, sizeof b);
      check(!strcmp(b, "---"), "... and loads back empty"); }
    fresh(); api->set_param(inst, "style", "Hard Rock"); api->set_param(inst, "pattern", "1D"); chord_on({52, 56, 59, 64}); run(4.0);
    { bool any = false; for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.b > 0) any = true; check(!any, "an empty code plays nothing"); }
    fresh(); api->set_param(inst, "style", "Hard Rock"); api->set_param(inst, "is_loading", "x");
    { char l[4]; run(2.0); api->get_param(inst, "is_loading", l, sizeof l); check(!strcmp(l, "0"), "is_loading is served, 0 at rest");
      api->set_param(inst, "style", "Punk"); api->get_param(inst, "is_loading", l, sizeof l); check(!strcmp(l, "1"), "a Style change raises it (the hosts re-read Groove's list)"); }
    fresh(); api->set_param(inst, "style", "Hard Rock");
    api->set_param(inst, "pattern", "3A Shuffle"); api->get_param(inst, "swing", b, sizeof b);
    check(atoi(b) == 66 && val((player_t *)inst, "swing_on") == 1, "a pattern brings its swing (3A Shuffle: a shuffle)");
    fresh(); api->set_param(inst, "style", "Shred-lite"); full_pattern(b, sizeof b); check(!strcmp(b, "1A Downstrums"), "a style with no patterns of its own plays Natural's");
    api->set_param(inst, "pattern", "NWOBHM: 1A Gallop"); full_pattern(b, sizeof b);
    check(val((player_t *)inst, "style") == S_NWOBHM && !strcmp(b, "1A Gallop"), "a full \"Style: Pattern\" name chooses both");
    api->set_param(inst, "pattern", "Maiden Gallop"); full_pattern(b, sizeof b);
    check(!strcmp(b, "1A Gallop"), "an old pattern name still works");

    fresh(); api->set_param(inst, "pattern", "Punk 8ths"); api->set_param(inst, "voicing", "Power 5");
    send(0x90, 40, 100); run(1.0); { int n47 = count(0x90, 47), n40 = count(0x90, 40);
      check(n40 >= 2 && n47 >= 2, "Pattern: one held note is voiced too (Power 5: E2 + B2 on every hit)"); }
    send(0x80, 40, 0); run(0.5); check(balanced(), "... and let go");
    fresh(); api->set_param(inst, "pattern", "Punk 8ths"); api->set_param(inst, "style", "Punk");
    send(0x90, 45, 100); run(1.0); check(count(0x90, 52) >= 2 && count(0x90, 57) >= 2, "Pattern + Punk: a held A2 plays as Punk's power chord (A2 E3 A3)");
    send(0x80, 45, 0); run(0.5);
    fresh(); api->set_param(inst, "pattern", "Downstrums"); api->set_param(inst, "style", "New Wave");
    chord_on({48, 52, 55}); run(1.0); check(count(0x90, 60) >= 1 && count(0x90, 48) == 0, "Pattern + Lift Chords: a low chord is played up the neck");
    chord_off({48, 52, 55}); run(0.5); check(balanced(), "... and let go");

    /* ---- the feel Hatchet is told ---- */
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Ethereal"); run(0.1);
    check(last_cc(CC_RING) == 127 && last_cc(CC_ROLL) == (60 * 127 + 75) / 150 && last_cc(CC_DRONES) == 127, "Style Ethereal: Hatchet is told Ring 100, Roll 60 ms, Drones on");
    size_t m0 = evs.size(); api->set_param(inst, "legato", "Off"); run(0.05);
    check(last_cc(CC_LEGATO, m0) == 0 && since(m0).size() == 1, "editing Legato sends just that one");
    m0 = evs.size(); api->set_param(inst, "style", "Goth"); run(0.05);
    check(last_cc(CC_RING, m0) == (80 * 127 + 50) / 100 && last_cc(CC_ROLL, m0) == (12 * 127 + 75) / 150, "changing style sends the new style's feel (Goth: Ring 80, Roll 12)");
    m0 = evs.size(); api->set_param(inst, "mode", "Off"); run(0.05);
    check(last_cc(CC_CLEAR_FEEL, m0) == 0, "Mode Off hands Hatchet its own settings back (CC 119)");

    /* ---- Shape: what you play, as the style plays it ---- */
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Punk"); run(0.1);
    m0 = evs.size(); send(0x90, 40, 120); check(ons_since(m0).empty(), "Shape: a note waits for the block (to hear the rest of its chord)");
    run(0.01); auto on1 = ons_since(m0);
    check(on1.size() == 3 && on1[0] == 40 && on1[1] == 47 && on1[2] == 52, "Punk: one low note is fretted as a power chord (root, 5th, octave)");
    check(last_cc(CC_NEXT_STROKE, m0) == 1 && last_cc(CC_NOTE_MUTE, m0) == 0, "Punk: a downstroke, and a hard hit is open");
    m0 = evs.size(); send(0x80, 40, 0); run(0.01);
    check(count(0x80) == 3 && balanced(), "letting go of the played note lets go of the whole power chord");
    m0 = evs.size(); send(0x90, 40, 70); run(0.01);
    check(last_cc(CC_NOTE_MUTE, m0) == (48 * 127 + 50) / 100, "Punk: a soft hit is palm-muted, at Punk's depth (48%)");
    send(0x80, 40, 0); run(0.5);
    m0 = evs.size(); chord_on({45, 52, 57, 61}); run(0.01);
    check(ons_since(m0).size() == 4, "Punk: a CHORD is played as the chord: voicing turns only a lone note into a power chord");
    chord_off({45, 52, 57, 61}); run(0.01); check(balanced(), "... and is let go");

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Natural"); run(0.1);
    m0 = evs.size(); send(0x90, 64, 100); run(0.01); send(0x80, 64, 0); run(0.01);
    auto sv = since(m0);
    check(ons_since(m0).size() == 1 && count(0x80) == 1, "Natural: a note is played as it is");

    /* twin leads: a harmonized line, and a hammer-on that moves the harmony too */
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "NWOBHM");
    api->set_param(inst, "key", "A"); api->set_param(inst, "scale", "Minor"); run(0.1);
    m0 = evs.size(); send(0x90, 69, 100); run(0.2); auto h1 = ons_since(m0);
    check(h1.size() == 2 && h1[0] == 69 && h1[1] == 72, "NWOBHM in A minor: A4 is harmonized a diatonic third up (C5)");
    m0 = evs.size(); send(0x90, 71, 100); run(0.01);
    seq.clear(); for (auto &e : since(m0)) if ((e.s & 0xF0) == 0x90 || ((e.s & 0xF0) == 0xB0 && e.a == CC_LEGATO_FROM)) seq.push_back(e.a);
    check(seq.size() == 4 && seq[0] == CC_LEGATO_FROM && seq[1] == 71 && seq[2] == CC_LEGATO_FROM && seq[3] == 74, "... B4 held over it hammers on, sent as fretted-from (CC 103) for melody AND harmony");
    int from1 = -1, from2 = -1; for (auto &e : since(m0)) if ((e.s & 0xF0) == 0xB0 && e.a == CC_LEGATO_FROM) { if (from1 < 0) from1 = e.b; else from2 = e.b; }
    check(from1 == 69 && from2 == 72, "... from A4 and from C5");
    check(last_cc(CC_NEXT_STROKE, m0) < 0, "... and a hammer-on is not a stroke");
    send(0x80, 71, 0); run(0.01); send(0x80, 69, 0); run(0.01); check(balanced(), "letting go releases melody and harmony");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "NWOBHM"); api->set_param(inst, "key", "Off"); run(0.1);
    m0 = evs.size(); send(0x90, 76, 100); run(0.01); h1 = ons_since(m0);
    check(h1.size() == 2 && h1[1] == 80, "no key: the harmony is a major third up");
    send(0x80, 76, 0); run(0.1); m0 = evs.size(); send(0x90, 40, 80); run(0.01);
    check(last_cc(CC_NOTE_MUTE, m0) > 0, "NWOBHM: an unaccented low note is a muted chug");
    send(0x80, 40, 0); run(0.01); m0 = evs.size(); send(0x90, 40, 120); run(0.01);
    check(last_cc(CC_NOTE_MUTE, m0) == 0, "NWOBHM: an accent opens it");
    send(0x80, 40, 0); run(0.01);
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Stax"); api->set_param(inst, "key", "C"); run(0.1);
    m0 = evs.size(); send(0x90, 64, 100); run(0.01); h1 = ons_since(m0);
    check(h1.size() == 2 && h1[1] == 55, "Stax in C: E4 is played with the G a sixth below (a Cropper double-stop)");

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Punk"); run(0.1);
    send(0x90, 57, 100); run(0.2); m0 = evs.size(); send(0x90, 59, 100); run(0.01);
    check(last_cc(CC_LEGATO_FROM, m0) < 0 && last_cc(CC_LEGATO, 0) == 0, "Punk (legato off): an overlapping note is picked, and Hatchet's own legato is turned off");

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "New Wave"); run(0.1);
    m0 = evs.size(); chord_on({48, 52, 55}); run(0.01); h1 = ons_since(m0);
    check(h1.size() == 3 && h1[0] == 60 && h1[1] == 64 && h1[2] == 67, "Lift Chords: C major played low is fretted an octave up");
    chord_off({48, 52, 55}); run(0.01); check(balanced(), "Lift Chords: letting go of what was played releases what sounded");

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Angular"); run(0.1);
    m0 = evs.size(); chord_on({64, 67, 71}); run(0.01);
    check(last_cc(CC_NEXT_CHOKE, m0) == 40, "Angular: a chord is choked (80 ms)");
    chord_off({64, 67, 71}); run(0.3); m0 = evs.size(); send(0x90, 76, 100); run(0.01);
    check(last_cc(CC_NEXT_CHOKE, m0) == 0, "Angular: a single note is not");
    send(0x80, 76, 0); run(0.01);

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Chicken Scratch"); run(0.1);
    m0 = evs.size(); for (int n : {64, 67, 71}) send(0x90, (uint8_t)n, 60); run(0.01);
    check(last_cc(CC_NEXT_GHOST, m0) == 127, "Chicken Scratch: a soft strum is dead notes");
    chord_off({64, 67, 71}); run(0.01);

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "stroke", "Beat 16ths"); run(0.1);
    int ups[4]; for (int k = 0; k < 4; k++) { g_beat = 8.0 + k * 0.25; m0 = evs.size(); send(0x90, 64, 100); run(0.01); ups[k] = last_cc(CC_NEXT_STROKE, m0) == 127; send(0x80, 64, 0); run(0.1); }
    check(!ups[0] && ups[1] && !ups[2] && ups[3], "Beat 16ths: single notes go down-up-down-up on the 16ths");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Hardcore"); run(0.1);
    for (int k = 0; k < 40; k++) { chord_on({40, 47, 52, 55, 59, 64}); run(0.01); chord_off({40, 47, 52, 55, 59, 64}); run(0.01); }
    check(balanced(), "Shape: forty six-note hits in a row, nothing left hanging");

    /* ---- a preset carries the rig: guitar from tick, amp with the next note ---- */
    fresh(); api->set_param(inst, "state", "{\"v\":4,\"sty\":\"Thrash\",\"pat\":\"1A Downpicked 16ths\",\"mode\":2,\"g_pickup\":5,\"g_strike\":75,\"a_voice\":5,\"a_gain\":60,\"a_level\":-6}");
    run(0.05);
    check(last_cc(20) == 5 && last_cc(118) == (75 * 127 + 50) / 100, "a preset's guitar reaches Hatchet from tick: Pickup HB Bridge, Pick Hard 75");
    check(last_cc(85) < 0, "... its amp settings are not sent from tick (the amp never sees tick output)");
    m0 = evs.size(); send(0x90, 40, 100);
    { int v85 = -1, v86 = -1, v12 = -1; for (auto &e : since(m0)) if ((e.s & 0xF0) == 0xB0) { if (e.a == 85) v85 = e.b; if (e.a == 86) v86 = e.b; if (e.a == 12) v12 = e.b; }
      check(v85 == 5 && v86 == (60 * 127 * 2 + 100) / 200 && v12 == (18 * 127 * 2 + 36) / 72, "the first note after it returns the amp settings with it (Heavy, Gain 60, Level -6)"); }
    send(0x80, 40, 0); m0 = evs.size(); send(0x90, 40, 100);
    { bool again = false; for (auto &e : since(m0)) if ((e.s & 0xF0) == 0xB0 && e.a == 85) again = true;
      check(!again, "... once: later notes leave the amp to you"); }
    send(0x80, 40, 0); run(0.1);
    api->get_param(inst, "state", st, sizeof st);
    check(strstr(st, "\"g_pickup\":5") && strstr(st, "\"a_voice\":5") && !strstr(st, "\"a_bass\""), "the rig is saved with PLAYER's state (only what the preset said)");

    /* ---- built-in presets: a Presets page like any module's ---- */
    fresh(); { char b3[256];
      api->get_param(inst, "preset_count", b3, sizeof b3); check(atoi(b3) == N_PRESETS && N_PRESETS >= 30, "preset_count serves the built-in presets");
      char hj[65536]; api->get_param(inst, "ui_hierarchy", hj, sizeof hj);
      check(strstr(hj, "\"root\":{\"label\":\"Hatchet PLAYER\",\"list_param\":\"preset\",\"count_param\":\"preset_count\",\"name_param\":\"preset_name\"") != NULL
            && strstr(hj, "\"presets\"") == NULL, "the presets are on root: the first page");
      int thrash = -1; for (int j = 0; j < N_PRESETS; j++) if (!strcmp(kPresets[j].name, "Thrash Machine")) thrash = j;
      char idx[8]; snprintf(idx, sizeof idx, "%d", thrash);
      api->set_param(inst, "preset", idx); api->get_param(inst, "preset_name", b3, sizeof b3);
      char pb[64]; full_pattern(pb, sizeof pb);
      check(!strcmp(b3, "Thrash Machine") && val((player_t *)inst, "style") == S_THRASH && !strcmp(pb, "1A Downpicked 16ths"),
            "choosing preset Thrash Machine loads it: style Thrash, 1A Downpicked 16ths");
      check(((player_t *)inst)->amp_pending && ((player_t *)inst)->guitar[0] == 5, "... with its guitar (HB Bridge) and amp (sent with the next note)");
      char st2[4096]; api->get_param(inst, "state", st2, sizeof st2); fresh(); api->set_param(inst, "state", st2);
      api->get_param(inst, "preset_name", b3, sizeof b3); check(!strcmp(b3, "Thrash Machine"), "a saved set remembers which preset it came from");
      api->set_param(inst, "preset", "Disco Funk"); api->get_param(inst, "preset_name", b3, sizeof b3);
      check(!strcmp(b3, "Disco Funk") && val((player_t *)inst, "style") == S_FUNK, "a preset by name");
      for (int j = 0; j < N_PRESETS; j++) { fresh(); char ix[8]; snprintf(ix, sizeof ix, "%d", j); api->set_param(inst, "preset", ix);
          api->get_param(inst, "preset_name", b3, sizeof b3); if (strcmp(b3, kPresets[j].name)) { printf("FAIL  preset %s\n", kPresets[j].name); fails++; } }
      check(true, "every built-in preset loads (failures listed above)"); }

    /* ---- a change made while playing waits for the bar line ---- */
    fresh(); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(1.5);
    api->set_param(inst, "pattern", "2A");                 /* Off-beat Stabs: one hit per beat, on its "and" */
    size_t mq = evs.size(); run(2.4);                        /* to beat 3.9: still the old bar */
    { std::vector<double> hb; for (size_t i = mq; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (hb.empty() || evs[i].beat - hb.back() > 0.05)) hb.push_back(evs[i].beat);
      bool eighths = hb.size() >= 4; for (size_t i = 1; i < hb.size(); i++) if (fabs(hb[i] - hb[i - 1] - 0.5) > 0.05) eighths = false;
      check(eighths, "changing Pattern mid-bar: the rest of the bar keeps the old pattern's eighths"); }
    mq = evs.size(); run(2.0);
    { std::vector<double> hb; for (size_t i = mq; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (hb.empty() || evs[i].beat - hb.back() > 0.05)) hb.push_back(evs[i].beat);
      bool stabs = hb.size() >= 2 && fabs(fmod(hb[0], 1.0) - 0.5) < 0.05 && fabs(hb[1] - hb[0] - 1.0) < 0.05;
      check(stabs, "... and from the bar line it plays the new one (a stab on each beat's \"and\")"); }
    chord_off(E); run(0.5);
    /* ... but a change that lands just AFTER the bar line (in its first 16th:
     * automation written after this block's tick) is this bar's, not the next. */
    fresh(); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(4.05);
    api->set_param(inst, "pattern", "2A");
    mq = evs.size(); run(3.8);                                /* the rest of bar 2 */
    { std::vector<double> hb; for (size_t i = mq; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (hb.empty() || evs[i].beat - hb.back() > 0.05)) hb.push_back(evs[i].beat);
      bool stabs = hb.size() >= 3 && fabs(fmod(hb[0], 1.0) - 0.5) < 0.05 && fabs(hb[1] - hb[0] - 1.0) < 0.05;
      check(stabs, "a Pattern change just after the bar line (its first 16th) plays in THIS bar, not a bar late"); }
    chord_off(E); run(0.5);
    /* Change At: the same choices as dAVEBOx's Launch. 1/4: the next beat. */
    { auto hits = [](size_t from) { std::vector<double> hb; for (size_t i = from; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (hb.empty() || evs[i].beat - hb.back() > 0.05)) hb.push_back(evs[i].beat); return hb; };
      auto on_beat = [](const std::vector<double> &hb) { for (double b : hb) if (fabs(b - floor(b + 0.5)) < 0.05) return true; return false; };
      fresh(); api->set_param(inst, "change_q", "1/4"); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(2.3);
      api->set_param(inst, "pattern", "2A");                   /* mid-beat (the beat's 2nd 16th is past) */
      run(0.65);                                               /* to beat 2.95: the old pattern's eighths */
      size_t mq = evs.size(); run(0.9);                        /* beat 3 .. 3.85: a quarter, not a half bar, later */
      std::vector<double> hb = hits(mq);
      check(!hb.empty() && !on_beat(hb) && fabs(fmod(hb[0], 1.0) - 0.5) < 0.05, "Change At 1/4: a mid-beat change plays from the next BEAT (stabs from beat 3), not the next half bar or bar");
      chord_off(E); run(0.5);
      fresh(); api->set_param(inst, "change_q", "1/4"); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(2.05);
      api->set_param(inst, "pattern", "2A");                   /* just after the beat-2 line */
      mq = evs.size(); run(1.8);
      hb = hits(mq);
      check(!hb.empty() && !on_beat(hb), "... and one just after a beat line takes that beat");
      chord_off(E); run(0.5);
      char cq[16]; api->get_param(inst, "change_q", cq, sizeof cq); fresh(); char d[16]; api->get_param(inst, "change_q", d, sizeof d);
      check(atoi(d) == 5 || !strcmp(d, "1-bar"), "Change At defaults to 1-bar (as before)");
      char hj[65536]; api->get_param(inst, "ui_hierarchy", hj, sizeof hj);
      const char *song = strstr(hj, "\"song\":"), *hands = strstr(hj, "\"hands\":");
      const char *sk = strstr(song, "\"swing_on\",\"change_q\",\"speed\"]");
      check(sk && sk < hands, "Change At and Speed are on the Song page (knobs 6 and 7)"); (void)cq; }
    /* ---- Speed: the pattern's steps at /4 .. x4 ---- */
    {
        auto onsets = [](size_t from) { std::vector<double> v; for (size_t i = from; i < evs.size(); i++)
            if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (v.empty() || evs[i].beat - v.back() > 0.05)) v.push_back(evs[i].beat); return v; };
        auto even = [](const std::vector<double> &v, double gap, int need) {
            if ((int)v.size() < need) return false;
            for (size_t i = 0; i < v.size(); i++) {
                if (fabs(v[i] / gap - floor(v[i] / gap + 0.5)) * gap > 0.02) return false;            /* on its grid */
                if (i && fabs(v[i] - v[i - 1] - gap) > 0.02) return false;                              /* no gaps, no doubles */
            }
            return true; };
        char gv[16];
        fresh(); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x1") || atoi(gv) == 2, "Speed defaults to x1");
        const char *sp[4] = {"/2", "x1", "x2", "x4"}; const double gap[4] = {1.0, 0.5, 0.25, 0.125};
        for (int k = 0; k < 4; k++) {
            fresh(); api->set_param(inst, "speed", sp[k]); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(4.0);
            char what[96]; snprintf(what, sizeof what, "Speed %s: an 8ths pattern hits every %g beat, on the grid", sp[k], gap[k]);
            check(even(onsets(0), gap[k], (int)(3.5 / gap[k])), what);
            chord_off(E); run(0.5);
        }
        fresh(); api->set_param(inst, "speed", "/4"); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(8.0);
        check(even(onsets(0), 2.0, 4), "Speed /4: every half bar");
        fresh(false); api->set_param(inst, "speed", "x2"); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(2.0);
        check(even(onsets(0), 0.25, 7), "Speed x2 with no transport: 16ths on its own clock");
        /* turned while it plays: the next step on the new grid, no burst */
        fresh(); api->set_param(inst, "pattern", "Punk: 1A 8th Downstrokes"); chord_on(E); run(2.1);
        api->set_param(inst, "speed", "x2"); size_t m = evs.size(); run(1.9);
        std::vector<double> after = onsets(m);
        check(!after.empty() && after[0] > 2.1 && after[0] < 2.26 && even(after, 0.25, 7), "turning Speed while it plays moves to the new grid at once, with no burst");
        /* Change At stays in the song's bars at any Speed */
        const char *cs[2] = {"x2", "/2"};
        for (int k = 0; k < 2; k++) {
            fresh(); api->set_param(inst, "speed", cs[k]); api->set_param(inst, "style", "Punk"); api->set_param(inst, "pattern", "1A");
            chord_on(E); run(2.3);
            api->set_param(inst, "pattern", "2D");                /* a code the style lacks: rests */
            size_t m2 = evs.size(); run(3.5);
            std::vector<double> v = onsets(m2);
            bool played_on = !v.empty() && v.back() > 2.9, stopped = true;
            for (double b : v) if (b > 4.0 - 1e-6) stopped = false;
            char what[96]; snprintf(what, sizeof what, "Speed %s: a change lands on the bar line (Change At 1-bar), not a bar early or late", cs[k]);
            check(played_on && stopped, what);
        }
        std::string st; { char b[8192]; api->set_param(inst, "speed", "x4"); api->get_param(inst, "state", b, sizeof b); st = b; }
        fresh(); api->set_param(inst, "state", st.c_str()); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x4") || atoi(gv) == 4, "Speed is saved with the set");
        api->set_param(inst, "preset", "0"); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x1") || atoi(gv) == 2, "a preset puts Speed back to x1");
    }

    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Thrash"); run(0.1);
    check(last_cc(63) == (65 * 127 + 50) / 100, "a style sends its Vel Bite (Thrash: 65)");

    /* ---- the song, from the host ---- */
    fresh(); char kn[64];
    api->get_param(inst, "key_now", kn, sizeof kn); check(!strcmp(kn, "Off"), "Key Host, a host that does not provide it (dAVEBOx today): no key");
    g_info_ok = 1; g_info_root = 4; strcpy(g_info_scale, "Minor"); run(0.2);
    api->get_param(inst, "key_now", kn, sizeof kn); check(!strcmp(kn, "E Minor"), "Key Host on stock Schwung: Move's E Minor is followed live");
    strcpy(g_info_scale, "Pentatonic Minor"); g_info_root = 9; run(0.2);
    api->get_param(inst, "key_now", kn, sizeof kn); check(!strcmp(kn, "A Minor"), "a pentatonic scale harmonizes in its parent (A minor pentatonic: A minor)");
    strcpy(g_info_scale, "Whole Tone"); run(0.2);
    api->get_param(inst, "key_now", kn, sizeof kn); check(!strcmp(kn, "Off"), "whole tone has no seven-note scale: parallel intervals");
    api->set_param(inst, "key", "D"); api->set_param(inst, "scale", "Dorian"); api->get_param(inst, "key_now", kn, sizeof kn);
    check(!strcmp(kn, "D Dorian"), "Key set by hand overrides the host");
    /* Scale has its own Host: each half follows the host or is fixed. */
    strcpy(g_info_scale, "Minor"); g_info_root = 4;
    api->set_param(inst, "scale", "Host"); api->get_param(inst, "key_now", kn, sizeof kn);
    check(!strcmp(kn, "D Minor"), "Key D by hand, Scale Host: the set's scale (minor) on D");
    api->set_param(inst, "key", "Host"); api->set_param(inst, "scale", "Dorian"); api->get_param(inst, "key_now", kn, sizeof kn);
    check(!strcmp(kn, "E Dorian"), "Key Host, Scale Dorian by hand: the set's root (E), dorian");
    g_info_ok = 0;
    fresh(); api->set_param(inst, "key", "G"); api->get_param(inst, "key_now", kn, sizeof kn);
    check(!strcmp(kn, "G Major"), "Key by hand, Scale Host, no host scale: major (the old default)");
    { char sc[32]; api->get_param(inst, "scale", sc, sizeof sc); check(!strcmp(sc, "Host") || atoi(sc) == 0, "Scale is Host by default"); }

    /* Saved before Scale had Host (state v4): the same sound after loading. */
    fresh(); api->set_param(inst, "state", "{\"v\":4,\"sty\":\"Punk\",\"pat\":\"1A 8th Downstrokes\",\"key\":0,\"scale\":3}");
    check(val((player_t *)inst, "scale") == 0, "v4, Key Host: the scale it followed was the set's, so Scale Host");
    fresh(); api->set_param(inst, "state", "{\"v\":4,\"sty\":\"Punk\",\"pat\":\"1A 8th Downstrokes\",\"key\":9,\"scale\":1}");
    api->get_param(inst, "key_now", kn, sizeof kn);
    check(!strcmp(kn, "G Minor"), "v4, Key G + Scale Minor (index 1): still G minor");
    { char st5[4096]; api->get_param(inst, "state", st5, sizeof st5);
      check(strstr(st5, "\"v\":5") && strstr(st5, "\"scale\":2"), "saved as v5, Minor at its new place (2)");
      fresh(); api->set_param(inst, "state", st5); api->get_param(inst, "key_now", kn, sizeof kn);
      check(!strcmp(kn, "G Minor"), "... and a v5 state is not migrated twice"); }

    /* ---- Style Sound: a style sends its first preset's guitar and amp ---- */
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Thrash"); run(0.05);
    { int j = -1; for (int k = 0; k < N_PRESETS && j < 0; k++) if (strstr(kPresets[k].state, "\"sty\":\"Thrash\"")) j = k;
      const char *ps = kPresets[j].state; const char *q = strstr(ps, "\"g_pickup\":"); int pk = atoi(q + strlen("\"g_pickup\":"));
      check(last_cc(20) == pk, "Style Sound on (default): Thrash sends its first preset's guitar from tick (Pickup)");
      check(last_cc(85) < 0 && ((player_t *)inst)->amp_pending, "... and its amp waits for the next note");
      q = strstr(ps, "\"a_gain\":"); int gain = atoi(q + strlen("\"a_gain\":"));
      m0 = evs.size(); send(0x90, 40, 100); run(0.02);
      check(last_cc(86, m0) == (gain * 127 * 2 + 100) / 200, "... which carries it (that preset's Gain)");
      send(0x80, 40, 0); run(0.05); }
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style_snd", "Off");
    api->set_param(inst, "style", "Thrash"); run(0.05);
    m0 = evs.size(); send(0x90, 40, 100); run(0.02);
    check(last_cc(20) < 0 && last_cc(86) < 0 && !((player_t *)inst)->amp_pending, "Style Sound Off: a style sends no guitar and no amp");
    send(0x80, 40, 0); run(0.05);
    fresh(); run(0.05);
    check(last_cc(20) < 0 && !((player_t *)inst)->amp_pending, "a NEW PLAYER does not retune the guitar or amp it is put in front of");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Literal"); run(0.05);
    check(last_cc(20) < 0 && !((player_t *)inst)->amp_pending, "a style with no preset of its own (Literal) sends nothing");
    fresh(); api->set_param(inst, "preset", "Thrash Machine");
    { int j = -1; for (int k = 0; k < N_PRESETS; k++) if (!strcmp(kPresets[k].name, "Thrash Machine")) j = k;
      const char *q = strstr(kPresets[j].state, "\"a_gain\":");
      check(((player_t *)inst)->amp[1] == atoi(q + strlen("\"a_gain\":")), "a PRESET still sets its own amp (not its style's first preset's)"); }
    { char hj[65536]; api->get_param(inst, "ui_hierarchy", hj, sizeof hj);
      const char *root = strstr(hj, "\"root\":"), *hands = strstr(hj, "\"hands\":"), *mute = strstr(hj, "\"mute\":");
      const char *rk = strstr(root, "\"knobs\":"), *hk = strstr(hands, "\"knobs\":");
      check(rk && rk < hands && strstr(rk, "\"style_snd\",\"latch\"") && strstr(rk, "\"style_snd\",\"latch\"") < hands,
            "Style Sound is on the main page, where Humanize was (knob 7)");
      check(hk && hk < mute && strstr(hk, "\"legato\",\"humanize\"]") && strstr(hk, "\"legato\",\"humanize\"]") < mute,
            "Humanize moved to Hands (knob 7)"); }

    fresh(false); g_host_bpm = 90.0f; api->get_param(inst, "tempo_now", kn, sizeof kn);
    check(atof(kn) == 90.0, "Tempo Host: the host's tempo");
    api->set_param(inst, "pattern", "Down-Up 8ths"); chord_on(E); run(0.1);
    { double t0 = g_clock; run(2.0); h = hit_beats(); /* g_clock is in beats at g_bpm 120 */
      check(h.size() >= 3 && fabs((h[2] - h[1]) - 0.5 * 120.0 / 90.0) < 0.03, "no transport: the pattern runs at the host's 90 bpm"); (void)t0; }
    api->set_param(inst, "tempo_src", "Manual"); api->set_param(inst, "bpm", "150"); api->get_param(inst, "tempo_now", kn, sizeof kn);
    check(atof(kn) == 150.0, "Tempo Manual: its own setting");
    g_host_bpm = 0.0f; api->set_param(inst, "tempo_src", "Host"); api->get_param(inst, "tempo_now", kn, sizeof kn);
    check(atof(kn) == 150.0, "Tempo Host with no host tempo: falls back to the setting");

    { char big[65536]; int n = api->get_param(inst, "ui_hierarchy", big, sizeof big); int keys = 0;
      for (const char *q = big; (q = strstr(q, "\"key\":")); q++) keys++;
      check(n > 0 && n < (int)sizeof big && keys == N_PARAMS + 1, "ui_hierarchy: every parameter, typed, exactly once, plus the Groove readout"); }

    printf(fails ? "\n%d FAILED\n" : "\nall passed\n", fails);
    return fails ? 1 : 0;
}
