/* Guitar prototype renderer: six instances of the retuned CHONK string, summed
 * into a prototype amp. Bypasses the CHONK wrapper entirely. */
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <vector>
#include <string>
#include "faust_shim.h"
#include "generated/dsp_guitar.hpp"
#include "generated/dsp_amp.hpp"

static const int SR = 44100;
static const int NSTR = 6;

struct Str {
    DSP_Guitar d; ZoneMap z;
    float pending = -1; int up = 0; float prev[64] = {0};
    void init() { d.init(SR); d.buildUserInterface(&z); set("WakeUp", 1); set("Articulation_Frets", 1); }
    void set(const char *l, float v) { FAUSTFLOAT *p = z.find(l); if (p) *p = v; else printf("no zone %s\n", l); }
};
static Str g_s[NSTR];
static DSP_Amp g_amp; static ZoneMap g_az;
static std::vector<float> g_out;
static bool g_altpick = false;
static float g_couple = 0.0f;   /* sympathetic coupling through the bridge */
static const int OPEN[6] = {40, 45, 50, 55, 59, 64};

static void all(const char *l, float v) { for (auto &s : g_s) s.set(l, v); }
static void amp(float drive_db, float level_db, int bypass) {
    *g_az.find("Drive") = drive_db; *g_az.find("Level") = level_db; *g_az.find("Bypass") = bypass;
}
static void pluck(int s, int note, int vel) {
    Str &x = g_s[s];
    x.set("Pick_Up", g_altpick ? (float)x.up : 0.0f); if (g_altpick) x.up ^= 1;
    x.set("Trigger", 0); x.pending = vel / 127.0f;
    x.set("gate", 1); x.set("gain", vel / 127.0f); x.set("key", (float)note);
}
static void fret(int s, int note) { g_s[s].set("key", (float)note); }   /* no re-pluck */
static void release(int s) { g_s[s].set("gate", 0); g_s[s].set("Trigger", 0); g_s[s].pending = -1; }
static void release_all() { for (int i = 0; i < NSTR; i++) release(i); }

static void render_frames(int n) {
    static float mix[64], tmp[64], out[64], junk[64], cin[64], prevsum[64];
    while (n > 0) {
        int c = n < 64 ? n : 64;
        memset(mix, 0, sizeof mix);
        memset(prevsum, 0, sizeof prevsum);
        for (auto &s : g_s) for (int i = 0; i < 64; i++) prevsum[i] += s.prev[i];
        for (auto &s : g_s) {
            /* every OTHER string's last block, fed in at this one's pick point */
            for (int i = 0; i < 64; i++) cin[i] = g_couple * (prevsum[i] - s.prev[i]);
            int done = 0;
            if (s.pending >= 0) {           /* one frame with Trigger at 0 forces the edge */
                FAUSTFLOAT *in[1] = {cin}, *o[2] = {tmp, junk};
                s.d.compute(1, in, o); done = 1;
                s.set("Trigger", s.pending); s.pending = -1;
            }
            if (c > done) { FAUSTFLOAT *in[1] = {cin + done}, *o2[2] = {tmp + done, junk}; s.d.compute(c - done, in, o2); }
            for (int i = 0; i < c; i++) { mix[i] += tmp[i]; s.prev[i] = tmp[i]; }
            for (int i = c; i < 64; i++) s.prev[i] = 0;
        }
        FAUSTFLOAT *in[1] = {mix}, *o[1] = {out};
        g_amp.compute(c, in, o);
        g_out.insert(g_out.end(), out, out + c);
        n -= c;
    }
}
static void ms(int m) { render_frames((int)((long long)SR * m / 1000)); }
static void mark(const char *what) { printf("  %6.1fs  %s\n", g_out.size() / (float)SR, what); }

static void write_wav(const char *path, float gain) {
    FILE *f = fopen(path, "wb"); if (!f) { printf("cannot write %s\n", path); return; }
    uint32_t n = (uint32_t)g_out.size(), bytes = n * 2, rate = SR, br = SR * 2, riff = 36 + bytes, fs = 16;
    uint16_t ch = 1, bits = 16, fmt = 1, al = 2;
    fwrite("RIFF",1,4,f); fwrite(&riff,4,1,f); fwrite("WAVEfmt ",1,8,f); fwrite(&fs,4,1,f);
    fwrite(&fmt,2,1,f); fwrite(&ch,2,1,f); fwrite(&rate,4,1,f); fwrite(&br,4,1,f); fwrite(&al,2,1,f); fwrite(&bits,2,1,f);
    fwrite("data",1,4,f); fwrite(&bytes,4,1,f);
    int clipped = 0; float peak = 0;
    for (float v : g_out) { if (v != v) { printf("NaN in output!\n"); break; }
        float a = v < 0 ? -v : v; if (a > peak) peak = a;
        v *= gain; if (v > 1) { v = 1; clipped++; } if (v < -1) { v = -1; clipped++; }
        int16_t q = (int16_t)(v * 32767); fwrite(&q,2,1,f); }
    fclose(f);
    printf("wrote %s  %.1f s  raw peak %.3f  clipped %d\n", path, n / (float)SR, peak, clipped);
}

static void strum(const int *notes, int vel, int gap_ms, bool down) {
    for (int k = 0; k < NSTR; k++) { int s = down ? k : NSTR - 1 - k; if (notes[s] < 0) continue;
        pluck(s, notes[s], vel - (down ? k : NSTR-1-k) * 2); ms(gap_ms); }
}

int main(int argc, char **argv) {
    std::string mode = argc > 1 ? argv[1] : "demo";
    const char *out = argc > 2 ? argv[2] : "out.wav";
    float gain = argc > 3 ? atof(argv[3]) : 1.0f;
    for (int i = 0; i < NSTR; i++) { g_s[i].init(); g_s[i].set("String_Open", (float)OPEN[i]); }
    g_amp.init(SR); g_amp.buildUserInterface(&g_az);
    all("Articulation_Pick", 1); all("Bass_Thump", 15); all("Brightness", 70); all("Tone_Knob", 85);
    all("Sustain", 100); all("Pick_Position", 40); all("Pickup_Config", 4);

    if (mode == "tune") {          /* tune out.wav <loose> <cfg> <string> notes... : DI, 2 s per note */
        amp(0, 0, 1);
        all("Loose", atof(argv[3])); all("Pickup_Config", atof(argv[4])); int s = atoi(argv[5]);
        for (int a = 6; a < argc; a++) { int n = atoi(argv[a]); pluck(s, n, 100); ms(1700); release(s); ms(300); }
        write_wav(out, 1.0f); return 0;
    }

    clock_t t0 = clock();
    const int E[6]  = {40, 47, 52, 56, 59, 64};
    const int Am[6] = {-1, 45, 52, 57, 60, 64};
    const int G[6]  = {43, 47, 50, 55, 59, 67};
    const char *CFG[11] = {"Strat bridge", "Strat bridge+middle", "Strat middle", "Strat middle+neck", "Strat neck",
                           "Humbucker bridge", "Humbucker both", "Humbucker neck", "P90 bridge", "P90 both", "P90 neck"};
    auto loose = [](float pct) { all("Loose", pct); g_couple = 0.0006f * pct / 100.0f; };

    auto lead = [&]() {
    { int l[5] = {69, 72, 74, 76, 79};
      for (int i = 0; i < 5; i++) { pluck(5, l[i], 105); ms(200); release(5); ms(20); }
      all("Articulation_Legato", 1);
      pluck(5, 76, 105); ms(160); fret(5, 79); ms(160); fret(5, 76); ms(160); fret(5, 74); ms(260);
      all("Articulation_Legato", 0); release(5); ms(40);
      pluck(4, 74, 112);
      for (int i = 0; i <= 40; i++) { g_s[4].set("PitchWheel", i / 40.0f); ms(8); }
      ms(900);
      for (int i = 40; i >= 0; i--) { g_s[4].set("PitchWheel", i / 40.0f); ms(5); }
      release(4); ms(60);
      g_s[5].set("Articulation_Glide", 1); g_s[5].set("Glide_Time", 180);
      pluck(5, 69, 110); ms(250); fret(5, 81); ms(1300); release(5);
      g_s[5].set("Articulation_Glide", 0); }
    };
    if (mode == "lead") {          /* the lead line alone, four ways */
        loose(60); all("Midi_PitchWheel_range", 2); all("Pickup_Config", 7);
        mark("A. as in the demo: crunch, frets on");            amp(30, -11, 0); lead(); ms(700);
        mark("B. crunch, frets OFF");   all("Articulation_Frets", 0); lead(); ms(700); all("Articulation_Frets", 1);
        mark("C. clean amp, frets on");                          amp(2, 0, 0);    lead(); ms(700);
        mark("D. no amp at all, frets on");                      amp(0, 6, 1);    lead(); ms(700);
        write_wav(out, gain); return 0;
    }
    if (mode == "gestures") {      /* each lead technique alone, DI, for an amp to be put behind it */
        loose(60); all("Midi_PitchWheel_range", 2); all("Pickup_Config", atof(argc > 4 ? argv[4] : "7")); amp(0, 0, 1);
        const int s = 5;
        auto wheel = [&](float from, float to, int dur) { for (int i = 0; i <= dur / 4; i++) { g_s[s].set("PitchWheel", from + (to - from) * i / (dur / 4.0f)); ms(4); } };
        mark("1. picked notes: A4 C5 D5 E5 G5");
        { int l[5] = {69, 72, 74, 76, 79}; for (int i = 0; i < 5; i++) { pluck(s, l[i], 105); ms(330); release(s); ms(20); } } ms(600);
        mark("2. slow hammer-on E5>G5 and pull-off G5>E5, twice (one pick, then left hand only)");
        g_s[s].set("Articulation_Legato", 1); g_s[s].set("Glide_Time", 3);
        pluck(s, 76, 105); ms(400); fret(s, 79); ms(400); fret(s, 76); ms(400); fret(s, 79); ms(400); fret(s, 76); ms(500); release(s); ms(600);
        mark("3. fast trill E5/G5 (one pick)");
        pluck(s, 76, 105); ms(150); for (int i = 0; i < 6; i++) { fret(s, 79); ms(100); fret(s, 76); ms(100); } ms(400); release(s);
        g_s[s].set("Articulation_Legato", 0); g_s[s].set("Glide_Time", 35); ms(600);
        mark("4. bend D5 up a whole tone to E5, hold, release");
        pluck(s, 74, 110); ms(250); wheel(0, 1, 350); ms(700); wheel(1, 0, 250); ms(300); release(s); ms(600);
        mark("5. vibrato on E5");
        pluck(s, 76, 108); ms(350);
        for (int i = 0; i < 375; i++) { g_s[s].set("PitchWheel", 0.15f * sinf(i * 0.004f * 6.2832f * 5.5f)); ms(4); }
        g_s[s].set("PitchWheel", 0); release(s); ms(600);
        mark("6. slide A4 > A5, stepping over the frets");
        g_s[s].set("Articulation_Glide", 1); g_s[s].set("Glide_Time", 180);
        pluck(s, 69, 110); ms(350); fret(s, 81); ms(1100); release(s); ms(600);
        mark("7. slide A4 > A5, smooth (frets off, as with a bottleneck)");
        g_s[s].set("Articulation_Frets", 0);
        pluck(s, 69, 110); ms(350); fret(s, 81); ms(1100); release(s); ms(700);
        write_wav(out, gain); return 0;
    }
    if (mode == "mix") {           /* chords, a riff and a short lead, DI, for amps to be put behind */
        loose(60); amp(0, 0, 1); all("Midi_PitchWheel_range", 2);
        mark("chords: E / Am / G (Strat middle+neck)");
        all("Pickup_Config", 3); all("Ring", 100);
        { const int *prog[3] = {E, Am, G};
          for (int c = 0; c < 3; c++) { strum(prog[c], 105, 14, true); ms(480); strum(prog[c], 85, 9, false); ms(240); strum(prog[c], 95, 12, true); ms(620); } }
        release_all(); all("Ring", 0); ms(400);
        mark("riff: palm-muted E5 eighths, then open chords (Humbucker bridge)");
        all("Pickup_Config", 5); g_altpick = true;
        for (int bar = 0; bar < 2; bar++) {
            all("Articulation_Mute", 1);
            for (int i = 0; i < 6; i++) { pluck(0, 40, 110); pluck(1, 47, 108); ms(170); release(0); release(1); ms(40); }
            all("Articulation_Mute", 0);
            pluck(0, bar ? 43 : 40, 118); pluck(1, bar ? 50 : 47, 116); pluck(2, bar ? 55 : 52, 114); ms(800); release_all(); ms(60);
        }
        g_altpick = false; ms(400);
        mark("lead: picked notes, a bend, vibrato (Humbucker neck)");
        all("Pickup_Config", 7);
        { int l[5] = {69, 72, 74, 76, 79}; for (int i = 0; i < 5; i++) { pluck(5, l[i], 105); ms(260); release(5); ms(20); }
          pluck(5, 74, 110); ms(200); for (int i = 0; i <= 80; i++) { g_s[5].set("PitchWheel", i / 80.0f); ms(4); } ms(300);
          for (int i = 0; i < 300; i++) { g_s[5].set("PitchWheel", 1.0f + 0.12f * sinf(i * 0.004f * 6.2832f * 5.5f)); ms(4); }
          g_s[5].set("PitchWheel", 0); release(5); }
        ms(700);
        write_wav(out, gain); return 0;
    }
    if (mode == "metal") {         /* metal <out> <gain> rhythm|lead <take> : drop-D, DI, on a fixed 9 s clock */
        std::string part = argv[4]; int take = atoi(argv[5]);
        loose(60); amp(0, 0, 1); all("Take", (float)take); all("Midi_PitchWheel_range", 2);
        g_s[0].set("String_Open", 38);                        /* drop D */
        srand(1234 + take * 77);
        long long T = 0;                                      /* schedule in ms; jitter never accumulates */
        auto until = [&](long long t) { long long target = (t + (part == "rhythm" ? rand() % 9 - 4 : 0)) * SR / 1000; long long now = (long long)g_out.size();
                                        if (target > now) render_frames((int)(target - now)); };
        auto step = [&](int d) { T += d; until(T); };
        if (part == "rhythm") {
            all("Pickup_Config", 5); all("Pick_Position", 25); g_altpick = true;
            const int acc[4][3] = {{41, 48, 53}, {43, 50, 55}, {41, 48, 53}, {44, 51, 56}};
            for (int bar = 0; bar < 4; bar++) {
                all("Articulation_Mute", 1);
                for (int gal = 0; gal < 3; gal++) { const int d[3] = {188, 94, 93};
                    for (int i = 0; i < 3; i++) { pluck(0, 38, 115); pluck(1, 45, 112); step(d[i] - 25); release(0); release(1); step(25); } }
                all("Articulation_Mute", 0);
                for (int i = 0; i < 3; i++) pluck(i, acc[bar][i], 120); step(345); release_all(); step(30);
            }
            const int ring[4][3] = {{38, 45, 50}, {46, 53, 58}, {48, 55, 60}, {38, 45, 50}};
            for (int c = 0; c < 4; c++) { for (int i = 0; i < 3; i++) pluck(i, ring[c][i], 122); step(700); release_all(); step(50); }
            g_altpick = false;
        } else {
            all("Pickup_Config", 7); const int s = 5;
            auto vib = [&](float centre, int dur) { for (int i = 0; i < dur / 4; i++) { g_s[s].set("PitchWheel", centre + 0.13f * sinf(i * 0.004f * 6.2832f * 5.8f)); step(4); } g_s[s].set("PitchWheel", centre); };
            g_s[s].set("Articulation_Legato", 1); g_s[s].set("Glide_Time", 3);          /* legato run, 16ths */
            { int run[16] = {74, 76, 77, 79, 81, 79, 77, 76, 77, 79, 81, 82, 84, 82, 81, 79};
              pluck(s, run[0], 112); step(94); for (int i = 1; i < 16; i++) { fret(s, run[i]); step(94); } }
            g_s[s].set("Articulation_Legato", 0); release(s); step(20);
            pluck(s, 79, 118); step(60); for (int i = 0; i <= 30; i++) { g_s[s].set("PitchWheel", i / 30.0f); step(4); } vib(1.0f, 1150); /* bend G5>A5 */
            g_s[s].set("PitchWheel", 0); release(s); step(26);
            g_altpick = true;                                                              /* picked 16ths down */
            { int run[16] = {81, 79, 77, 76, 74, 72, 70, 69, 77, 76, 74, 72, 70, 69, 67, 65};
              for (int i = 0; i < 16; i++) { pluck(s, run[i], 110); step(80); release(s); step(14); } }
            g_altpick = false;
            pluck(s, 74, 116); step(250); vib(0, 1050); release(s); step(40);              /* long D5 */
            g_s[s].set("Articulation_Glide", 1); g_s[s].set("Glide_Time", 120);            /* slide to D6, hold */
            pluck(s, 77, 118); step(180); fret(s, 86); step(450); vib(0, 1300); release(s);
        }
        until(9600); write_wav(out, gain); return 0;
    }
    if (mode == "stress") {        /* coupling stability: a let-ring chord, 25 s */
        amp(0, 0, 1); loose(100); all("Ring", 100); strum(E, 120, 10, true); ms(25000);
        write_wav(out, 1.0f); return 0;
    }

    amp(2, 0, 0);
    const float lv[3] = {0, 60, 100};
    for (int k = 0; k < 3; k++) {
        char b[96]; snprintf(b, sizeof b, "1%c. same note, same velocity, x8 — Loose %d", 'a' + k, (int)lv[k]); mark(b);
        loose(lv[k]); all("Pickup_Config", 4);
        for (int i = 0; i < 8; i++) { pluck(3, 57, 100); ms(230); release(3); ms(20); }
        ms(500);
    }

    for (int k = 0; k < 2; k++) {
        mark(k ? "2b. E / Am / G strummed, let ring — Loose 60, strings coupled" : "2a. E / Am / G strummed, let ring — Loose 0");
        loose(k ? 60 : 0); all("Pickup_Config", 3); all("Ring", 100);
        const int *prog[3] = {E, Am, G};
        for (int c = 0; c < 3; c++) {
            strum(prog[c], 105, 14, true);  ms(520);
            strum(prog[c], 85, 9, false);   ms(260);
            strum(prog[c], 95, 12, true);   ms(800);
        }
        release_all(); all("Ring", 0); ms(500);
    }
    loose(60);

    for (int c = 0; c < 11; c++) {
        char b[96]; snprintf(b, sizeof b, "3. pickup %d: %s", c, CFG[c]); mark(b);
        all("Pickup_Config", (float)c);
        int riff[5] = {40, 43, 45, 52, 55}; int rs[5] = {0, 0, 1, 2, 2};
        for (int i = 0; i < 5; i++) { pluck(rs[i], riff[i], 100); ms(190); release(rs[i]); ms(20); }
        all("Ring", 100); strum(E, 100, 12, true); ms(900); release_all(); all("Ring", 0); ms(350);
    }

    mark("4. crunch, Humbucker bridge: palm-muted E5 eighths (alt pick), then open chords");
    amp(30, -11, 0); all("Pickup_Config", 5); g_altpick = true;
    for (int bar = 0; bar < 2; bar++) {
        all("Articulation_Mute", 1);
        for (int i = 0; i < 6; i++) { pluck(0, 40, 110); pluck(1, 47, 108); ms(170); release(0); release(1); ms(40); }
        all("Articulation_Mute", 0);
        pluck(0, bar ? 43 : 40, 118); pluck(1, bar ? 50 : 47, 116); pluck(2, bar ? 55 : 52, 114); ms(800); release_all(); ms(60);
    }
    g_altpick = false; ms(400);

    mark("5. crunch, P90 bridge: the same riff");
    all("Pickup_Config", 8); g_altpick = true;
    for (int bar = 0; bar < 2; bar++) {
        all("Articulation_Mute", 1);
        for (int i = 0; i < 6; i++) { pluck(0, 40, 110); pluck(1, 47, 108); ms(170); release(0); release(1); ms(40); }
        all("Articulation_Mute", 0);
        pluck(0, bar ? 43 : 40, 118); pluck(1, bar ? 50 : 47, 116); pluck(2, bar ? 55 : 52, 114); ms(800); release_all(); ms(60);
    }
    g_altpick = false; ms(400);

    mark("6. crunch lead, Humbucker neck: picked, hammer-ons, a bend, a slide");
    all("Pickup_Config", 7); all("Midi_PitchWheel_range", 2);
    lead();
    ms(800);

    double cpu = (double)(clock() - t0) / CLOCKS_PER_SEC, audio = g_out.size() / (double)SR;
    printf("rendered %.1f s in %.2f s — %.0fx realtime for SIX strings + amp (workstation)\n", audio, cpu, audio / cpu);
    write_wav(out, gain);
    return 0;
}
