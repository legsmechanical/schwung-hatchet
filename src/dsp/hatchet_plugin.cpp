/*
 * HATCHET — a physically modeled six-string electric guitar for Schwung / Move.
 *
 * The string is OneTrick CHONK's waveguide bass string (Punk Labs LLC,
 * GPL-3.0-or-later, https://punklabs.com/ot-chonk), retuned for a guitar's
 * range and given magnetic pickups, per-pick variation and string coupling in
 * src/dsp/faust/guitar.dsp. That file is compiled to C++ by scripts/gen_dsp.sh
 * and committed under generated/ — never hand-edited.
 *
 * VOICE MODEL — six strings, and a voice IS a string.
 * Each of the six waveguides is tuned to one open string (E A D G B e) and can
 * only sound notes from its open pitch to 24 frets above it, the way the real
 * one can. A note-on is given to a string, not to a free voice: that is what
 * lets the pickups and the pick sit at a fixed distance along each string, and
 * it is why playing a second note on a string that is ringing replaces the
 * first, as it does under a finger.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <new>

#include "faust_shim.h"
#include "generated/dsp_guitar.hpp"

/* ---- host / plugin ABI (mirrors src/host/plugin_api_v1.h in the host) ---- */
#ifndef MOVE_SAMPLE_RATE
#define MOVE_SAMPLE_RATE 44100
#endif
#ifndef MOVE_FRAMES_PER_BLOCK
#define MOVE_FRAMES_PER_BLOCK 128
#endif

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
    /* Appended by the host after slot_recv_channel; unused here, but the tail
     * is carried so this copy stays layout-identical to the real header. */
    double (*get_beat_position)(void);
    int (*midi_send_internal_slot)(int slot, const uint8_t *msg, int len);
    int (*clock_output_enabled)(void);
} host_api_v1_t;

typedef struct plugin_api_v2 {
    uint32_t api_version;
    void *(*create_instance)(const char *module_dir, const char *json_defaults);
    void (*destroy_instance)(void *instance);
    void (*on_midi)(void *instance, const uint8_t *msg, int len, int source);
    void (*set_param)(void *instance, const char *key, const char *val);
    int (*get_param)(void *instance, const char *key, char *buf, int buf_len);
    int (*get_error)(void *instance, char *buf, int buf_len);
    void (*render_block)(void *instance, int16_t *out_interleaved_lr, int frames);
} plugin_api_v2_t;

#define MOVE_PLUGIN_API_VERSION_2 2

static const host_api_v1_t *g_host = NULL;

/* ======================================================================== *
 *  Strings
 * ======================================================================== */
#define HATCHET_STRINGS 6
#define HATCHET_FRETS   24
static const int kOpen[HATCHET_STRINGS] = {40, 45, 50, 55, 59, 64};   /* E2 A2 D3 G3 B3 E4 */
#define HATCHET_MIN_NOTE 38      /* drop D: the low string is allowed two frets below its nut */
#define HATCHET_MAX_NOTE (64 + HATCHET_FRETS)

/* How much of every OTHER string's output is fed into each string's pick
 * point at Loose 100. Measured stable over a 25 s let-ring chord in the
 * prototype; the strings are high-Q resonators, so this is not a number to
 * raise by feel. */
#define HATCHET_COUPLE 0.0006f

/* Six strings picked on the same sample at velocity 127 peak just under full
 * scale with this (measured: 1.00 and clipping at 0.6). */
#define HATCHET_OUT_TRIM 0.42f

/* A rest this long puts the pick back on a downstroke (CHONK's rule: the
 * clock runs only while nothing is held). */
#define HATCHET_ALTPICK_RESET_MS 1000

/* Per-pick random values the string model reads (pick position, strength,
 * click level, click brightness, pitch, pick width). */
#define HATCHET_RND 6

/* A free string whose output has stayed under this for this many blocks is
 * not computed at all. -100 dBFS, a quarter of a second: far below anything
 * audible through an amp, and long enough that a release tail is over. */
#define HATCHET_SLEEP_LEVEL  1.0e-5f
#define HATCHET_SLEEP_BLOCKS 86
#define HATCHET_WARMUP_BLOCKS 64      /* ~190 ms of silence per string at create */

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
enum ParamKind {
    K_NUM,      /* numeric, display == zone value, written to every string */
    K_TOGGLE,   /* Off/On enum -> 0.0/1.0 button, written to every string  */
    K_PICKUP,   /* the pickup configuration enum                           */
    K_HOST      /* wrapper-side only: no Faust zone                        */
};

static const char *kPickupOpts[] = {
    "Strat Bridge", "Strat Br+Mid", "Strat Middle", "Strat Mid+Nk", "Strat Neck",
    "HB Bridge", "HB Both", "HB Neck",
    "P90 Bridge", "P90 Both", "P90 Neck",
};
#define HATCHET_PICKUPS ((int)(sizeof(kPickupOpts) / sizeof(kPickupOpts[0])))

typedef struct {
    const char *key;      /* Schwung param key                   */
    const char *name;     /* label shown on the device           */
    const char *zone;     /* Faust label, or NULL for K_HOST     */
    ParamKind   kind;
    float       min, max, def;
    const char *unit;
} param_def_t;

/* Order is the order the state blob is written in; the UI order is
 * kUiHierarchy's job. */
static const param_def_t PARAMS[] = {
    {"pickup",   "Pickup",      "Pickup_Config",     K_PICKUP,   0,  10,   4, NULL},
    {"loose",    "Loose",       "Loose",             K_NUM,      0, 100,  60, "%"},
    {"pickpos",  "Pick Pos",    "Pick_Position",     K_NUM,      0, 100,  40, "%"},
    {"bright",   "Brightness",  "Brightness",        K_NUM,      0, 100,  70, "%"},
    {"tone",     "Tone",        "Tone_Knob",         K_NUM,      0, 100,  85, "%"},
    {"sustain",  "Sustain",     "Sustain",           K_NUM,      0, 100, 100, "%"},
    {"ring",     "Ring",        "Ring",              K_NUM,      0, 100,   0, "%"},
    {"strike",   "Pick Hard",   "StrikeHardness",    K_NUM,      0, 100,  50, "%"},
    {"mute",     "Palm Mute",   "Articulation_Mute", K_TOGGLE,   0,   1,   0, NULL},
    {"altpick",  "Alt Pick",    NULL,                K_TOGGLE,   0,   1,   1, NULL},
    {"depth",    "Pick Depth",  "Pick_Depth",        K_NUM,      0, 200, 100, "%"},
    {"gain",     "Volume",      NULL,                K_HOST,   -60,   6,   0, "dB"},
    {"pw_range", "Bend Range",  "Midi_PitchWheel_range", K_NUM,  0,  12,   2, "st"},
    {"sens",     "Vel Sens",    NULL,                K_HOST,     0, 100, 100, "%"},
};
#define HATCHET_PARAM_COUNT ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static const param_def_t *find_param(const char *key) {
    for (int i = 0; i < HATCHET_PARAM_COUNT; i++)
        if (strcmp(PARAMS[i].key, key) == 0) return &PARAMS[i];
    return NULL;
}
static int param_index(const char *key) { const param_def_t *p = find_param(key); return p ? (int)(p - PARAMS) : -1; }

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
typedef struct {
    DSP_Guitar  dsp;
    ZoneMap     zones;
    FAUSTFLOAT *zone[HATCHET_PARAM_COUNT];
    FAUSTFLOAT *z_gate, *z_gain, *z_key, *z_trigger, *z_pick_up, *z_pitchwheel, *z_wake;
    int         note;        /* MIDI note sounding on this string, or -1 when free */
    uint32_t    age;         /* note-on counter value when it was last picked      */
    int         sustained;   /* key is up, the pedal is holding it                 */
    float       pending;     /* velocity waiting for a forced trigger edge, or -1  */
    FAUSTFLOAT *z_rnd[HATCHET_RND];
    int         asleep;      /* not being computed: free, and nothing left ringing */
    int         quiet;       /* consecutive blocks below the sleep threshold       */
    float       prev[MOVE_FRAMES_PER_BLOCK];   /* last block, for the coupling     */
} hatchet_string_t;

typedef struct {
    hatchet_string_t s[HATCHET_STRINGS];
    float    value[HATCHET_PARAM_COUNT];      /* display units */
    uint32_t counter;
    int      sustain_pedal;
    int      next_up;                     /* 1 if the NEXT stroke is an upstroke */
    int      idle_frames;
    int      octave_transpose;
    uint32_t rng;                         /* xorshift state for the per-pick values */
    int      no_sleep;                    /* test hook: compute every string always */
    char     module_dir[512];
} hatchet_t;

static float rnd_bipolar(hatchet_t *a) {
    uint32_t x = a->rng;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    a->rng = x;
    return (float)(x >> 8) / 8388608.0f - 1.0f;      /* -1..1 */
}

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static int held_count(const hatchet_t *a) {
    int n = 0;
    for (int i = 0; i < HATCHET_STRINGS; i++) if (a->s[i].note >= 0) n++;
    return n;
}

static void set_value(hatchet_t *a, int i, float display) {
    const param_def_t *p = &PARAMS[i];
    float v = clampf(display, p->min, p->max);
    if (p->kind == K_PICKUP) v = floorf(v + 0.5f);
    a->value[i] = v;
    if (!p->zone) return;
    float z = (p->kind == K_TOGGLE) ? (v >= 0.5f ? 1.0f : 0.0f) : v;
    for (int s = 0; s < HATCHET_STRINGS; s++)
        if (a->s[s].zone[i]) *a->s[s].zone[i] = (FAUSTFLOAT)z;
}

/* ======================================================================== *
 *  Voice: which string plays a note
 * ======================================================================== */
static int string_can_play(int s, int note) {
    int low = (s == 0) ? HATCHET_MIN_NOTE : kOpen[s];
    return note >= low && note <= kOpen[s] + HATCHET_FRETS;
}

/* The string for a new note, in this order:
 *   1. a string already sounding that exact note (it is re-picked);
 *   2. the free string that plays it at the LOWEST fret — open-position
 *      fingering, which is also the brightest, longest-ringing place for it;
 *   3. nothing free: the string that can play it and was picked longest ago. */
static int choose_string(const hatchet_t *a, int note) {
    int best = -1, best_fret = 999;
    for (int s = 0; s < HATCHET_STRINGS; s++)
        if (a->s[s].note == note) return s;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        if (!string_can_play(s, note) || a->s[s].note >= 0) continue;
        int fret = note - kOpen[s];
        if (fret < best_fret) { best_fret = fret; best = s; }
    }
    if (best >= 0) return best;
    uint32_t oldest = 0xffffffffu;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        if (!string_can_play(s, note)) continue;
        if (a->s[s].age < oldest) { oldest = a->s[s].age; best = s; }
    }
    return best;
}

static void string_release(hatchet_string_t *st) {
    if (st->z_gate) *st->z_gate = 0.0f;
    if (st->z_trigger) *st->z_trigger = 0.0f;
    st->pending = -1.0f;
    st->note = -1;
    st->sustained = 0;
}

static void note_on(hatchet_t *a, int note, float velocity) {
    int s = choose_string(a, note);
    if (s < 0) return;                       /* outside every string's range */
    hatchet_string_t *st = &a->s[s];

    int alt = a->value[param_index("altpick")] >= 0.5f;
    if (st->z_pick_up) *st->z_pick_up = (alt && a->next_up) ? 1.0f : 0.0f;
    a->next_up = alt ? !a->next_up : 0;

    /* Faust edge-detects Trigger, so a string that is already ringing needs
     * the zone dropped to 0 for one frame before the new velocity goes in.
     * render_block does that: it costs a sample of delay on the pick, not a
     * sample of audio. */
    for (int i = 0; i < HATCHET_RND; i++)
        if (st->z_rnd[i]) *st->z_rnd[i] = (FAUSTFLOAT)rnd_bipolar(a);
    /* `asleep` is left for render_block to clear: waking is where the
     * smoothers are snapped, and clearing it here skipped that for exactly the
     * case it exists for — the first pick came out up to 7 dB low while the
     * pitch glided in from wherever the string had last been. */
    st->quiet = 0;
    if (st->z_trigger) *st->z_trigger = 0.0f;
    st->pending = velocity;
    if (st->z_gate) *st->z_gate = 1.0f;
    if (st->z_gain) *st->z_gain = (FAUSTFLOAT)velocity;
    if (st->z_key)  *st->z_key  = (FAUSTFLOAT)note;
    st->note = note;
    st->sustained = 0;
    st->age = ++a->counter;
}

static void note_off(hatchet_t *a, int note) {
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        if (a->s[s].note != note) continue;
        if (a->sustain_pedal) a->s[s].sustained = 1;
        else string_release(&a->s[s]);
    }
}

static void all_notes_off(hatchet_t *a) {
    for (int s = 0; s < HATCHET_STRINGS; s++) string_release(&a->s[s]);
    a->sustain_pedal = 0;
}

/* ======================================================================== *
 *  UI hierarchy / chain params / state
 * ======================================================================== */
static const char *kUiHierarchy =
"{\"modes\":null,\"levels\":{"
 "\"root\":{\"label\":\"HATCHET\","
   "\"knobs\":[\"pickup\",\"tone\",\"bright\",\"loose\",\"pickpos\",\"sustain\",\"ring\",\"gain\"],"
   "\"params\":["
     "\"pickup\",\"tone\",\"bright\",\"loose\",\"pickpos\",\"sustain\",\"ring\",\"gain\","
     "{\"level\":\"picking\",\"label\":\"Picking\"},"
     "{\"level\":\"midi\",\"label\":\"MIDI\"}"
   "]},"
 "\"picking\":{\"name\":\"Picking\",\"knobs\":[\"strike\",\"mute\",\"altpick\",\"depth\"],"
   "\"params\":[\"strike\",\"mute\",\"altpick\",\"depth\"]},"
 "\"midi\":{\"name\":\"MIDI\",\"knobs\":[\"pw_range\",\"sens\"],"
   "\"params\":[\"pw_range\",\"sens\"]}"
"}}";

static int build_chain_params(char *buf, int len) {
    int n = 0;
    n += snprintf(buf + n, len - n, "[");
    for (int i = 0; i < HATCHET_PARAM_COUNT && n < len - 384; i++) {
        const param_def_t *p = &PARAMS[i];
        if (i) n += snprintf(buf + n, len - n, ",");
        if (p->kind == K_PICKUP) {
            n += snprintf(buf + n, len - n,
                "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", p->key, p->name);
            for (int o = 0; o < HATCHET_PICKUPS; o++)
                n += snprintf(buf + n, len - n, "%s\"%s\"", o ? "," : "", kPickupOpts[o]);
            n += snprintf(buf + n, len - n, "],\"default\":\"%s\"}", kPickupOpts[(int)p->def]);
            continue;
        }
        if (p->kind == K_TOGGLE) {
            n += snprintf(buf + n, len - n,
                "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[\"Off\",\"On\"],\"default\":\"%s\"}",
                p->key, p->name, p->def >= 0.5f ? "On" : "Off");
            continue;
        }
        /* `max` is declared on percent params deliberately: without it the
         * shared formatter assumes 0..1 and renders 50 as 5000%. */
        n += snprintf(buf + n, len - n,
            "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d",
            p->key, p->name, (int)p->min, (int)p->max, (int)p->def);
        if (p->unit) n += snprintf(buf + n, len - n, ",\"unit\":\"%s\"", p->unit);
        n += snprintf(buf + n, len - n, "}");
    }
    n += snprintf(buf + n, len - n, "]");
    return n;
}

static int json_get_number(const char *json, const char *key, float *out) {
    char search[64];
    snprintf(search, sizeof(search), "\"%s\":", key);
    const char *pos = strstr(json, search);
    if (!pos) return -1;
    pos += strlen(search);
    while (*pos == ' ') pos++;
    *out = (float)atof(pos);
    return 0;
}

static int build_state(hatchet_t *a, char *buf, int buf_len) {
    int n = snprintf(buf, buf_len, "{\"octave_transpose\":%d", a->octave_transpose);
    for (int i = 0; i < HATCHET_PARAM_COUNT && n < buf_len - 64; i++)
        n += snprintf(buf + n, buf_len - n, ",\"%s\":%.4f", PARAMS[i].key, a->value[i]);
    n += snprintf(buf + n, buf_len - n, "}");
    return n;
}

static void restore_state(hatchet_t *a, const char *json) {
    float f;
    if (json_get_number(json, "octave_transpose", &f) == 0) a->octave_transpose = (int)f;
    for (int i = 0; i < HATCHET_PARAM_COUNT; i++)
        if (json_get_number(json, PARAMS[i].key, &f) == 0) set_value(a, i, f);
}

/* ======================================================================== *
 *  v2 entry points
 * ======================================================================== */
static void *v2_create_instance(const char *module_dir, const char *json_defaults) {
    hatchet_t *a = new (std::nothrow) hatchet_t();
    if (!a) return NULL;
    a->counter = 0;
    a->sustain_pedal = 0;
    a->next_up = 0;
    a->idle_frames = 0;
    a->octave_transpose = 0;
    a->rng = 0x9E3779B9u;
    a->no_sleep = 0;
    a->module_dir[0] = '\0';
    if (module_dir) strncpy(a->module_dir, module_dir, sizeof(a->module_dir) - 1);

    int sr = (g_host && g_host->sample_rate > 0) ? g_host->sample_rate : MOVE_SAMPLE_RATE;
    DSP_Guitar::classInit(sr);
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        hatchet_string_t *st = &a->s[s];
        st->dsp.init(sr);
        st->dsp.buildUserInterface(&st->zones);
        for (int i = 0; i < HATCHET_PARAM_COUNT; i++)
            st->zone[i] = PARAMS[i].zone ? st->zones.find(PARAMS[i].zone) : nullptr;
        st->z_gate       = st->zones.find("gate");
        st->z_gain       = st->zones.find("gain");
        st->z_key        = st->zones.find("key");
        st->z_trigger    = st->zones.find("Trigger");
        st->z_pick_up    = st->zones.find("Pick_Up");
        st->z_pitchwheel = st->zones.find("PitchWheel");
        st->z_wake       = st->zones.find("WakeUp");
        st->note = -1;
        st->age = 0;
        st->sustained = 0;
        st->pending = -1.0f;
        st->asleep = 1;                  /* nothing has been played on it yet */
        st->quiet = 0;
        for (int i = 0; i < HATCHET_RND; i++) {
            char label[16]; snprintf(label, sizeof(label), "Rnd_%d", i);
            st->z_rnd[i] = st->zones.find(label);
        }
        memset(st->prev, 0, sizeof(st->prev));

        /* Fixed for the life of the string. WakeUp stays pinned on: the host
         * renders continuously, so there is no idle state to come back from. */
        FAUSTFLOAT *z;
        if ((z = st->zones.find("String_Open")))        *z = (FAUSTFLOAT)kOpen[s];
        if ((z = st->zones.find("WakeUp")))             *z = 1.0f;
        if ((z = st->zones.find("Articulation_Frets"))) *z = 1.0f;
        if ((z = st->zones.find("Bass_Thump")))         *z = 15.0f;
    }

    for (int i = 0; i < HATCHET_PARAM_COUNT; i++) set_value(a, i, PARAMS[i].def);
    if (json_defaults) restore_state(a, json_defaults);

    /* Run every string for a moment before it is ever heard. A string starts
     * asleep, and its smoothers and envelope followers start at zero rather
     * than settled: the first note on a never-run string came out up to 9 dB
     * louder than the same note on one that had been running. */
    {
        float zero[MOVE_FRAMES_PER_BLOCK] = {0}, o1[MOVE_FRAMES_PER_BLOCK], o2[MOVE_FRAMES_PER_BLOCK];
        for (int s = 0; s < HATCHET_STRINGS; s++)
            for (int b = 0; b < HATCHET_WARMUP_BLOCKS; b++) {
                FAUSTFLOAT *in[1] = {zero}, *out[2] = {o1, o2};
                a->s[s].dsp.compute(MOVE_FRAMES_PER_BLOCK, in, out);
            }
    }
    return a;
}

static void v2_destroy_instance(void *instance) {
    hatchet_t *a = (hatchet_t *)instance;
    if (a) delete a;
}

static void v2_on_midi(void *instance, const uint8_t *msg, int len, int source) {
    hatchet_t *a = (hatchet_t *)instance;
    if (!a || len < 2) return;
    (void)source;
    uint8_t status = msg[0] & 0xF0, d1 = msg[1], d2 = (len > 2) ? msg[2] : 0;

    switch (status) {
        case 0x90:
        case 0x80: {
            int note = (int)d1 + a->octave_transpose * 12;
            if (note < 0 || note > 127) return;
            if (status == 0x90 && d2 > 0) {
                /* Vel Sens blends a fixed 100 with the played velocity. */
                float sens = a->value[param_index("sens")] / 100.0f;
                float vel = (100.0f + ((float)d2 - 100.0f) * sens) / 127.0f;
                note_on(a, note, clampf(vel, 0.02f, 1.0f));
            } else {
                note_off(a, note);
            }
            break;
        }
        case 0xE0: {
            float bend = ((float)(((int)d2 << 7) | (int)d1) - 8192.0f) / 8192.0f;
            for (int s = 0; s < HATCHET_STRINGS; s++)
                if (a->s[s].z_pitchwheel) *a->s[s].z_pitchwheel = (FAUSTFLOAT)bend;
            break;
        }
        case 0xB0:
            if (d1 == 64) {
                a->sustain_pedal = (d2 >= 64);
                if (!a->sustain_pedal)
                    for (int s = 0; s < HATCHET_STRINGS; s++)
                        if (a->s[s].sustained) string_release(&a->s[s]);
            } else if (d1 == 123 || d1 == 120) {
                all_notes_off(a);
            }
            break;
        default: break;
    }
}

static void v2_set_param(void *instance, const char *key, const char *val) {
    hatchet_t *a = (hatchet_t *)instance;
    if (!a || !key || !val) return;

    if (strcmp(key, "all_notes_off") == 0) { all_notes_off(a); return; }
    if (strcmp(key, "octave_transpose") == 0) { a->octave_transpose = atoi(val); return; }
    if (strcmp(key, "state") == 0) { restore_state(a, val); return; }
    if (strcmp(key, "_no_sleep") == 0) { a->no_sleep = atoi(val); return; }   /* tests only */

    const param_def_t *p = find_param(key);
    if (!p) return;
    int i = (int)(p - PARAMS);
    if (p->kind == K_PICKUP) {
        for (int o = 0; o < HATCHET_PICKUPS; o++)
            if (strcmp(val, kPickupOpts[o]) == 0) { set_value(a, i, (float)o); return; }
        set_value(a, i, (float)atoi(val));
        return;
    }
    if (p->kind == K_TOGGLE) {
        /* The shadow UI sends an enum as its index; accept "On"/"Off" too. */
        float on = (strcmp(val, "On") == 0 || strcmp(val, "on") == 0 || atoi(val) != 0) ? 1.0f : 0.0f;
        set_value(a, i, on);
        return;
    }
    set_value(a, i, (float)atof(val));
}

static int v2_get_param(void *instance, const char *key, char *buf, int buf_len) {
    hatchet_t *a = (hatchet_t *)instance;
    if (!a || !key || !buf || buf_len <= 0) return -1;

    if (strcmp(key, "ui_hierarchy") == 0) return snprintf(buf, buf_len, "%s", kUiHierarchy);
    if (strcmp(key, "chain_params") == 0) return build_chain_params(buf, buf_len);
    if (strcmp(key, "name") == 0) return snprintf(buf, buf_len, "HATCHET");
    if (strcmp(key, "state") == 0) return build_state(a, buf, buf_len);
    if (strcmp(key, "octave_transpose") == 0) return snprintf(buf, buf_len, "%d", a->octave_transpose);
    /* Strings currently fretted, out of six. */
    if (strcmp(key, "polyphony") == 0) return snprintf(buf, buf_len, "%d", held_count(a));

    const param_def_t *p = find_param(key);
    if (!p) return -1;   /* NEGATIVE for an unknown key: 0 would claim the value is "" */
    int i = (int)(p - PARAMS);
    if (p->kind == K_TOGGLE) return snprintf(buf, buf_len, "%d", a->value[i] >= 0.5f ? 1 : 0);
    if (p->kind == K_PICKUP) return snprintf(buf, buf_len, "%d", (int)a->value[i]);
    return snprintf(buf, buf_len, "%.3f", a->value[i]);
}

static int v2_get_error(void *instance, char *buf, int buf_len) {
    (void)instance;
    if (buf && buf_len > 0) buf[0] = '\0';
    return 0;
}

/* A ringing waveguide decays into denormals, which cost many times a normal
 * multiply on ARM. Flush them to zero for the duration of the render. */
#if defined(__aarch64__)
static inline uint64_t fpcr_get(void) { uint64_t v; __asm__ __volatile__("mrs %0, fpcr" : "=r"(v)); return v; }
static inline void fpcr_set(uint64_t v) { __asm__ __volatile__("msr fpcr, %0" : : "r"(v)); }
#define DENORMALS_OFF() uint64_t fpcr_saved = fpcr_get(); fpcr_set(fpcr_saved | (1ull << 24))
#define DENORMALS_RESTORE() fpcr_set(fpcr_saved)
#else
#define DENORMALS_OFF()
#define DENORMALS_RESTORE()
#endif

static void v2_render_block(void *instance, int16_t *out_lr, int frames) {
    hatchet_t *a = (hatchet_t *)instance;
    if (!a || !out_lr || frames <= 0) return;
    DENORMALS_OFF();

    int sr = (g_host && g_host->sample_rate > 0) ? g_host->sample_rate : MOVE_SAMPLE_RATE;
    if (held_count(a) > 0) {
        a->idle_frames = 0;
    } else {
        if (a->idle_frames < sr * 4) a->idle_frames += frames;
        if (a->idle_frames >= sr * HATCHET_ALTPICK_RESET_MS / 1000) a->next_up = 0;
    }

    const float couple = HATCHET_COUPLE * a->value[param_index("loose")] / 100.0f;
    const float gain = powf(10.0f, a->value[param_index("gain")] / 20.0f) * HATCHET_OUT_TRIM;
    /* With Ring at 0 a free string is damped hard and cannot answer the other
     * strings, so it may sleep whatever they are doing. With Ring up it can
     * ring in sympathy, and only sleeps once they have gone quiet too. */
    const int ring_up = a->value[param_index("ring")] > 0.0f;

    float mix[MOVE_FRAMES_PER_BLOCK], tmp[MOVE_FRAMES_PER_BLOCK], junk[MOVE_FRAMES_PER_BLOCK];
    float cin[MOVE_FRAMES_PER_BLOCK], prevsum[MOVE_FRAMES_PER_BLOCK];
    memset(junk, 0, sizeof(junk));
    int done = 0;
    while (done < frames) {
        int n = frames - done;
        if (n > MOVE_FRAMES_PER_BLOCK) n = MOVE_FRAMES_PER_BLOCK;

        memset(mix, 0, sizeof(float) * n);
        memset(prevsum, 0, sizeof(float) * n);
        for (int s = 0; s < HATCHET_STRINGS; s++)
            for (int i = 0; i < n; i++) prevsum[i] += a->s[s].prev[i];

        for (int s = 0; s < HATCHET_STRINGS; s++) {
            hatchet_string_t *st = &a->s[s];
            /* every OTHER string's last block, fed in at this one's pick point */
            float drive = 0.0f;
            for (int i = 0; i < n; i++) {
                cin[i] = couple * (prevsum[i] - st->prev[i]);
                float d = fabsf(cin[i]); if (d > drive) drive = d;
            }
            if (st->asleep && !a->no_sleep) {
                if (st->note < 0 && !(ring_up && drive > HATCHET_SLEEP_LEVEL)) {
                    memset(st->prev, 0, sizeof(st->prev));
                    continue;
                }
                st->asleep = 0; st->quiet = 0;
                /* Its smoothed parameters stopped where they were when it went
                 * to sleep. A rising edge on WakeUp snaps them to their
                 * targets — upstream's own mechanism for exactly this — so the
                 * note does not start by gliding in from a stale pitch.
                 *
                 * A few frames are burned to make the edge, silent by
                 * definition — and a RANDOM few, because the pick's click is a
                 * free-running noise source that stopped with the string. Woken
                 * at the same point every time, every first pick on a rested
                 * string would be the identical click. */
                if (st->z_wake) {
                    int burn = 1 + (int)((rnd_bipolar(a) + 1.0f) * 31.0f);      /* 1..63 */
                    FAUSTFLOAT *in[1] = {junk}, *out[2] = {tmp, junk};
                    *st->z_wake = 0.0f;
                    st->dsp.compute(burn < n ? burn : n, in, out);
                    *st->z_wake = 1.0f;
                }
            }

            int head = 0;
            if (st->pending >= 0.0f) {       /* one frame with Trigger at 0 forces the edge */
                FAUSTFLOAT *in[1] = {cin}, *out[2] = {tmp, junk};
                st->dsp.compute(1, in, out);
                head = 1;
                if (st->z_trigger) *st->z_trigger = (FAUSTFLOAT)st->pending;
                st->pending = -1.0f;
            }
            if (n > head) {
                FAUSTFLOAT *in[1] = {cin + head}, *out[2] = {tmp + head, junk};
                st->dsp.compute(n - head, in, out);
            }
            float peak = 0.0f;
            for (int i = 0; i < n; i++) {
                mix[i] += tmp[i]; st->prev[i] = tmp[i];
                float v = fabsf(tmp[i]); if (v > peak) peak = v;
            }
            for (int i = n; i < MOVE_FRAMES_PER_BLOCK; i++) st->prev[i] = 0.0f;
            if (st->note < 0 && peak < HATCHET_SLEEP_LEVEL && !(ring_up && drive > HATCHET_SLEEP_LEVEL)) {
                if (++st->quiet >= HATCHET_SLEEP_BLOCKS) st->asleep = 1;
            } else {
                st->quiet = 0;
            }
        }

        for (int i = 0; i < n; i++) {
            /* Hard clip at full scale: wrapping an int16 turns an overshoot into a click. */
            float v = clampf(mix[i] * gain, -1.0f, 1.0f);
            int16_t q = (int16_t)lrintf(v * 32767.0f);
            out_lr[(done + i) * 2]     = q;
            out_lr[(done + i) * 2 + 1] = q;
        }
        done += n;
    }
    DENORMALS_RESTORE();
}

static plugin_api_v2_t g_plugin_api_v2 = {
    MOVE_PLUGIN_API_VERSION_2,
    v2_create_instance,
    v2_destroy_instance,
    v2_on_midi,
    v2_set_param,
    v2_get_param,
    v2_get_error,
    v2_render_block,
};

extern "C" plugin_api_v2_t *move_plugin_init_v2(const host_api_v1_t *host) {
    g_host = host;
    return &g_plugin_api_v2;
}
