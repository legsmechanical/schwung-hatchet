/* Native checks on Hatchet AMP. They test the AUDIO, not the readback: a knob
 * that reads back correctly and changes nothing is the failure these exist
 * to catch. The input is Hatchet strumming chords, at its level (-6 dBFS peak).
 *   build/amp_test [calibrate]   — calibrate prints each voice's level */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
#include <ctime>

static audio_fx_api_v2_t *api; static void *inst; static int fails = 0;
static void check(bool ok, const char *what) { printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }

/* Hatchet itself, strumming E and A chords down-up in 8ths
 * (tests/fixtures/hatchet_strum.wav, 4 s), looped to length and scaled to a
 * peak. A synthetic plucked string was tried first and misled: it is a burst
 * of white noise that goes dull within milliseconds, nothing like a guitar
 * through an amp's treble-leaning tube stages. */
static std::vector<int16_t> chord(double seconds, double peak_db = -6.0) {
    static std::vector<int16_t> fx;
    if (fx.empty()) {
        FILE *f = fopen("tests/fixtures/hatchet_strum.wav", "rb");
        if (!f) { printf("FAIL  tests/fixtures/hatchet_strum.wav missing (run from the repo root)\n"); exit(1); }
        fseek(f, 44, SEEK_SET); int16_t v; while (fread(&v, 2, 1, f) == 1) fx.push_back(v); fclose(f);
    }
    int pk = 1; for (int16_t v : fx) pk = abs(v) > pk ? abs(v) : pk;
    float g = (float)(pow(10.0, peak_db / 20.0) * 32767.0 / pk);
    size_t n = (size_t)(seconds * 44100);
    std::vector<int16_t> s(2 * n);
    for (size_t i = 0; i < n; i++) s[2 * i] = s[2 * i + 1] = (int16_t)lrintf(fx[i % fx.size()] * g);
    return s;
}
static void fresh() { if (inst) api->destroy_instance(inst); inst = api->create_instance(NULL, NULL); }
static std::vector<int16_t> run(std::vector<int16_t> x) {
    for (size_t i = 0; i < x.size(); i += 256)          /* the last block may be short */
        api->process_block(inst, &x[i], (int)((x.size() - i) / 2 < 128 ? (x.size() - i) / 2 : 128));
    return x;
}
static double rms_db(const std::vector<int16_t> &x, int ch = 0, size_t from = 0) {
    double s = 0; size_t n = 0; for (size_t i = 2 * from + ch; i < x.size(); i += 2, n++) s += (double)x[i] * x[i];
    return 10 * log10(s / (n + 1) / (32768.0 * 32768.0) + 1e-30);
}
/* loudness while the chord is being played: its first half second */
static double body_db(const std::vector<int16_t> &x) { std::vector<int16_t> h(x.begin(), x.begin() + 2 * 22050); return rms_db(h); }
static double peak_db(const std::vector<int16_t> &x) { int p = 1; for (int16_t v : x) p = abs(v) > p ? abs(v) : p; return 20 * log10(p / 32768.0); }
/* energy in a band, from a Hann-windowed spectrum averaged over 4096-point frames */
static void fft(std::vector<double> &re, std::vector<double> &im) {
    size_t n = re.size();
    for (size_t i = 1, j = 0; i < n; i++) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); } }
    for (size_t len = 2; len <= n; len <<= 1) { double a = -2 * M_PI / len;
        for (size_t i = 0; i < n; i += len) for (size_t k = 0; k < len / 2; k++) {
            double wr = cos(a * k), wi = sin(a * k), xr = re[i + k + len / 2] * wr - im[i + k + len / 2] * wi, xi = re[i + k + len / 2] * wi + im[i + k + len / 2] * wr;
            re[i + k + len / 2] = re[i + k] - xr; im[i + k + len / 2] = im[i + k] - xi; re[i + k] += xr; im[i + k] += xi; } }
}
static double band_db(const std::vector<int16_t> &x, double lo, double hi, int ch = 0) {
    const size_t N = 4096; double s = 0; int frames = 0;
    for (size_t off = 0; 2 * (off + N) <= x.size(); off += N / 2, frames++) {
        std::vector<double> re(N), im(N, 0.0);
        for (size_t i = 0; i < N; i++) re[i] = x[2 * (off + i) + ch] / 32768.0 * (0.5 - 0.5 * cos(2 * M_PI * i / (N - 1)));
        fft(re, im);
        for (size_t k = (size_t)(lo * N / 44100); k <= (size_t)(hi * N / 44100) && k < N / 2; k++) s += re[k] * re[k] + im[k] * im[k];
    }
    return 10 * log10(s / (frames + 1) + 1e-30);
}
static std::vector<int16_t> take(const char *k1, const char *v1, const char *k2 = NULL, const char *v2 = NULL) {
    fresh(); if (k1) api->set_param(inst, k1, v1); if (k2) api->set_param(inst, k2, v2);
    return run(chord(2.0));
}

int main(int argc, char **argv) {
    api = move_audio_fx_init_v2(NULL);
    const char *voices[6] = {"Clean", "Chime", "Crunch", "Lead", "Metal", "Heavy"};

    if (argc > 1 && !strcmp(argv[1], "calibrate")) {
        for (int v = 0; v < 6; v++) { auto y = take("voice", voices[v]); printf("%-13s first 0.5 s %6.1f dBFS RMS  peak %6.1f dBFS\n", voices[v], body_db(y), peak_db(y)); }
        return 0;
    }

    fresh(); { std::vector<int16_t> z(2 * 44100, 0); auto y = run(z); bool zero = true; for (int16_t v : y) if (v) zero = false;
      check(zero, "silence in, silence out (exactly)"); }

    double lv[6], pk[6];
    for (int v = 0; v < 6; v++) { auto y = take("voice", voices[v]); lv[v] = body_db(y); pk[v] = peak_db(y); }
    double lo = 1e9, hi = -1e9; for (int v = 0; v < 6; v++) { lo = fmin(lo, lv[v]); hi = fmax(hi, lv[v]); }
    printf("      (voices at Gain 50, first 0.5 s: %.1f %.1f %.1f %.1f %.1f %.1f dBFS RMS)\n", lv[0], lv[1], lv[2], lv[3], lv[4], lv[5]);
    check(hi - lo < 3.0, "switching voice at the same Gain keeps the loudness within 3 dB");
    check(fabs(lv[2] + 16.0) < 3.0, "a strummed chord at Hatchet's level comes out around -16 dBFS RMS");
    bool headroom = true; for (int v = 0; v < 6; v++) if (pk[v] > -0.5) headroom = false;
    check(headroom, "no voice reaches full scale at the defaults");

    /* distortion, on a sine: what is not the fundamental, against it */
    auto thd = [&](const char *voice, const char *gain) {
        fresh(); api->set_param(inst, "voice", voice); api->set_param(inst, "gain", gain); api->set_param(inst, "cab", "None");
        std::vector<int16_t> x(2 * 88200); for (size_t i = 0; i < x.size() / 2; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.06 * 32767 * sin(2 * M_PI * 220.0 * i / 44100));
        auto y = run(x); return band_db(y, 300, 8000) - band_db(y, 200, 240); };
    for (int v = 0; v < 6; v++) {
        double lo10 = thd(voices[v], "10"), hi90 = thd(voices[v], "90");
        char what[96]; snprintf(what, sizeof what, "%s: more Gain, more distortion (harmonics %.0f -> %.0f dB)", voices[v], lo10, hi90);
        check(hi90 > lo10 + 3, what);
    }
    { auto a = take("bass", "0"), b = take("bass", "100");
      check(band_db(b, 60, 200) - band_db(a, 60, 200) > 3, "Bass turns up the low end (default voice)"); }
    for (int v = 0; v < 6; v++) { fresh(); api->set_param(inst, "voice", voices[v]); api->set_param(inst, "bass", "0"); auto a = run(chord(2.0));
        fresh(); api->set_param(inst, "voice", voices[v]); api->set_param(inst, "bass", "100"); auto b = run(chord(2.0));
        char w[80]; snprintf(w, sizeof w, "%s: Bass moves the lows at least 5 dB", voices[v]); check(band_db(b, 60, 200) - band_db(a, 60, 200) > 5, w); }
    { auto a = take("treble", "0"), b = take("treble", "100");
      check(band_db(b, 2500, 6000) - band_db(a, 2500, 6000) > 3, "Treble turns up the top"); }
    { auto a = take("mid", "0"), b = take("mid", "100");
      check(band_db(b, 400, 1200) - band_db(a, 400, 1200) > 2, "Mid turns up the middle"); }
    { auto a = take("presence", "0"), b = take("presence", "100");
      check(band_db(b, 3000, 8000) - band_db(a, 3000, 8000) > 2, "Presence turns up the bite"); }
    { auto none = take("cab", "None"), c4 = take("cab", "4x12"), c1 = take("cab", "1x12");
      check(band_db(none, 7000, 15000) - band_db(c4, 7000, 15000) > 15, "the cabinet rolls off the fizz above 7 kHz");
      check(fabs(band_db(c1, 2000, 6000) - band_db(c4, 2000, 6000)) > 0.5 || fabs(band_db(c1, 70, 200) - band_db(c4, 70, 200)) > 0.5, "the cabinets differ"); }
    { auto a = take("level", "0"), b = take("level", "-12");
      check(fabs((rms_db(a) - rms_db(b)) - 12.0) < 0.5, "Level -12 dB is 12 dB down"); }

    /* width */
    { auto y = take(NULL, NULL); bool same = true; for (size_t i = 0; i < y.size(); i += 2) if (y[i] != y[i + 1]) same = false;
      check(same, "Width 0: mono, both channels identical"); }
    { fresh(); api->set_param(inst, "width", "50"); auto y = run(chord(2.0));
      double side = 0, mid = 0; for (size_t i = 0; i < y.size(); i += 2) { double l = y[i], r = y[i + 1]; side += (l - r) * (l - r); mid += (l + r) * (l + r); }
      printf("      (Width 50: side %.1f dB under mid)\n", 10 * log10(mid / side));
      check(side > mid * 0.05, "Width 50: the two channels differ");
      fresh(); auto d = run(chord(2.0));
      check(fabs(rms_db(y, 0) - rms_db(d, 0)) < 1.5 && fabs(rms_db(y, 1) - rms_db(d, 1)) < 1.5, "Width does not change the loudness of either ear by much");
      /* the low end stays in the middle: below 100 Hz L and R are nearly the same */
      std::vector<int16_t> S(y.size()); for (size_t i = 0; i < y.size(); i += 2) S[i] = S[i + 1] = (int16_t)((y[i] - y[i + 1]) / 2);
      printf("      (Width 50, side under the left ear: 40-90 Hz %.1f dB, 1-4 kHz %.1f dB)\n", band_db(y, 40, 90) - band_db(S, 40, 90), band_db(y, 1000, 4000) - band_db(S, 1000, 4000));
      check(band_db(y, 40, 90) - band_db(S, 40, 90) > 12, "Width: the low end stays in the middle"); }

    /* room: a tail after the note, stereo, the lows left dry, nothing at 0 */
    { auto chord_then_rest = [&]() { auto x = chord(1.0); x.resize(x.size() + 2 * 44100, 0); return x; };
      fresh(); auto d = run(chord_then_rest());
      fresh(); api->set_param(inst, "room", "60"); auto r = run(chord_then_rest());
      auto tail_db = [&](const std::vector<int16_t> &y) { double e = 0; size_t a0 = 2 * (size_t)(1.08 * 44100), a1 = 2 * (size_t)(1.3 * 44100); for (size_t i = a0; i < a1; i++) e += (double)y[i] * y[i]; return 10 * log10(e / (a1 - a0) + 1e-9); };
      printf("      (Room 60: the 80-300 ms after the note %.1f dB vs dry %.1f dB; body %+.1f dB)\n", tail_db(r), tail_db(d), rms_db(r, 0) - rms_db(d, 0));
      check(tail_db(r) > tail_db(d) + 10, "Room: a tail after the note");
      bool differ = false; for (size_t i = 0; i < r.size(); i += 2) if (r[i] != r[i + 1]) { differ = true; break; }
      check(differ, "Room: stereo");
      check(fabs(band_db(r, 40, 100) - band_db(d, 40, 100)) < 0.5, "Room: the lows stay dry");
      check(rms_db(r, 0) - rms_db(d, 0) < 2.0, "Room 60 adds space, not much level");
      fresh(); api->set_param(inst, "room", "60"); run(chord(1.0)); api->set_param(inst, "room", "0");
      std::vector<int16_t> z(2 * 44100, 0); auto y = run(z); bool zero = true; for (size_t i = 2 * 4410; i < y.size(); i++) if (y[i]) zero = false;
      check(zero, "Room 0: out of the circuit"); }

    /* state, names, errors */
    fresh(); api->set_param(inst, "voice", "Lead"); api->set_param(inst, "treble", "77"); api->set_param(inst, "width", "30");
    char st[1024]; api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); char b[64];
    api->get_param(inst, "voice", b, sizeof b); bool v_ok = !strcmp(b, "Lead");
    api->get_param(inst, "treble", b, sizeof b); bool t_ok = atoi(b) == 77;
    api->get_param(inst, "width", b, sizeof b);
    check(v_ok && t_ok && atoi(b) == 30, "state: voice, an EQ setting and Width come back");
    api->set_param(inst, "cab", "2"); api->get_param(inst, "cab", b, sizeof b); check(!strcmp(b, "AC30 2x12"), "an enum is accepted by index and read back by name");
    check(api->get_param(inst, "nope", b, sizeof b) < 0, "an unknown key reads back negative");
    { char big[8192]; int n = api->get_param(inst, "chain_params", big, sizeof big); check(n > 0 && big[n - 1] == ']', "chain_params is complete"); }
    { fresh(); api->set_param(inst, "voice", "Metal"); api->set_param(inst, "gain", "100"); api->set_param(inst, "bass", "100");
      api->set_param(inst, "treble", "100"); api->set_param(inst, "presence", "100"); api->set_param(inst, "level", "12");
      auto y = run(chord(2.0, 0.0)); bool finite = true; for (int16_t v : y) if (v == -32768) finite = false;
      check(finite, "everything at maximum: clipped at full scale, never wrapped"); }

    /* MIDI: Hatchet PLAYER's presets set the amp */
    { fresh(); char b3[64];
      uint8_t m1[3] = {0xB0, 85, 5}, m2[3] = {0xB0, 86, 76}, m3[3] = {0xB0, 12, 64}, m4[3] = {0x90, 60, 100};
      move_audio_fx_on_midi(inst, m1, 3, 0); move_audio_fx_on_midi(inst, m2, 3, 0); move_audio_fx_on_midi(inst, m3, 3, 0); move_audio_fx_on_midi(inst, m4, 3, 0);
      api->get_param(inst, "voice", b3, sizeof b3); bool v_ok = !strcmp(b3, "Heavy");
      api->get_param(inst, "gain", b3, sizeof b3); bool g_ok = atoi(b3) == 60;
      api->get_param(inst, "level", b3, sizeof b3);
      check(v_ok && g_ok && atoi(b3) == -6, "CCs 85/86/12 set Voice (Heavy), Gain (60) and Level (-6 dB); a note changes nothing"); }

    /* cost */
    fresh(); api->set_param(inst, "voice", "Metal"); api->set_param(inst, "width", "50");
    auto x = chord(20.0); clock_t t0 = clock(); run(x); double cpu = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("amp: %.0fx realtime on this machine (%.0f us per 128-frame block)\n", 20.0 / cpu, cpu / (20.0 * 44100 / 128) * 1e6);

    printf(fails ? "\n%d FAILED\n" : "\nall passed\n", fails);
    return fails ? 1 : 0;
}
