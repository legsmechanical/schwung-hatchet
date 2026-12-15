/*
 * Hatchet AMP — a light guitar amp and speaker cabinet for Schwung / Move. An
 * audio_fx, built to sit behind Hatchet (but any guitar works).
 *
 * The amps are Guitarix's (https://guitarix.org; GPL-2.0-or-later): its
 * triode and 6V6 models (table lookups, src/dsp/gx/valve.h), its tone-stack
 * circuits and its cabinet impulse responses, arranged as five amps in
 * src/dsp/faust/amp_*.dsp. Each is compiled to its own class by
 * scripts/gen_dsp.sh (generated/, never hand-edited), and only the one in
 * use runs — at TWICE the sample rate, between two half-band filters, so the
 * tubes alias less. Then presence, the cabinet (a short impulse response,
 * convolved directly), level, and Width (width.h): a mono amp made stereo by
 * Disperse, lifted from Stereoid. At Width 0 the output is mono, as one miked
 * cabinet is.
 *
 * Everything here runs on the audio callback: no allocation past
 * create_instance, no file I/O, no logging.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <new>

#include "faust_shim.h"
/* Guitarix marks its tables for a real-time memory section; nothing here needs it. */
#define __rt_data
#include "generated/dsp_amp_clean.hpp"
#include "generated/dsp_amp_chime.hpp"
#include "generated/dsp_amp_crunch.hpp"
#include "generated/dsp_amp_lead.hpp"
#include "generated/dsp_amp_metal.hpp"
#include "generated/dsp_amp_heavy.hpp"
#include "gx/cab_irs.h"
/* The host headers are C11; its layout checks are static_assert in C++. */
#define _Static_assert static_assert
#include "audio_fx_api_v2.h"
#undef _Static_assert
#include "width.h"
#include "room.h"

#define AMP_SR     44100
#define AMP_BLOCK  128

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
/* Five amps for the genres Hatchet PLAYER plays:
 *   Clean   a Twin             soul, new wave, clean indie and goth
 *   Chime   an AC30 top boost  jangle, post-punk, new wave
 *   Crunch  a JCM800           punk, hard rock, classic metal rhythm
 *   Lead    a Soldano SLO      hard rock and metal leads
 *   Metal   a boosted modern high-gain amp   NWOBHM chugs to speed metal
 *   Heavy   a chug machine: tight boost, more gain, scooped, a big low thump */
static const char *kVoiceOpts[] = {"Clean", "Chime", "Crunch", "Lead", "Metal", "Heavy"};
#define N_VOICES 6
/* Cab "Matched" is the voice's own: Twin, AC30, 4x12, Mesa, High Gain, Mesa. */
static const char *kCabOpts[] = {"Matched", "Twin 2x12", "AC30 2x12", "4x12", "Mesa 4x12", "High Gain 4x12", "1x12", "None"};
#define N_CABS 8
#define CAB_NONE 7
static const int kMatchedCab[N_VOICES] = {0, 1, 2, 3, 4, 3};      /* index into kCabIRs */

/* Each voice's output trim, so that switching voice at the same Gain is a
 * change of character, not of loudness: measured with tests/amp_test's
 * plucked chord at Gain 50, its matched cabinet, flat EQ, to about -18 dBFS
 * RMS (scripts/test.sh calibrate). */
static const float kVoiceTrimDb[N_VOICES] = {20.1f, -5.7f, -14.0f, -6.1f, 0.2f, -5.3f};

enum Kind { K_ENUM, K_NUM };
typedef struct {
    const char *key, *name, *zone;    /* zone: the Faust slider, or NULL (the wrapper's) */
    Kind kind; float min, max, def; const char *unit;
} param_def_t;

static const param_def_t PARAMS[] = {
    {"voice",    "Voice",    NULL,                    K_ENUM,   0,   5,   2, NULL},
    {"gain",     "Gain",     "Gain",                  K_NUM,    0, 100,  50, "%"},
    {"bass",     "Bass",     ".amp.tonestack.Bass",   K_NUM,    0, 100,  50, "%"},
    {"mid",      "Mid",      ".amp.tonestack.Middle", K_NUM,    0, 100,  50, "%"},
    {"treble",   "Treble",   ".amp.tonestack.Treble", K_NUM,    0, 100,  50, "%"},
    {"presence", "Presence", NULL,                    K_NUM,    0, 100,  50, "%"},
    {"cab",      "Cab",      NULL,                    K_ENUM,   0,   7,   0, NULL},
    {"level",    "Level",    NULL,       K_NUM,  -24,  12,   0, "dB"},
    {"width",    "Width",    NULL,       K_NUM,    0, 100,   0, "%"},
    /* Appended, so older state blobs keep their order: the room the cabinet
     * is played in (room.h). 0 is out of the circuit. */
    {"room",     "Room",     NULL,       K_NUM,    0, 100,   0, "%"},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static int enum_opts(const char *key, const char *const **opts) {
    if (!strcmp(key, "voice")) { *opts = kVoiceOpts; return N_VOICES; }
    if (!strcmp(key, "cab"))   { *opts = kCabOpts;   return N_CABS; }
    *opts = NULL; return 0;
}
static int pidx(const char *key) {
    for (int i = 0; i < N_PARAMS; i++) if (!strcmp(PARAMS[i].key, key)) return i;
    return -1;
}

/* ======================================================================== *
 *  2x oversampling: one windowed-sinc half-band FIR each way
 * ======================================================================== */
#define HB 47                        /* taps; those an EVEN distance from the centre are zero */
typedef struct {
    float h[HB];
    float z[2 * HB]; int p;          /* doubled ring: a contiguous window, no wrap */
} halfband_t;

static void hb_init(halfband_t *f) {
    for (int i = 0; i < HB; i++) {
        int k = i - HB / 2;
        double s = k ? sin(M_PI * k / 2) / (M_PI * k) : 0.5;
        double w = 0.42 - 0.5 * cos(2 * M_PI * i / (HB - 1)) + 0.08 * cos(4 * M_PI * i / (HB - 1));
        f->h[i] = (float)(s * w);
    }
    memset(f->z, 0, sizeof f->z); f->p = 0;
}
static inline float hb_run(halfband_t *f, float x) {
    f->z[f->p] = f->z[f->p + HB] = x;
    const float *w = &f->z[f->p + 1];        /* oldest .. newest */
    float a = f->h[HB / 2] * w[HB / 2];
    for (int i = 0; i < HB; i += 2) a += f->h[i] * w[HB - 1 - i];   /* k = i - 23 odd */
    if (++f->p == HB) f->p = 0;
    return a;
}

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
/* The five amps, behind one interface. */
static dsp *new_voice(int v) {
    switch (v) {
        case 0: return new (std::nothrow) DSP_Amp_clean();
        case 1: return new (std::nothrow) DSP_Amp_chime();
        case 2: return new (std::nothrow) DSP_Amp_crunch();
        case 3: return new (std::nothrow) DSP_Amp_lead();
        case 4: return new (std::nothrow) DSP_Amp_metal();
        default: return new (std::nothrow) DSP_Amp_heavy();
    }
}

#define CAB_MAX   1024                /* taps; the longest IR is 919 */
#define FADE      352                 /* a voice change crossfades over 8 ms */

typedef struct {
    dsp        *amp[N_VOICES];
    ZoneMap     zones[N_VOICES];
    float       value[N_PARAMS];
    halfband_t  up, down[N_VOICES];
    int         cur, prev, fade;      /* the amp playing, the one fading out, frames left */
    float       pres_b[3], pres_a[2], pres_z[2], pres_set;    /* presence: a high shelf */
    int         cab;                  /* index into kCabIRs, or -1 for none */
    float       cab_rev[CAB_MAX];     /* the IR, reversed: a forward dot product */
    int         cab_len;
    float       cab_hist[2 * CAB_MAX]; int cab_pos;   /* doubled ring: a contiguous window */
    width_t     width;
    room_t      room;
    float       out_g;                /* the output gain, approached across a block */
    int         quiet;                /* blocks of silence in and out: stop computing */
    int         live;                 /* has played audio: a voice change crossfades */
} amp_t;

#define AMP_SLEEP_BLOCKS 172          /* ~0.5 s: past every tail the cabinet and filters have */

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float val(const amp_t *a, const char *key);

static void choose_cab(amp_t *a) {
    int c = (int)val(a, "cab");
    int ir = c == CAB_NONE ? -1 : (c == 0 ? kMatchedCab[(int)val(a, "voice")] : c - 1);
    if (ir == a->cab) return;
    a->cab = ir;
    a->cab_len = ir < 0 ? 0 : kCabIRs[ir].len;
    for (int k = 0; k < a->cab_len; k++) a->cab_rev[k] = kCabIRs[ir].ir[a->cab_len - 1 - k];
    memset(a->cab_hist, 0, sizeof a->cab_hist); a->cab_pos = 0;
}

/* Presence: the power amp's top, an RBJ high shelf at 3.2 kHz, -4..+6 dB. */
static void set_presence(amp_t *a, float p01) {
    if (p01 == a->pres_set) return;
    a->pres_set = p01;
    double A = pow(10.0, (p01 * 10.0 - 4.0) / 40.0), w = 2 * M_PI * 3200.0 / AMP_SR;
    double cs = cos(w), al = sin(w) / 2 * sqrt(2.0), sq = 2 * sqrt(A) * al;
    double a0 = (A + 1) - (A - 1) * cs + sq;
    a->pres_b[0] = (float)(A * ((A + 1) + (A - 1) * cs + sq) / a0);
    a->pres_b[1] = (float)(-2 * A * ((A - 1) + (A + 1) * cs) / a0);
    a->pres_b[2] = (float)(A * ((A + 1) + (A - 1) * cs - sq) / a0);
    a->pres_a[0] = (float)(2 * ((A - 1) - (A + 1) * cs) / a0);
    a->pres_a[1] = (float)(((A + 1) - (A - 1) * cs - sq) / a0);
}

static void set_value(amp_t *a, int i, float v) {
    const param_def_t *p = &PARAMS[i];
    v = clampf(v, p->min, p->max);
    if (p->kind == K_ENUM) v = floorf(v + 0.5f);
    a->value[i] = v;
    a->quiet = 0;                     /* a change is worth hearing out */
    if (!strcmp(p->key, "voice") && (int)v != a->cur) {
        /* while playing, the amps crossfade; before anything has played (a
         * state being loaded) there is nothing to fade from */
        a->prev = a->cur; a->cur = (int)v; a->fade = a->live ? FADE : 0;
    }
    if (!strcmp(p->key, "voice") || !strcmp(p->key, "cab")) choose_cab(a);
    if (!strcmp(p->key, "presence")) set_presence(a, v / 100.0f);
    if (!p->zone) return;
    /* every amp gets every setting, so a voice change lands on the knobs as they are */
    float z = v / (strcmp(p->key, "gain") ? 100.0f : 1.0f);
    for (int k = 0; k < N_VOICES; k++) { FAUSTFLOAT *q = a->zones[k].find(p->zone); if (q) *q = (FAUSTFLOAT)z; }
}
static float val(const amp_t *a, const char *key) { return a->value[pidx(key)]; }

static float target_gain(const amp_t *a) {
    return powf(10.0f, (val(a, "level") + kVoiceTrimDb[(int)val(a, "voice")]) / 20.0f);
}

static void amp_destroy(void *inst);

static void *amp_create(const char *dir, const char *cfg) {
    (void)dir; (void)cfg;
    amp_t *a = new (std::nothrow) amp_t();
    if (!a) return NULL;
    memset(a->value, 0, sizeof a->value);
    for (int k = 0; k < N_VOICES; k++) {
        a->amp[k] = new_voice(k);
        if (!a->amp[k]) { amp_destroy(a); return NULL; }
        a->amp[k]->init(2 * AMP_SR);
        a->amp[k]->buildUserInterface(&a->zones[k]);
        hb_init(&a->down[k]);
    }
    hb_init(&a->up);
    width_init(&a->width);
    room_init(&a->room);
    a->cab = -2; a->pres_set = -1.0f;
    a->cur = a->prev = (int)PARAMS[0].def; a->fade = 0;
    for (int i = 0; i < N_PARAMS; i++) set_value(a, i, PARAMS[i].def);
    a->cur = a->prev = (int)val(a, "voice"); a->fade = 0;
    a->out_g = target_gain(a);
    /* Run each amp on silence before it is heard: a tube stage starts from a
     * zero history, which is not where silence settles (each is biased off
     * centre), and a fresh amp put out a thump. */
    {
        float z[2 * AMP_BLOCK] = {0}, o[2 * AMP_BLOCK];
        for (int k = 0; k < N_VOICES; k++)
            for (int b = 0; b < 128; b++) { FAUSTFLOAT *ci[1] = {z}, *co[1] = {o}; a->amp[k]->compute(2 * AMP_BLOCK, ci, co); }
    }
    a->quiet = 0;
    return a;
}
static void amp_destroy(void *inst) {
    amp_t *a = (amp_t *)inst;
    if (!a) return;
    for (int k = 0; k < N_VOICES; k++) delete a->amp[k];
    delete a;
}

/* A ringing filter chain decays into denormals, which cost many times a
 * normal multiply on ARM. Flush them to zero for the duration of the block. */
#if defined(__aarch64__)
static inline uint64_t fpcr_get(void) { uint64_t v; __asm__ __volatile__("mrs %0, fpcr" : "=r"(v)); return v; }
static inline void fpcr_set(uint64_t v) { __asm__ __volatile__("msr fpcr, %0" : : "r"(v)); }
#define DENORMALS_OFF() uint64_t fpcr_saved = fpcr_get(); fpcr_set(fpcr_saved | (1ull << 24))
#define DENORMALS_RESTORE() fpcr_set(fpcr_saved)
#else
#define DENORMALS_OFF()
#define DENORMALS_RESTORE()
#endif

/* One amp on n frames: up to 2x, the amp, back down. */
static void run_amp(amp_t *a, int k, halfband_t *up, const float *x, float *y, int n, float *os) {
    for (int i = 0; i < n; i++) { os[2 * i] = hb_run(up, 2.0f * x[i]); os[2 * i + 1] = hb_run(up, 0.0f); }
    FAUSTFLOAT *ci[1] = {os}, *co[1] = {os};
    a->amp[k]->compute(2 * n, ci, co);
    for (int i = 0; i < n; i++) { hb_run(&a->down[k], os[2 * i]); y[i] = hb_run(&a->down[k], os[2 * i + 1]); }
}

static void amp_process(void *inst, int16_t *audio, int frames) {
    amp_t *a = (amp_t *)inst;
    if (!a || !audio || frames <= 0) return;
    DENORMALS_OFF();
    float x[AMP_BLOCK], y[AMP_BLOCK], y2[AMP_BLOCK], lr[2 * AMP_BLOCK];
    float os[2 * AMP_BLOCK];      /* Faust computes in double inside; its I/O is float */
    for (int off = 0; off < frames; off += AMP_BLOCK) {
        const int n = frames - off > AMP_BLOCK ? AMP_BLOCK : frames - off;
        int16_t *blk = audio + 2 * off;
        /* The amp is mono, like a guitar's cable: the two channels are summed. */
        int silent = 1;
        for (int i = 0; i < n; i++) {
            int s = blk[2 * i] + blk[2 * i + 1];
            if (s) silent = 0;
            x[i] = (float)s * (0.5f / 32768.0f);
        }
        if (silent && a->quiet >= AMP_SLEEP_BLOCKS) continue;   /* nothing in, nothing left ringing: the int16 stays 0 */
        a->live = 1;

        if (a->fade > 0) {
            /* A voice change: both amps run, crossfaded, the upsampled input shared. */
            halfband_t up2 = a->up;
            run_amp(a, a->prev, &up2, x, y2, n, os);
            run_amp(a, a->cur, &a->up, x, y, n, os);
            for (int i = 0; i < n; i++) {
                float t = a->fade > 0 ? 1.0f - (float)a->fade / FADE : 1.0f;
                y[i] = y[i] * t + y2[i] * (1.0f - t);
                if (a->fade > 0) a->fade--;
            }
        } else {
            run_amp(a, a->cur, &a->up, x, y, n, os);
        }

        float peak = 0.0f;
        const float g_to = target_gain(a), g_inc = (g_to - a->out_g) / (float)n;
        float g = a->out_g;
        for (int i = 0; i < n; i++) {
            /* presence */
            float v = a->pres_b[0] * y[i] + a->pres_z[0];
            a->pres_z[0] = a->pres_b[1] * y[i] - a->pres_a[0] * v + a->pres_z[1];
            a->pres_z[1] = a->pres_b[2] * y[i] - a->pres_a[1] * v;
            /* the cabinet */
            if (a->cab >= 0) {
                const int L = a->cab_len;
                a->cab_hist[a->cab_pos] = a->cab_hist[a->cab_pos + L] = v;
                const float *w = &a->cab_hist[a->cab_pos + 1];         /* oldest .. newest */
                float acc = 0.0f;
                for (int k = 0; k < L; k++) acc += a->cab_rev[k] * w[k];
                if (++a->cab_pos == L) a->cab_pos = 0;
                v = acc;
            }
            y[i] = v * g; g += g_inc;
            float m = fabsf(y[i]); if (m > peak) peak = m;
        }
        a->out_g = g_to;
        width_process(&a->width, val(a, "width"), y, lr, n);
        room_process(&a->room, val(a, "room"), y, lr, n);
        for (int i = 0; i < 2 * n; i++) { float m = fabsf(lr[i]); if (m > peak) peak = m; }   /* the room's tail counts as sound */

        for (int i = 0; i < 2 * n; i++) {
            /* Hard clip at full scale: wrapping an int16 turns an overshoot into a click. */
            float v = clampf(lr[i], -1.0f, 1.0f);
            blk[i] = (int16_t)lrintf(v * 32767.0f);
        }
        if (silent && peak < 1.0e-5f) { if (a->quiet < AMP_SLEEP_BLOCKS) a->quiet++; }
        else a->quiet = 0;
    }
    DENORMALS_RESTORE();
}

/* ======================================================================== *
 *  Parameters, pages, state
 * ======================================================================== */
static int param_json(char *buf, int len, int i) {
    const param_def_t *d = &PARAMS[i];
    if (d->kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(d->key, &opts);
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int k = 0; k < no && n < len; k++) n += snprintf(buf + n, len - n, "%s\"%s\"", k ? "," : "", opts[k]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":\"%s\"}", opts[(int)d->def]);
        return n;
    }
    /* `max` is declared on percent params deliberately: without it the shared
     * formatter assumes 0..1 and renders 50 as 5000%. */
    return snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d,\"step\":1,\"unit\":\"%s\"}",
                    d->key, d->name, (int)d->min, (int)d->max, (int)d->def, d->unit);
}
static int build_params(char *buf, int len) {
    int n = snprintf(buf, len, "[");
    for (int i = 0; i < N_PARAMS && n < len - 512; i++) { if (i) n += snprintf(buf + n, len - n, ","); n += param_json(buf + n, len - n, i); }
    return n + snprintf(buf + n, len - n, "]");
}
/* One page. The eight knobs are the amp; Width and Room are in the list below them. */
static int build_hierarchy(char *buf, int len) {
    int n = snprintf(buf, len, "{\"modes\":null,\"levels\":{\"root\":{\"label\":\"Hatchet AMP\",\"params\":");
    n += build_params(buf + n, len - n);
    return n + snprintf(buf + n, len - n, ",\"knobs\":[\"voice\",\"gain\",\"bass\",\"mid\",\"treble\",\"presence\",\"cab\",\"level\"]}}}");
}

static void amp_set_param(void *inst, const char *key, const char *v) {
    amp_t *a = (amp_t *)inst;
    if (!a || !key || !v) return;
    if (!strcmp(key, "state")) {
        for (int i = 0; i < N_PARAMS; i++) {
            char s[32]; snprintf(s, sizeof s, "\"%s\":", PARAMS[i].key);
            const char *q = strstr(v, s);
            if (q) set_value(a, i, (float)atof(q + strlen(s)));
        }
        return;
    }
    int i = pidx(key);
    if (i < 0) return;
    if (PARAMS[i].kind == K_ENUM) {          /* the host speaks an enum by name or by index */
        const char *const *opts; int no = enum_opts(key, &opts);
        for (int k = 0; k < no; k++) if (!strcmp(v, opts[k])) { set_value(a, i, (float)k); return; }
    }
    char *end; float f = strtof(v, &end);
    if (end != v) set_value(a, i, f);
}

static int amp_get_param(void *inst, const char *key, char *buf, int len) {
    amp_t *a = (amp_t *)inst;
    if (!a || !key || !buf || len <= 0) return -1;
    if (!strcmp(key, "ui_hierarchy")) return build_hierarchy(buf, len);
    if (!strcmp(key, "chain_params")) return build_params(buf, len);
    if (!strcmp(key, "name")) return snprintf(buf, len, "Hatchet AMP");
    if (!strcmp(key, "state")) {
        int n = snprintf(buf, len, "{");
        for (int i = 0; i < N_PARAMS; i++) n += snprintf(buf + n, len - n, "%s\"%s\":%g", i ? "," : "", PARAMS[i].key, a->value[i]);
        return n + snprintf(buf + n, len - n, "}");
    }
    int i = pidx(key);
    if (i < 0) return -1;              /* NEGATIVE for an unknown key: 0 would claim the value is "" */
    if (PARAMS[i].kind == K_ENUM) { const char *const *opts; enum_opts(key, &opts); return snprintf(buf, len, "%s", opts[(int)a->value[i]]); }
    return snprintf(buf, len, "%g", a->value[i]);
}

/* MIDI: Hatchet PLAYER's presets set the amp with these CCs. Both hosts give
 * an audio effect, through move_audio_fx_on_midi, what a MIDI effect returns
 * when a note arrives — so PLAYER sends them with the first note after a
 * preset loads, before that note sounds. A CC here is the same as turning the
 * knob: it is saved with the set. Numbers Hatchet ignores. */
enum { AMP_CC_PRESENCE = 9, AMP_CC_LEVEL = 12, AMP_CC_CAB = 14, AMP_CC_WIDTH = 15, AMP_CC_ROOM = 16,
       AMP_CC_VOICE = 85, AMP_CC_GAIN = 86, AMP_CC_BASS = 87, AMP_CC_MID = 89, AMP_CC_TREBLE = 90 };

extern "C" void move_audio_fx_on_midi(void *inst, const uint8_t *msg, int len, int source) {
    amp_t *a = (amp_t *)inst;
    (void)source;
    if (!a || len < 3 || (msg[0] & 0xF0) != 0xB0) return;
    const float v = msg[2], pct = v * 100.0f / 127.0f;
    const char *key = NULL; float to = 0.0f;
    switch (msg[1]) {
        case AMP_CC_VOICE:    key = "voice";    to = v; break;
        case AMP_CC_CAB:      key = "cab";      to = v; break;
        case AMP_CC_GAIN:     key = "gain";     to = pct; break;
        case AMP_CC_BASS:     key = "bass";     to = pct; break;
        case AMP_CC_MID:      key = "mid";      to = pct; break;
        case AMP_CC_TREBLE:   key = "treble";   to = pct; break;
        case AMP_CC_PRESENCE: key = "presence"; to = pct; break;
        case AMP_CC_WIDTH:    key = "width";    to = pct; break;
        case AMP_CC_ROOM:     key = "room";     to = pct; break;
        case AMP_CC_LEVEL:    key = "level";    to = -24.0f + v * 36.0f / 127.0f; break;
        default: return;
    }
    set_value(a, pidx(key), floorf(to + 0.5f));
}

static audio_fx_api_v2_t g_api;

extern "C" audio_fx_api_v2_t *move_audio_fx_init_v2(const host_api_v1_t *host) {
    (void)host;
    memset(&g_api, 0, sizeof g_api);
    g_api.api_version      = AUDIO_FX_API_VERSION_2;
    g_api.create_instance  = amp_create;
    g_api.destroy_instance = amp_destroy;
    g_api.process_block    = amp_process;
    g_api.set_param        = amp_set_param;
    g_api.get_param        = amp_get_param;
    g_api.on_midi          = NULL;
    return &g_api;
}
