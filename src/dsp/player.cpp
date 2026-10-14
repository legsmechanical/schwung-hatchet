/*
 * HATCHET PLAYER — a guitarist for HATCHET. A Schwung MIDI effect.
 *
 * Hold a chord and it plays a genre pattern in time with the transport (or its
 * own tempo when nothing is running). It does not make sound and it does not
 * spread strums itself: it sends HATCHET the notes of each hit plus the
 * control-protocol CCs that say HOW to play them — stroke direction, palm
 * mute, which strings, ghost, choke, style (HATCHET docs/STYLES.md). So every
 * pattern gets better whenever the guitar does.
 *
 * Patterns are 16th-note step strings, one or two bars:
 *
 *   D d   downstrum, accent / normal          U u   upstrum
 *   H h   downstrum on the high strings       K k   upstrum on the high strings
 *   M m   power-chord hit on the low strings: M open accent, m palm-muted chug
 *   x     dead-note strum (fret-hand muted)   b     the chord's lowest note alone
 *   1-6   pick one chord tone, lowest = 1 (arpeggios; tones ring on)
 *   -     stop everything (a choke / rest)    .     let it ring
 *
 * Lowercase hits are the WEAK ones that Intensity thins out.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <new>

/* ---- host ABI (layout-identical to both hosts' plugin_api_v1.h) ---- */
typedef struct host_api_v1 {
    uint32_t api_version;
    int sample_rate;
    int frames_per_block;
    uint8_t *mapped_memory;
    int audio_out_offset;
    int audio_in_offset;
    void (*log)(const char *msg);
    int (*midi_send_internal)(const uint8_t *msg, int len);
    int (*midi_send_external)(const uint8_t *msg, int len);
    int (*get_clock_status)(void);
    void *mod_emit_value;
    void *mod_clear_source;
    void *mod_host_ctx;
    float (*get_bpm)(void);
    int (*midi_inject_to_move)(const uint8_t *msg, int len);
    int (*slot_recv_channel)(void *instance);
    double (*get_beat_position)(void);   /* +112; < 0 when no transport runs */
    void *reserved[8];                   /* both hosts: never call past here */
} host_api_v1_t;

typedef struct midi_fx_api_v1 {
    uint32_t api_version;
    void *(*create_instance)(const char *module_dir, const char *config_json);
    void (*destroy_instance)(void *instance);
    int (*process_midi)(void *instance, const uint8_t *in_msg, int in_len,
                        uint8_t out_msgs[][3], int out_lens[], int max_out);
    int (*tick)(void *instance, int frames, int sample_rate,
                uint8_t out_msgs[][3], int out_lens[], int max_out);
    void (*set_param)(void *instance, const char *key, const char *val);
    int (*get_param)(void *instance, const char *key, char *buf, int buf_len);
} midi_fx_api_v1_t;

static const host_api_v1_t *g_host = NULL;

/* ---- HATCHET's control protocol (HATCHET docs/STYLES.md) ---- */
enum { CC_STYLE = 20, CC_NEXT_STROKE = 21, CC_MUTE_DEPTH = 22, CC_NEXT_RANGE = 26, CC_NEXT_GHOST = 31 };
enum { RANGE_LOW = 64, RANGE_HIGH = 110 };

/* ======================================================================== *
 *  Patterns
 * ======================================================================== */
/* HATCHET's style indices (its kStyles order). */
enum { S_NATURAL = 0, S_PUNK = 2, S_HARDCORE = 3, S_POPPUNK = 4, S_ANGULAR = 5, S_ATMOS = 6,
       S_NEWWAVE = 7, S_SKANK = 8, S_NERVOUS = 9, S_GOTH = 10, S_ETHEREAL = 11, S_JANGLE = 12,
       S_GARAGE = 13, S_LOUDQUIET = 14, S_NWOBHM = 15, S_DOOM = 16, S_SPEED = 17, S_STAX = 18,
       S_MOTOWN = 19, S_CHICKEN = 20, S_HARDROCK = 21, S_ARENA = 22 };

/* swing > 0 swings the off-16ths; < 0 swings the off-EIGHTHS by -swing (a shuffle). */
typedef struct { const char *name; const char *steps; int style; int swing; } pattern_t;

static const pattern_t kPatterns[] = {
    /* punk */
    {"Punk 8ths",        "D.d.D.d.D.d.D.d.",                 S_PUNK,      0},
    {"Hardcore",         "DdDdDdDdDdDdDdDd",                 S_HARDCORE,  0},
    {"Clash Stabs",      "..D-..D-..D-..D-",                 S_PUNK,      0},
    {"Buzzcocks 16ths",  "DuduDuduDuduDudu",                 S_POPPUNK,   0},
    /* post-punk */
    {"Gang of Four",     "H.x.-.H.x.H-x...",                 S_ANGULAR,   0},
    {"Joy Div Ostinato", "4.3.2.3.4.3.2.3.",                 S_ATMOS,     0},
    {"Wire Choke",       "D-D-D-D-D-D-D-D-",                 S_ANGULAR,   0},
    /* new wave */
    {"Cars Chug",        "m.m.m.m.m.m.m.m.",                 S_NEWWAVE,   0},
    {"Police Skank",     "..k-..k-..k-..k-",                 S_SKANK,     0},
    {"Heads Scratch",    "HxkxHxkxHxkxHxkx",                 S_NERVOUS,   0},
    /* goth */
    {"Sisters Drive",    "DuduDuduDuduDudu",                 S_GOTH,      0},
    {"Cure Arpeggio",    "1.2.3.4.3.2.1.2.",                 S_ETHEREAL,  0},
    {"Bauhaus Stabs",    "D.......D...D...",                 S_GOTH,      0},
    /* indie */
    {"Marr Jangle",      "1324132413241324",                 S_JANGLE,    0},
    {"Strokes 8ths",     "m.m.m.M.m.m.m.M.",                 S_GARAGE,    0},
    {"REM Arpeggio",     "1.2.3.4.2.3.4.3.",                 S_JANGLE,    0},
    {"Pixies Verse",     "m.m.m.m.m.m.m.m.",                 S_LOUDQUIET, 0},
    {"Pixies Chorus",    "D.dUD.dUD.dUD.dU",                 S_LOUDQUIET, 0},
    /* classic metal */
    {"Maiden Gallop",    "M.mmM.mmM.mmM.mm",                 S_NWOBHM,    0},
    {"Priest Chug",      "mmmmMmmmmmmmM.M.",                 S_NWOBHM,    0},
    {"Sabbath Riff",     "M.......M...M.M.",                 S_DOOM,      0},
    {"Motorhead 8ths",   "M.M.M.M.M.M.M.M.",                 S_SPEED,     0},
    {"Dio Ring",         "M...............M.......M.....M.", S_ARENA,     0},
    /* soul */
    {"Stax 2 and 4",     "....H-......H-..",                 S_STAX,      0},
    {"Mayfield Figure",  "1.2.3.2.1.3.2.3.",                 S_STAX,     20},
    {"Motown 16ths",     "x.H.x.H.x.H.x.H.",                 S_MOTOWN,    0},
    {"Chicken Scratch",  "xxxHxxkHxxxHxxkx",                 S_CHICKEN,   0},
    /* hard rock */
    {"ACDC Riff",        "D..-D.D-..D...D-",                 S_HARDROCK,  0},
    {"Zeppelin Ring",    "D.......D.D.....",                 S_HARDROCK,  0},
    {"Lizzy Shuffle",    "D.u.D.u.D.u.D.u.",                 S_HARDROCK,-66},
    /* utility */
    {"Downstrums",       "D...d...D...d...",                 S_NATURAL,   0},
    {"Down-Up 8ths",     "D.u.d.u.D.u.d.u.",                 S_NATURAL,   0},
    {"Folk Bass-Strum",  "b...d.u.b...d.u.",                 S_NATURAL,   0},
};
#define N_PATTERNS ((int)(sizeof(kPatterns) / sizeof(kPatterns[0])))

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
enum Kind { K_INT, K_ENUM };
typedef struct { const char *key, *name; Kind kind; int min, max, def; const char *unit; } param_def_t;

static const param_def_t PARAMS[] = {
    {"mode",      "Mode",       K_ENUM,  0,   1,   1, NULL},
    {"pattern",   "Pattern",    K_ENUM,  0,   N_PATTERNS - 1, 0, NULL},
    {"section",   "Section",    K_ENUM,  0,   1,   1, NULL},
    {"intensity", "Intensity",  K_INT,   0, 100,  50, "%"},
    {"swing",     "Swing",      K_INT,   0,  75,   0, "%"},
    {"swing_on",  "Swing On",   K_ENUM,  0,   1,   0, NULL},
    {"humanize",  "Humanize",   K_INT,   0, 100,  30, "%"},
    {"link",      "Set Style",  K_ENUM,  0,   1,   1, NULL},
    {"latch",     "Latch",      K_ENUM,  0,   1,   0, NULL},
    {"mute_dep",  "Mute Depth", K_INT,   0, 100,  80, "%"},
    {"bpm",       "Tempo",      K_INT,  40, 240, 120, "bpm"},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static const char *kModeOpts[]    = {"Off", "Play"};
static const char *kSectionOpts[] = {"Verse", "Chorus"};
static const char *kOffOn[]       = {"Off", "On"};
static const char *kSwingOpts[]   = {"16ths", "8ths"};
static const char *kPatternOpts[N_PATTERNS];

static int enum_opts(const char *key, const char *const **opts) {
    if (!strcmp(key, "mode"))    { *opts = kModeOpts;    return 2; }
    if (!strcmp(key, "pattern")) { *opts = kPatternOpts; return N_PATTERNS; }
    if (!strcmp(key, "section")) { *opts = kSectionOpts; return 2; }
    if (!strcmp(key, "link") || !strcmp(key, "latch")) { *opts = kOffOn; return 2; }
    if (!strcmp(key, "swing_on")) { *opts = kSwingOpts; return 2; }
    *opts = NULL; return 0;
}
static int pidx(const char *key) {
    for (int i = 0; i < N_PARAMS; i++) if (!strcmp(PARAMS[i].key, key)) return i;
    return -1;
}

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
#define MAX_NOTES 12

typedef struct {
    int      value[N_PARAMS];
    int      held[MAX_NOTES], nheld;          /* keys down now, ascending           */
    int      chord[MAX_NOTES], nchord;        /* what is being played (latched)     */
    int      sounding[MAX_NOTES], nsounding;  /* note-ons sent and not yet released */
    int      channel;
    int      playing;
    int64_t  next_step;                       /* absolute 16th index of the next hit */
    double   free_beat;                       /* own clock when no transport runs   */
    double   last_beat;
    int      sent_mute;                       /* last CC 22 value sent, -1 = none   */
    int      pending_style;                   /* style to send, -1 = none           */
    uint32_t rng;
} player_t;

static int val(const player_t *p, const char *key) { return p->value[pidx(key)]; }

static float rnd01(player_t *p) {
    uint32_t x = p->rng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; p->rng = x;
    return (float)(x >> 8) / 16777216.0f;
}

static void set_value(player_t *p, int i, int v) {
    const param_def_t *d = &PARAMS[i];
    if (v < d->min) v = d->min;
    if (v > d->max) v = d->max;
    p->value[i] = v;
    if (!strcmp(d->key, "pattern")) {
        /* A pattern brings its own feel: its swing, and (Set Style) the HATCHET
         * style it was written for. Both stay editable. */
        p->value[pidx("swing")] = abs(kPatterns[v].swing);
        p->value[pidx("swing_on")] = kPatterns[v].swing < 0 ? 1 : 0;
        if (val(p, "link")) p->pending_style = kPatterns[v].style;
    }
}

/* ---- output ---- */
typedef struct { uint8_t (*msgs)[3]; int *lens; int n, max; } out_t;
static int emit(out_t *o, uint8_t a, uint8_t b, uint8_t c) {
    if (o->n >= o->max) return 0;
    o->msgs[o->n][0] = a; o->msgs[o->n][1] = b; o->msgs[o->n][2] = c; o->lens[o->n] = 3; o->n++;
    return 1;
}
static void cc(player_t *p, out_t *o, int num, int v) { emit(o, (uint8_t)(0xB0 | p->channel), (uint8_t)num, (uint8_t)v); }
static void note_off(player_t *p, out_t *o, int n) { emit(o, (uint8_t)(0x80 | p->channel), (uint8_t)n, 0); }
static void note_on(player_t *p, out_t *o, int n, int v) {
    if (!emit(o, (uint8_t)(0x90 | p->channel), (uint8_t)n, (uint8_t)v)) return;   /* out of room: not sent, not owed an off */
    for (int i = 0; i < p->nsounding; i++) if (p->sounding[i] == n) return;
    if (p->nsounding < MAX_NOTES) p->sounding[p->nsounding++] = n;
}
static void release_all(player_t *p, out_t *o) {
    for (int i = 0; i < p->nsounding; i++) note_off(p, o, p->sounding[i]);
    p->nsounding = 0;
}
static void release_note(player_t *p, out_t *o, int n) {
    for (int i = 0; i < p->nsounding; i++)
        if (p->sounding[i] == n) { note_off(p, o, n); p->sounding[i] = p->sounding[--p->nsounding]; return; }
}
static void set_mute(player_t *p, out_t *o, int on) {
    int v = on ? (val(p, "mute_dep") * 127 + 50) / 100 : 0;
    if (on && v < 1) v = 1;
    if (v != p->sent_mute) { cc(p, o, CC_MUTE_DEPTH, v); p->sent_mute = v; }
}

/* ---- one step of the pattern ---- */
static int vel_of(player_t *p, int base) {
    float h = (float)val(p, "humanize") / 100.0f;
    int v = base + (int)((rnd01(p) - 0.5f) * 2.0f * h * 14.0f);
    return v < 1 ? 1 : (v > 127 ? 127 : v);
}

static void play_token(player_t *p, out_t *o, char t, int64_t step) {
    if (t == '.') return;
    if (p->nchord == 0) { release_all(p, o); return; }
    if (t == '-') { release_all(p, o); return; }

    /* Intensity: below 50 the weak (lowercase) hits drop out, more the lower
     * it goes; above 50 a busier player fills an upstroke after a hit. */
    int weak = (t >= 'a' && t <= 'z');
    float inten = (float)val(p, "intensity") / 100.0f;
    if (weak && t != 'b' && rnd01(p) > inten * 2.0f) return;

    int verse = val(p, "section") == 0;
    const int *c = p->chord; int n = p->nchord;

    if (t >= '1' && t <= '6') {                      /* arpeggio: one chord tone, the others ring on */
        int k = t - '1';
        int note = c[k % n] + 12 * (k / n);
        set_mute(p, o, verse);
        release_note(p, o, note);
        cc(p, o, CC_NEXT_STROKE, (step & 1) ? 127 : 1);
        note_on(p, o, note, vel_of(p, (step % 4 == 0) ? 104 : 92));
        return;
    }
    if (t == 'b') {                                  /* the bass note alone */
        set_mute(p, o, 0);
        release_all(p, o);
        cc(p, o, CC_NEXT_STROKE, 1);
        note_on(p, o, c[0], vel_of(p, 104));
        return;
    }

    int up = (t == 'U' || t == 'u' || t == 'K' || t == 'k');
    int lo = 0, hi = n;                              /* which chord notes this hit takes */
    int range = -1, muted = verse, ghost = 0, base = weak ? 88 : 116;
    switch (t) {
        case 'H': case 'h': case 'K': case 'k': range = RANGE_HIGH; if (n > 4) lo = n - 4; break;
        case 'M': range = RANGE_LOW; if (n > 3) hi = 3; muted = 0; base = 120; break;
        case 'm': range = RANGE_LOW; if (n > 3) hi = 3; muted = 1; base = 100; break;
        case 'x': ghost = 1; muted = 0; base = 70; break;
        default: break;
    }
    release_all(p, o);
    set_mute(p, o, muted);
    cc(p, o, CC_NEXT_STROKE, up ? 127 : 1);
    if (range >= 0) cc(p, o, CC_NEXT_RANGE, range);
    if (ghost) cc(p, o, CC_NEXT_GHOST, 127);
    for (int i = lo; i < hi; i++) note_on(p, o, c[i], vel_of(p, base));
}

/* Where step k falls, in beats. Swing pushes the off-beats late: the off-16ths
 * (up to half a 16th), or with Swing On = 8ths the off-eighths (up to three
 * quarters of a 16th; 66% is a triplet shuffle). */
static double step_time(const player_t *p, int64_t k) {
    double t = (double)k * 0.25, sw = (double)val(p, "swing") / 100.0;
    if (val(p, "swing_on") == 1) { if (k % 4 == 2) t += sw * 0.25; }
    else if (k & 1) t += sw * 0.125;
    return t;
}

/* ======================================================================== *
 *  API
 * ======================================================================== */
static void *create_instance(const char *module_dir, const char *config_json) {
    (void)module_dir; (void)config_json;
    player_t *p = new (std::nothrow) player_t();
    if (!p) return NULL;
    for (int i = 0; i < N_PATTERNS; i++) kPatternOpts[i] = kPatterns[i].name;
    for (int i = 0; i < N_PARAMS; i++) p->value[i] = PARAMS[i].def;
    p->nheld = p->nchord = p->nsounding = 0;
    p->channel = 0; p->playing = 0; p->next_step = 0;
    p->free_beat = 0.0; p->last_beat = -1.0;
    p->sent_mute = -1;
    p->pending_style = kPatterns[0].style;
    p->rng = 0x2545F491u;
    return p;
}
static void destroy_instance(void *inst) { delete (player_t *)inst; }

static void sort_notes(int *v, int n) {
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { int t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
}

static int process_midi(void *inst, const uint8_t *in, int len, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (!p || len < 1) return 0;
    uint8_t st = in[0] & 0xF0;
    int is_note = (st == 0x90 || st == 0x80) && len >= 3;
    if (!val(p, "mode") || !is_note) {                 /* Off, or not a note: pass it through */
        for (int i = 0; i < len && i < 3; i++) out_msgs[0][i] = in[i];
        out_lens[0] = len;
        return 1;
    }
    p->channel = in[0] & 0x0F;
    int note = in[1], on = (st == 0x90 && in[2] > 0);
    if (on) {
        if (p->nheld == 0 && val(p, "latch")) p->nchord = 0;   /* a new hand on the keys: a new chord */
        if (p->nheld < MAX_NOTES) { p->held[p->nheld++] = note; sort_notes(p->held, p->nheld); }
        if (p->nchord < MAX_NOTES) {
            int dup = 0; for (int i = 0; i < p->nchord; i++) if (p->chord[i] == note) dup = 1;
            if (!dup) { p->chord[p->nchord++] = note; sort_notes(p->chord, p->nchord); }
        }
    } else {
        for (int i = 0; i < p->nheld; i++) if (p->held[i] == note) { p->held[i] = p->held[--p->nheld]; break; }
        sort_notes(p->held, p->nheld);
        if (!val(p, "latch")) {
            p->nchord = p->nheld;
            memcpy(p->chord, p->held, sizeof(int) * (size_t)p->nheld);
        }
    }
    return o.n;   /* notes are the player's to play, not passed on */
}

static int tick(void *inst, int frames, int sample_rate, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (!p) return 0;
    if (p->pending_style >= 0) { cc(p, &o, CC_STYLE, p->pending_style); p->pending_style = -1; }
    if (!val(p, "mode")) { if (p->nsounding) release_all(p, &o); p->playing = 0; return o.n; }

    double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
    int transport = bp >= 0.0;
    double sr = sample_rate > 0 ? sample_rate : 44100;

    if (p->nchord == 0) {                             /* hands off: stop, let go of everything */
        if (p->playing) { release_all(p, &o); p->playing = 0; }
        if (!transport) p->free_beat += frames / sr * val(p, "bpm") / 60.0;
        return o.n;
    }
    if (!p->playing) {
        /* With the transport running the pattern stays on the bar and picks up
         * at the next 16th; without it, it starts from its top on the press. */
        p->playing = 1;
        if (transport) p->next_step = (int64_t)ceil(bp * 4.0 - 1e-9);
        else { p->free_beat = 0.0; p->next_step = 0; }
        if (val(p, "link")) cc(p, &o, CC_STYLE, kPatterns[val(p, "pattern")].style);
    }
    double now = transport ? bp : p->free_beat;
    if (transport && (now < p->last_beat - 0.01 || now > step_time(p, p->next_step) + 1.0))
        p->next_step = (int64_t)ceil(now * 4.0 - 1e-9);   /* the transport jumped: rejoin it */
    p->last_beat = now;

    const char *steps = kPatterns[val(p, "pattern")].steps;
    int len = (int)strlen(steps);
    int guard = 0;
    while (step_time(p, p->next_step) <= now + 1e-9 && guard++ < 4) {
        char t = steps[p->next_step % len];
        if (t == '.' && val(p, "intensity") > 50 && (p->next_step & 1) && strchr("DUdu", steps[(p->next_step + len - 1) % len])
            && rnd01(p) < (val(p, "intensity") - 50) / 100.0f)
            t = 'u';                                  /* a busier hand fills the upstroke */
        play_token(p, &o, t, p->next_step);
        p->next_step++;
    }
    if (!transport) p->free_beat += frames / sr * val(p, "bpm") / 60.0;
    return o.n;
}

/* ---- parameters / hierarchy ---- */
static int build_params_json(char *buf, int len) {
    int n = snprintf(buf, len, "[");
    for (int i = 0; i < N_PARAMS && n < len - 1024; i++) {
        const param_def_t *d = &PARAMS[i];
        if (i) n += snprintf(buf + n, len - n, ",");
        if (d->kind == K_ENUM) {
            const char *const *opts; int no = enum_opts(d->key, &opts);
            n += snprintf(buf + n, len - n, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
            for (int k = 0; k < no; k++) n += snprintf(buf + n, len - n, "%s\"%s\"", k ? "," : "", opts[k]);
            n += snprintf(buf + n, len - n, "],\"default\":%d}", d->def);
        } else {
            n += snprintf(buf + n, len - n, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d,\"step\":1%s%s%s}",
                          d->key, d->name, d->min, d->max, d->def, d->unit ? ",\"unit\":\"" : "", d->unit ? d->unit : "", d->unit ? "\"" : "");
        }
    }
    n += snprintf(buf + n, len - n, "]");
    return n;
}
static int build_hierarchy(char *buf, int len) {
    int n = snprintf(buf, len, "{\"levels\":{\"root\":{\"name\":\"HATCHET PLAYER\",\"params\":");
    n += build_params_json(buf + n, len - n);
    n += snprintf(buf + n, len - n, ",\"knobs\":[\"pattern\",\"section\",\"intensity\",\"swing\",\"swing_on\",\"humanize\",\"latch\"]}}}");
    return n;
}

static void set_param(void *inst, const char *key, const char *v) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !v) return;
    if (!strcmp(key, "state")) {
        for (int i = 0; i < N_PARAMS; i++) {
            char s[40]; snprintf(s, sizeof s, "\"%s\":", PARAMS[i].key);
            const char *q = strstr(v, s);
            if (q) { int x = atoi(q + strlen(s)); if (!strncmp(PARAMS[i].key, "swing", 5)) continue; set_value(p, i, x); }
        }
        const char *q = strstr(v, "\"swing\":");                /* after pattern, which sets its own */
        if (q) set_value(p, pidx("swing"), atoi(q + 8));
        q = strstr(v, "\"swing_on\":");
        if (q) set_value(p, pidx("swing_on"), atoi(q + 11));
        return;
    }
    int i = pidx(key);
    if (i < 0) return;
    if (PARAMS[i].kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(key, &opts);
        for (int k = 0; k < no; k++) if (!strcmp(v, opts[k])) { set_value(p, i, k); return; }
    }
    set_value(p, i, atoi(v));
}

static int get_param(void *inst, const char *key, char *buf, int len) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !buf || len <= 0) return -1;
    if (!strcmp(key, "ui_hierarchy")) return build_hierarchy(buf, len);
    if (!strcmp(key, "chain_params")) return build_params_json(buf, len);
    if (!strcmp(key, "state")) {
        int n = snprintf(buf, len, "{");
        for (int i = 0; i < N_PARAMS; i++) n += snprintf(buf + n, len - n, "%s\"%s\":%d", i ? "," : "", PARAMS[i].key, p->value[i]);
        n += snprintf(buf + n, len - n, "}");
        return n;
    }
    int i = pidx(key);
    if (i < 0) return -1;
    return snprintf(buf, len, "%d", p->value[i]);
}

static midi_fx_api_v1_t g_api = {1, create_instance, destroy_instance, process_midi, tick, set_param, get_param};

extern "C" midi_fx_api_v1_t *move_midi_fx_init(const host_api_v1_t *host) {
    g_host = host;
    return &g_api;
}
