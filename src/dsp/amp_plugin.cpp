/*
 * HATCHET AMP — a lightweight guitar amp and speaker cabinet for Schwung /
 * Move. An audio_fx, built to sit behind HATCHET (but any guitar works).
 *
 * The amp is src/dsp/faust/amp_common.lib, compiled to C++ by
 * scripts/gen_dsp.sh and committed under generated/ — never hand-edited:
 *   pre   the gain stages, run here at TWICE the sample rate between two
 *         half-band filters, so the clipping aliases less;
 *   post  tone stack, power amp and cabinet, at the normal rate.
 * Then Width (width.h): a mono amp made stereo by Disperse, lifted from
 * Stereoid. At 0 the output is mono, as a single miked cabinet is.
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
#include "generated/dsp_amp_pre.hpp"
#include "generated/dsp_amp_post.hpp"
/* The host headers are C11; its layout checks are static_assert in C++. */
#define _Static_assert static_assert
#include "audio_fx_api_v2.h"
#undef _Static_assert
#include "width.h"

#define AMP_SR     44100
#define AMP_BLOCK  128

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
static const char *kVoiceOpts[] = {"Clean", "Crunch", "Lead", "Metal Rhythm", "Metal Lead"};
static const char *kCabOpts[]   = {"1x12 Open", "2x12 Alnico", "4x12 Closed", "None"};
#define N_VOICES 5

/* Each voice's output trim, so that switching voice at the same Gain is a
 * change of character, not of loudness: measured with tests/amp_test's
 * plucked chord at Gain 50, the 4x12, flat EQ, to about -18 dBFS RMS. */
static const float kVoiceTrimDb[N_VOICES] = {-2.2f, -10.3f, -8.6f, -11.3f, -11.8f};

enum Kind { K_ENUM, K_NUM };
typedef struct {
    const char *key, *name, *zone;    /* zone: the Faust slider, or NULL (the wrapper's) */
    Kind kind; float min, max, def; const char *unit;
} param_def_t;

static const param_def_t PARAMS[] = {
    {"voice",    "Voice",    "Voice",    K_ENUM,   0,   4,   1, NULL},
    {"gain",     "Gain",     "Gain",     K_NUM,    0, 100,  50, "%"},
    {"bass",     "Bass",     "Bass",     K_NUM,    0, 100,  50, "%"},
    {"mid",      "Mid",      "Mid",      K_NUM,    0, 100,  50, "%"},
    {"treble",   "Treble",   "Treble",   K_NUM,    0, 100,  50, "%"},
    {"presence", "Presence", "Presence", K_NUM,    0, 100,  50, "%"},
    {"cab",      "Cab",      "Cab",      K_ENUM,   0,   3,   2, NULL},
    {"level",    "Level",    NULL,       K_NUM,  -24,  12,   0, "dB"},
    {"width",    "Width",    NULL,       K_NUM,    0, 100,   0, "%"},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static int enum_opts(const char *key, const char *const **opts) {
    if (!strcmp(key, "voice")) { *opts = kVoiceOpts; return N_VOICES; }
    if (!strcmp(key, "cab"))   { *opts = kCabOpts;   return 4; }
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
typedef struct {
    DSP_AmpPre  pre;
    DSP_AmpPost post;
    ZoneMap     zpre, zpost;
    float       value[N_PARAMS];
    halfband_t  up, down;
    width_t     width;
    float       out_g;                /* the output gain, approached across a block */
    int         quiet;                /* blocks of silence in and out: stop computing */
} amp_t;

#define AMP_SLEEP_BLOCKS 172          /* ~0.5 s: past every tail the cabinet and filters have */

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void set_value(amp_t *a, int i, float v) {
    const param_def_t *p = &PARAMS[i];
    v = clampf(v, p->min, p->max);
    if (p->kind == K_ENUM) v = floorf(v + 0.5f);
    a->value[i] = v;
    if (!p->zone) return;
    for (ZoneMap *z : {&a->zpre, &a->zpost}) { FAUSTFLOAT *q = z->find(p->zone); if (q) *q = (FAUSTFLOAT)v; }
    a->quiet = 0;                     /* a change is worth hearing out */
}
static float val(const amp_t *a, const char *key) { return a->value[pidx(key)]; }

static float target_gain(const amp_t *a) {
    return powf(10.0f, (val(a, "level") + kVoiceTrimDb[(int)val(a, "voice")]) / 20.0f);
}

static void *amp_create(const char *dir, const char *cfg) {
    (void)dir; (void)cfg;
    amp_t *a = new (std::nothrow) amp_t();
    if (!a) return NULL;
    DSP_AmpPre::classInit(2 * AMP_SR);
    DSP_AmpPost::classInit(AMP_SR);
    a->pre.init(2 * AMP_SR);  a->pre.buildUserInterface(&a->zpre);
    a->post.init(AMP_SR);     a->post.buildUserInterface(&a->zpost);
    hb_init(&a->up); hb_init(&a->down);
    width_init(&a->width);
    for (int i = 0; i < N_PARAMS; i++) set_value(a, i, PARAMS[i].def);
    a->out_g = target_gain(a);
    /* Run the amp on silence before it is heard. Its anti-aliased clippers
     * start from a zero history, which is not where silence settles (each
     * stage is biased off centre): a fresh amp put out a click. */
    {
        float z[2 * AMP_BLOCK] = {0}, o[2 * AMP_BLOCK];
        for (int b = 0; b < 64; b++) {
            FAUSTFLOAT *ci[1] = {z}, *co[1] = {o};
            a->pre.compute(2 * AMP_BLOCK, ci, co);
            a->post.compute(AMP_BLOCK, ci, co);
        }
    }
    a->quiet = 0;
    return a;
}
static void amp_destroy(void *inst) { delete (amp_t *)inst; }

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

static void amp_process(void *inst, int16_t *audio, int frames) {
    amp_t *a = (amp_t *)inst;
    if (!a || !audio || frames <= 0) return;
    DENORMALS_OFF();
    float x[AMP_BLOCK], os[2 * AMP_BLOCK], y[AMP_BLOCK], lr[2 * AMP_BLOCK];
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

        for (int i = 0; i < n; i++) { os[2 * i] = hb_run(&a->up, 2.0f * x[i]); os[2 * i + 1] = hb_run(&a->up, 0.0f); }
        { FAUSTFLOAT *ci[1] = {os}, *co[1] = {os}; a->pre.compute(2 * n, ci, co); }
        for (int i = 0; i < n; i++) { hb_run(&a->down, os[2 * i]); y[i] = hb_run(&a->down, os[2 * i + 1]); }
        { FAUSTFLOAT *ci[1] = {y}, *co[1] = {y}; a->post.compute(n, ci, co); }

        const float g_to = target_gain(a), g_inc = (g_to - a->out_g) / (float)n;
        float g = a->out_g, peak = 0.0f;
        for (int i = 0; i < n; i++) { y[i] *= g; g += g_inc; float v = fabsf(y[i]); if (v > peak) peak = v; }
        a->out_g = g_to;
        width_process(&a->width, val(a, "width"), y, lr, n);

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
/* One page. The eight knobs are the amp; Width is in the list below them. */
static int build_hierarchy(char *buf, int len) {
    int n = snprintf(buf, len, "{\"modes\":null,\"levels\":{\"root\":{\"label\":\"HATCHET AMP\",\"params\":");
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
    if (!strcmp(key, "name")) return snprintf(buf, len, "HATCHET AMP");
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
