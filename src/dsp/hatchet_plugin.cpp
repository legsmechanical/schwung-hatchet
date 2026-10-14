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
    double (*get_beat_position)(void);   /* +112; < 0 when no transport runs */
    /* Both the stock host and dAVEBOx's keep a reserved run from +120 that a
     * module must never call into; nothing past get_beat_position is used. */
    void *reserved[8];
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

/* ---- playing techniques, read from how the notes are played --------------
 * Nothing here guesses at intent beyond what the timing says: notes that
 * START TOGETHER are a chord and get strummed; a single line played LEGATO
 * (the next note pressed before the last is let go) is fretted, not picked.
 * Palm muting is not inferred at all — it is the Palm Mute switch. */
#define HATCHET_GROUP_MS    30     /* notes starting this close together are one strum   */
#define HATCHET_STACK        4     /* fingers down on one string, for pull-offs back      */
#define HATCHET_INBOX       16     /* note-ons waiting for the next block                 */
#define HATCHET_HAMMER_MAX   5     /* frets: a legato step this size or less is a hammer  */
#define HATCHET_SLIDE_MAX   12     /* ... up to this, a slide; beyond it, a new pick      */
#define HATCHET_HAND_SPAN    4     /* frets a hand covers without moving                  */

/* ---- control protocol (docs/STYLES.md) -------------------------------------
 * CCs 20-31 (undefined in MIDI) let a sequencer, dAVEBOx automation or the
 * companion module play HATCHET the way a guitarist would. "Next" controls
 * apply to the next note or chord and then reset; the rest are state. */
#define CC_STYLE        20   /* style index                                      */
#define CC_NEXT_STROKE  21   /* 0 auto · 1-63 down · 64-127 up                   */
#define CC_MUTE_DEPTH   22   /* 0 palm mute off · 1-127 on, at that depth        */
#define CC_DEAD         23   /* >= 64 fret-hand mute on                          */
#define CC_NEXT_CHOKE   24   /* value x 2 ms; 0 none                             */
#define CC_STRUM_SPEED  25   /* 0-127 -> Strum Speed 0-100                       */
#define CC_NEXT_RANGE   26   /* 0-42 all · 43-84 low 3 · 85-127 high 4           */
#define CC_NEXT_STRING  27   /* 1-6 low E .. high E; 0 auto                      */
#define CC_NEXT_LEGATO  28   /* >= 64 fret the next note instead of picking it   */
#define CC_VIBRATO      29   /* 0-127 -> Vibrato 0-100                           */
#define CC_STRING_BEND  30   /* 64 = none; bends the last-picked string only     */
#define CC_NEXT_GHOST   31   /* >= 64 the next pick is a dead note               */

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
enum ParamKind {
    K_NUM,      /* numeric, display == zone value, written to every string */
    K_TOGGLE,   /* Off/On enum -> 0.0/1.0 button, written to every string  */
    K_ENUM,     /* a list of options (kEnums); value is the index          */
    K_HOST      /* wrapper-side only: no Faust zone                        */
};

static const char *kPickupOpts[] = {
    "Strat Bridge", "Strat Br+Mid", "Strat Middle", "Strat Mid+Nk", "Strat Neck",
    "HB Bridge", "HB Both", "HB Neck",
    "P90 Bridge", "P90 Both", "P90 Neck",
};
#define HATCHET_PICKUPS ((int)(sizeof(kPickupOpts) / sizeof(kPickupOpts[0])))

static const char *kStrokeOpts[]   = {"Alternate", "Down Only", "Beat 8ths", "Beat 16ths"};
static const char *kStrumRngOpts[] = {"All", "Low 3", "High 4"};
static const char *kUpRngOpts[]    = {"All", "High 3"};
static const char *kVoicingOpts[]  = {"As Played", "Power 5", "Power 8", "Octave", "3rds", "6ths"};
static const char *kKeyOpts[]      = {"Off", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const char *kScaleOpts[]    = {"Major", "Minor", "Dorian", "Mixolydian", "Phrygian", "Harm Minor"};
static const int   kScaleSteps[6][7] = {
    {0, 2, 4, 5, 7, 9, 11}, {0, 2, 3, 5, 7, 8, 10}, {0, 2, 3, 5, 7, 9, 10},
    {0, 2, 4, 5, 7, 9, 10}, {0, 1, 3, 5, 7, 8, 10}, {0, 2, 3, 5, 7, 8, 11}};
static const char *kMuteRuleOpts[] = {"None", "Soft Muted", "Low Muted"};
static const char *kChokeOnOpts[]  = {"All", "Chords", "Upstrokes"};
static const char *kPositionOpts[] = {"Open", "Up Neck"};
static const char *kBendOpts[]     = {"Last String", "All Strings"};

/* ---- Styles: named settings of the hands (docs/STYLES.md) -----------------
 * A style WRITES the hand parameters, like a preset for the player rather than
 * for the guitar, so everything it does is visible and editable afterwards.
 * Every style starts from kStyleBase, so switching style resets what the last
 * one set. "Custom" writes nothing. */
static const char *kStyleBase =
    "ring=0 stroke=0 strum=1 strum_spd=50 strum_rng=0 up_rng=0 roll=0 voicing=0 voicing_hi=0 voice_split=60 lift=0 drones=0 "
    "mute_dep=70 mute_rule=0 accent=100 split=52 ghost=0 ghost_vel=55 choke=0 choke_on=0 "
    "legato=1 handpos=1 position=0 vib=0 vib_rate=5 vib_dly=300";
static const struct { const char *name, *set; } kStyles[] = {
    {"Natural",        ""},
    {"Literal",        "stroke=1 strum=0 legato=0 handpos=0"},
    /* punk */
    {"Punk",           "stroke=1 strum_spd=85 strum_rng=1 voicing=2 voice_split=60 mute_rule=1 accent=96 mute_dep=75 legato=0"},
    {"Hardcore",       "stroke=1 strum_spd=95 strum_rng=1 voicing=2 voice_split=60 mute_rule=1 accent=108 mute_dep=85 legato=0"},
    {"Pop-Punk",       "stroke=3 strum_spd=75 voicing=2 voice_split=60 mute_rule=1 accent=90 mute_dep=60 legato=0"},
    /* post-punk */
    {"Angular",        "stroke=3 strum_rng=2 position=1 voicing=3 voice_split=72 choke=80 choke_on=1 ghost=1 ghost_vel=60 legato=0"},
    {"Atmospheric",    "stroke=2 roll=35 ring=70 position=1 voicing=3 voice_split=76 vib=15 vib_dly=400 drones=1"},
    /* new wave */
    {"New Wave",       "stroke=2 strum_spd=70 strum_rng=2 mute_rule=1 accent=95 mute_dep=55 position=1 lift=1"},
    {"Skank",          "stroke=2 strum_rng=2 up_rng=1 choke=90 position=1 lift=1"},
    {"Nervous",        "stroke=3 strum_spd=80 strum_rng=2 ghost=1 ghost_vel=65 choke=60 choke_on=1 position=1 lift=1"},
    /* goth */
    {"Goth",           "stroke=3 roll=12 ring=80 position=1 vib=10 drones=1"},
    {"Ethereal",       "stroke=2 roll=60 ring=100 position=1 vib=20 vib_dly=500 drones=1"},
    /* indie */
    {"Jangle",         "stroke=3 roll=25 ring=60 strum_spd=55 drones=1"},
    {"Garage",         "stroke=2 strum_spd=75 voicing=1 voice_split=72 mute_rule=1 accent=100 mute_dep=50 legato=0"},
    {"Loud-Quiet",     "stroke=2 strum_spd=70 mute_rule=1 accent=85 mute_dep=90"},
    /* classic metal */
    {"NWOBHM",         "stroke=0 strum_spd=85 strum_rng=1 voicing=1 voice_split=55 mute_rule=2 split=55 accent=100 mute_dep=80 vib=35 vib_rate=6 vib_dly=250 voicing_hi=4"},
    {"Doom",           "stroke=1 strum_spd=60 strum_rng=1 voicing=2 voice_split=57 ring=40 vib=40 vib_dly=300"},
    {"Speed Metal",    "stroke=1 strum_spd=95 strum_rng=1 voicing=2 voice_split=57 mute_rule=2 split=55 accent=95 mute_dep=70 vib=30"},
    /* soul */
    {"Stax",           "stroke=3 strum_rng=2 choke=110 choke_on=1 position=1 vib=12 vib_dly=350 voicing_hi=5 voice_split=60"},
    {"Motown",         "stroke=3 strum_spd=85 strum_rng=2 choke=70 choke_on=1 position=1 lift=1"},
    {"Chicken Scratch","stroke=3 strum_spd=90 strum_rng=2 ghost=1 ghost_vel=75 choke=50 position=1 lift=1"},
    /* hard rock */
    {"Hard Rock",      "stroke=0 strum_spd=70 voicing=2 voice_split=55 ring=35 vib=25 vib_rate=6"},
    {"Arena",          "stroke=2 strum_spd=50 voicing=2 voice_split=55 ring=60 vib=30"},
    {"Shred-lite",     "stroke=0 voicing=2 voice_split=52 position=1 vib=40 vib_rate=7 vib_dly=200"},
    {"Custom",         NULL},
};
#define HATCHET_STYLES ((int)(sizeof(kStyles) / sizeof(kStyles[0])))
static const char *kStyleOpts[HATCHET_STYLES];   /* filled from kStyles at init */

static const struct { const char *key; const char *const *opts; int n; } kEnums[] = {
    {"pickup",    kPickupOpts,   HATCHET_PICKUPS},
    {"style",     kStyleOpts,    HATCHET_STYLES},
    {"stroke",    kStrokeOpts,   4},
    {"strum_rng", kStrumRngOpts, 3},
    {"up_rng",    kUpRngOpts,    2},
    {"voicing",   kVoicingOpts,  6},
    {"voicing_hi",kVoicingOpts,  6},
    {"key",       kKeyOpts,      13},
    {"scale",     kScaleOpts,    6},
    {"mute_rule", kMuteRuleOpts, 3},
    {"choke_on",  kChokeOnOpts,  3},
    {"position",  kPositionOpts, 2},
    {"bend_to",   kBendOpts,     2},
};
static int enum_of(const char *key, const char *const **opts) {
    for (size_t i = 0; i < sizeof(kEnums) / sizeof(kEnums[0]); i++)
        if (strcmp(kEnums[i].key, key) == 0) { *opts = kEnums[i].opts; return kEnums[i].n; }
    *opts = NULL; return 0;
}

typedef struct {
    const char *key;      /* Schwung param key                   */
    const char *name;     /* label shown on the device           */
    const char *zone;     /* Faust label, or NULL for K_HOST     */
    ParamKind   kind;
    float       min, max, def;
    const char *unit;
} param_def_t;

/* Order is the order the state blob is written in, and restore applies it in
 * this order — so `style` comes BEFORE the hand settings it writes, and a
 * setting edited after the style was chosen survives a reload. The UI order is
 * kUiHierarchy's job. */
static const param_def_t PARAMS[] = {
    /* the guitar */
    {"pickup",   "Pickup",      "Pickup_Config",     K_ENUM,     0,  10,   4, NULL},
    {"loose",    "Loose",       "Loose",             K_NUM,      0, 100,  60, "%"},
    {"pickpos",  "Pick Pos",    "Pick_Position",     K_NUM,      0, 100,  40, "%"},
    {"bright",   "Brightness",  "Brightness",        K_NUM,      0, 100,  70, "%"},
    {"tone",     "Tone",        "Tone_Knob",         K_NUM,      0, 100,  85, "%"},
    {"sustain",  "Sustain",     "Sustain",           K_NUM,      0, 100, 100, "%"},
    {"strike",   "Pick Hard",   "StrikeHardness",    K_NUM,      0, 100,  50, "%"},
    {"depth",    "Pick Depth",  "Pick_Depth",        K_NUM,      0, 200, 100, "%"},
    {"gain",     "Volume",      NULL,                K_HOST,   -60,   6,   0, "dB"},
    /* the hands: Style writes everything below it */
    {"style",    "Style",       NULL,                K_ENUM,     0,  25,   0, NULL},
    {"ring",     "Ring",        "Ring",              K_NUM,      0, 100,   0, "%"},
    {"stroke",   "Stroke",      NULL,                K_ENUM,     0,   3,   0, NULL},
    {"strum",    "Strum",       NULL,                K_TOGGLE,   0,   1,   1, NULL},
    {"strum_spd","Strum Speed", NULL,                K_HOST,     0, 100,  50, "%"},
    {"strum_rng","Strum Range", NULL,                K_ENUM,     0,   2,   0, NULL},
    {"up_rng",   "Up Range",    NULL,                K_ENUM,     0,   1,   0, NULL},
    {"roll",     "Roll",        NULL,                K_HOST,     0, 150,   0, "ms"},
    {"voicing",  "Low Voicing", NULL,                K_ENUM,     0,   5,   0, NULL},
    {"voicing_hi","High Voicing",NULL,               K_ENUM,     0,   5,   0, NULL},
    {"voice_split","Voice Split",NULL,               K_HOST,     0, 127,  60, NULL},
    {"lift",     "Lift Chords", NULL,                K_TOGGLE,   0,   1,   0, NULL},
    {"drones",   "Drones",      NULL,                K_TOGGLE,   0,   1,   0, NULL},
    {"mute",     "Palm Mute",   NULL,                K_TOGGLE,   0,   1,   0, NULL},
    {"mute_dep", "Mute Depth",  NULL,                K_HOST,     0, 100,  70, "%"},
    {"mute_rule","Mute Rule",   NULL,                K_ENUM,     0,   2,   0, NULL},
    {"accent",   "Accent Vel",  NULL,                K_HOST,     1, 127, 100, NULL},
    {"split",    "Mute Below",  NULL,                K_HOST,     0, 127,  52, NULL},
    {"dead",     "Dead Notes",  NULL,                K_TOGGLE,   0,   1,   0, NULL},
    {"ghost",    "Ghosts",      NULL,                K_TOGGLE,   0,   1,   0, NULL},
    {"ghost_vel","Ghost Vel",   NULL,                K_HOST,     1, 127,  55, NULL},
    {"choke",    "Choke",       NULL,                K_HOST,     0, 250,   0, "ms"},
    {"choke_on", "Choke On",    NULL,                K_ENUM,     0,   2,   0, NULL},
    {"legato",   "Auto Legato", NULL,                K_TOGGLE,   0,   1,   1, NULL},
    {"handpos",  "Hand Pos",    NULL,                K_TOGGLE,   0,   1,   1, NULL},
    {"position", "Position",    NULL,                K_ENUM,     0,   1,   0, NULL},
    {"vib",      "Vibrato",     NULL,                K_HOST,     0, 100,   0, "%"},
    {"vib_rate", "Vib Rate",    NULL,                K_HOST,     2,   9,   5, "Hz"},
    {"vib_dly",  "Vib Delay",   NULL,                K_HOST,     0, 1000, 300, "ms"},
    /* the song */
    {"key",      "Key",         NULL,                K_ENUM,     0,  12,   0, NULL},
    {"scale",    "Scale",       NULL,                K_ENUM,     0,   5,   0, NULL},
    /* MIDI */
    {"pw_range", "Bend Range",  "Midi_PitchWheel_range", K_NUM,  0,  12,   2, "st"},
    {"sens",     "Vel Sens",    NULL,                K_HOST,     0, 100, 100, "%"},
    {"bend_to",  "Bend",        NULL,                K_ENUM,     0,   1,   0, NULL},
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
    FAUSTFLOAT *z_legato, *z_glide_ms, *z_mute, *z_dead;
    uint64_t    choke_at;    /* frame the fret hand lets go (Choke), 0 = never */
    float       rule_mute;   /* palm mute a style rule put on this note           */
    float       rule_dead;   /* ... or a ghost (fret-hand mute)                    */
    float       ev_mute, ev_dead;
    int         ev_chord;    /* the pick is part of a strum                        */
    int         derived_of;  /* played note this one was ADDED for (voicing, drone), or -1 */
    float       ev_choke_ms; /* a protocol choke for this pick, or -1               */
    int         note;        /* MIDI note sounding on this string, or -1 when free */
    uint32_t    age;         /* note-on counter value when it was last picked      */
    int         sustained;   /* key is up, the pedal is holding it                 */
    float       pending;     /* velocity waiting for a forced trigger edge, or -1  */
    /* A pick scheduled for later in time — a strum spreads one chord's picks
     * over a few milliseconds. Nothing is written to the string until it fires,
     * or a ringing string would change pitch before the pick reached it. */
    int         ev_active;
    uint64_t    ev_at;       /* absolute frame                                     */
    int         ev_note, ev_up, ev_release;
    int         ev_release_pending;   /* the key was already up when the pick fired */
    float       ev_vel;
    int         keys[HATCHET_STACK];   /* notes held down on this string, last = sounding */
    int         nkeys;
    uint64_t    onset;       /* frame its current note was picked                  */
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
    uint64_t now;                         /* frames rendered so far                 */
    int      inbox_note[HATCHET_INBOX];   /* note-ons since the last block          */
    float    inbox_vel[HATCHET_INBOX];
    int      inbox_release[HATCHET_INBOX];
    int      inbox_n;
    int      group_active, group_up, group_count;
    uint64_t group_start;
    int      hand;                        /* lowest fret of the hand's position     */
    float    bend;                        /* pitch wheel, -1..1                     */
    /* protocol: next-event overrides (-1 = none) and state */
    int      nx_stroke, nx_range, nx_string, nx_legato, nx_ghost;
    float    nx_choke_ms;
    int      last_string;                 /* most recently picked string           */
    float    string_bend;                 /* CC 30, in pitch-wheel units           */
    float    vib_phase;
    int      derived[128][6];             /* notes a Voicing or Drones added for a played one */
    int      nderived[128];
    int      lifted[128];                 /* the note Lift Chords moved a played one to, or -1 */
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

static void apply_hand(hatchet_t *a);
static void apply_style(hatchet_t *a, int style);

static void set_value(hatchet_t *a, int i, float display) {
    const param_def_t *p = &PARAMS[i];
    float v = clampf(display, p->min, p->max);
    if (p->kind == K_ENUM) v = floorf(v + 0.5f);
    a->value[i] = v;
    if (!strcmp(p->key, "style")) apply_style(a, (int)v);
    if (!strcmp(p->key, "mute") || !strcmp(p->key, "mute_dep") || !strcmp(p->key, "dead")) apply_hand(a);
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

static int on(const hatchet_t *a, const char *key) { return a->value[param_index(key)] >= 0.5f; }

static float val(const hatchet_t *a, const char *key) { return a->value[param_index(key)]; }

/* Palm mute and dead notes are the hand resting on the strings: the switches
 * apply to every string, ringing or not, the moment they change; a style's
 * rule applies to the note it was decided for. The heavier of the two wins. */
static void apply_hand(hatchet_t *a) {
    float mute = on(a, "mute") ? val(a, "mute_dep") / 100.0f : 0.0f;
    float dead = on(a, "dead") ? 1.0f : 0.0f;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        const hatchet_string_t *st = &a->s[s];
        if (st->z_mute) *st->z_mute = (FAUSTFLOAT)fmaxf(mute, st->rule_mute);
        if (st->z_dead) *st->z_dead = (FAUSTFLOAT)fmaxf(dead, st->rule_dead);
    }
}

static void apply_style(hatchet_t *a, int style) {
    if (style < 0 || style >= HATCHET_STYLES || !kStyles[style].set) return;   /* Custom */
    for (int pass = 0; pass < 2; pass++) {
        const char *s = pass ? kStyles[style].set : kStyleBase;
        while (*s) {
            while (*s == ' ') s++;
            char key[24]; int k = 0;
            while (*s && *s != '=' && k < 23) key[k++] = *s++;
            key[k] = 0;
            if (*s != '=') break;
            float v = (float)atof(++s);
            while (*s && *s != ' ') s++;
            int i = param_index(key);
            if (i >= 0 && strcmp(key, "style") != 0) set_value(a, i, v);
        }
    }
}
static int ms_to_frames(float ms) { return (int)(ms * (float)MOVE_SAMPLE_RATE / 1000.0f); }

/* How far a fret is from where the hand is. Open strings need no hand. */
static int hand_cost(const hatchet_t *a, int fret) {
    int up_neck = val(a, "position") >= 0.5f;      /* "Up Neck": the hand lives at the 5th fret and above */
    int hand = (up_neck && a->hand < 5) ? 5 : a->hand;
    if (fret == 0) return up_neck ? 4 : 1;
    if (fret < hand) return hand - fret;
    if (fret > hand + HATCHET_HAND_SPAN) return fret - (hand + HATCHET_HAND_SPAN);
    return 0;
}

/* Which strings a strum prefers: all, the low three, or the top four. A
 * preference, not a rule — a note no preferred string can play still sounds. */
static int in_range(int range, int s) {
    if (range == 1) return s <= 2;
    if (range == 2) return s >= 2;
    return 1;
}
static int g_range_pref = 0;     /* set around a chord's allocation */
static void move_hand(hatchet_t *a, int fret) {
    if (fret <= 0) return;
    if (fret < a->hand) a->hand = fret;
    else if (fret > a->hand + HATCHET_HAND_SPAN) a->hand = fret - HATCHET_HAND_SPAN;
}

/* The string for a new note, in this order:
 *   1. a string already sounding that exact note (it is re-picked);
 *   2. a free string: with Hand Pos on, the one nearest where the hand already
 *      is, the way a player stays in position; off, the lowest fret (open
 *      position);
 *   3. nothing free: the string that can play it and was picked longest ago. */
static int choose_string(const hatchet_t *a, int note) {
    for (int s = 0; s < HATCHET_STRINGS; s++)
        if (a->s[s].note == note) return s;
    int use_hand = on(a, "handpos");
    int best = -1, best_cost = 1 << 30;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        if (!string_can_play(s, note) || a->s[s].note >= 0) continue;
        int fret = note - kOpen[s];
        if (fret < 0) fret = 0;              /* drop D below the low string's nut */
        int cost = use_hand ? hand_cost(a, fret) * 100 + fret : fret;
        if (!in_range(g_range_pref, s)) cost += 100000;
        if (cost < best_cost) { best_cost = cost; best = s; }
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
    st->ev_active = 0;
    st->note = -1;
    st->nkeys = 0;
    st->sustained = 0;
    st->rule_mute = 0.0f;
    st->rule_dead = 0.0f;
    st->derived_of = -1;
}

/* Book a pick: the string is the note's from now, the sound starts at `at`. */
static void schedule_pick(hatchet_t *a, int s, int note, float vel, int up, uint64_t at) {
    hatchet_string_t *st = &a->s[s];
    st->ev_active = 1; st->ev_at = at; st->ev_note = note; st->ev_vel = vel; st->ev_up = up; st->ev_release = 0;
    /* The style's rules, decided from how THIS note was played. */
    int v127 = (int)(vel * 127.0f + 0.5f);
    int accent = v127 >= (int)val(a, "accent");
    int rule = (int)val(a, "mute_rule");
    int muted = (rule == 1 && !accent) || (rule == 2 && !accent && note < (int)val(a, "split"));
    st->ev_mute = muted ? val(a, "mute_dep") / 100.0f : 0.0f;
    st->ev_dead = ((on(a, "ghost") && v127 < (int)val(a, "ghost_vel")) || a->nx_ghost) ? 1.0f : 0.0f;
    st->ev_choke_ms = a->nx_choke_ms;
    st->ev_chord = 0;
    st->note = note;
    st->derived_of = -1;
    st->keys[0] = note; st->nkeys = 1;
    st->sustained = 0;
    st->quiet = 0;
    st->age = ++a->counter;
    int fret = note - kOpen[s];
    if (on(a, "handpos")) move_hand(a, fret);
}

/* The pick itself, at its frame. Faust edge-detects Trigger, so it is dropped
 * to 0 here and render_block raises it one frame later. */
static void fire_pick(hatchet_t *a, hatchet_string_t *st) {
    for (int i = 0; i < HATCHET_RND; i++)
        if (st->z_rnd[i]) *st->z_rnd[i] = (FAUSTFLOAT)rnd_bipolar(a);
    if (st->z_pick_up)  *st->z_pick_up  = st->ev_up ? 1.0f : 0.0f;
    if (st->z_legato)   *st->z_legato   = 0.0f;
    if (st->z_trigger)  *st->z_trigger  = 0.0f;
    if (st->z_gate)     *st->z_gate     = 1.0f;
    if (st->z_gain)     *st->z_gain     = (FAUSTFLOAT)st->ev_vel;
    if (st->z_key)      *st->z_key      = (FAUSTFLOAT)st->ev_note;
    st->pending = st->ev_vel;
    st->onset = st->ev_at;
    st->rule_mute = st->ev_mute;
    st->rule_dead = st->ev_dead;
    float choke_ms = val(a, "choke");
    int choke_on = (int)val(a, "choke_on");
    int chokes = choke_ms > 0.0f && (choke_on == 0 || (choke_on == 1 && st->ev_chord) || (choke_on == 2 && st->ev_up));
    if (st->ev_choke_ms >= 0.0f) { choke_ms = st->ev_choke_ms; chokes = choke_ms > 0.0f; }
    a->last_string = (int)(st - a->s);
    st->choke_at = chokes ? st->ev_at + (uint64_t)ms_to_frames(choke_ms) : 0;
    st->ev_active = 0;
    st->ev_release_pending = st->ev_release;
    apply_hand(a);
}

/* Fret a new note on a string that is already sounding, without picking it:
 * a hammer-on, pull-off or slide. The string model knocks the string on a
 * re-fret under Legato, and moves the pitch at `ms per fret`. */
static void refret(hatchet_t *a, int s, int note) {
    hatchet_string_t *st = &a->s[s];
    int interval = abs(note - st->note);
    float glide_ms = (interval <= HATCHET_HAMMER_MAX) ? 0.6f : 18.0f;     /* ms per fret: a hammer, a slide */
    if (st->z_legato)   *st->z_legato   = 1.0f;
    if (st->z_glide_ms) *st->z_glide_ms = (FAUSTFLOAT)glide_ms;
    if (st->z_key)      *st->z_key      = (FAUSTFLOAT)note;
    st->note = note;
    if (on(a, "handpos")) move_hand(a, note - kOpen[s]);
}

/* A single new note, played while exactly one other note is held and was not
 * part of a chord: that is a legato line, and the new note is fretted on the
 * same string if the string can reach it. Returns the string, or -1. */
static int legato_string(const hatchet_t *a, int note) {
    if (!on(a, "legato")) return -1;
    int held = -1;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        const hatchet_string_t *st = &a->s[s];
        if (st->nkeys == 0 || st->sustained || st->derived_of >= 0) continue;   /* added notes ride along */
        if (held >= 0) return -1;                       /* two held: a chord, not a line */
        held = s;
    }
    if (held < 0) return -1;
    const hatchet_string_t *st = &a->s[held];
    if (st->ev_active || st->nkeys >= HATCHET_STACK) return -1;
    if (a->now - st->onset < (uint64_t)ms_to_frames(HATCHET_GROUP_MS)) return -1;
    int interval = abs(note - st->note);
    if (interval == 0 || interval > HATCHET_SLIDE_MAX || !string_can_play(held, note)) return -1;
    return held;
}

/* Which way the pick goes, for a single note or a strum.
 *   Alternate   single notes alternate; strums follow the beat in 8ths
 *   Down Only   every stroke down (punk, Sabbath)
 *   Beat 8ths   both follow an 8th-note pendulum: down on the beat, up on "and"
 *   Beat 16ths  both follow a 16th-note pendulum (funk, soul, jangle)
 * "Follow the beat" needs the transport; with it stopped, strokes alternate
 * while you keep playing and start down after a rest. */
static int stroke_up(hatchet_t *a, int chord) {
    if (a->nx_stroke >= 0) { int up = a->nx_stroke; a->next_up = !up; return up; }
    int mode = (int)val(a, "stroke");
    if (mode == 1) { a->next_up = 0; return 0; }
    double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
    int per_beat = (mode == 3) ? 4 : 2;
    int follow = bp >= 0.0 && (mode >= 2 || chord);
    if (mode == 0 && chord) per_beat = 2;
    int up = follow ? fmod(bp * per_beat + 0.25, 2.0) >= 1.0 : a->next_up;
    a->next_up = !up;
    return up;
}

/* Gap between strings in a strum: faster when hit harder, like a real one. */
static float strum_gap_ms(const hatchet_t *a, float vel, int up) {
    float speed = powf(2.0f, (50.0f - val(a, "strum_spd")) / 50.0f);   /* 0 -> x2, 100 -> x0.5 */
    float gap = 12.0f - 8.0f * clampf((vel - 0.3f) / 0.7f, 0.0f, 1.0f);
    gap *= speed * (up ? 0.8f : 1.0f);
    return fmaxf(gap, val(a, "roll"));          /* Roll: a slow, arpeggiated strum */
}

static int floordiv(int x, int d) { return x >= 0 ? x / d : -((-x + d - 1) / d); }

/* `steps` scale degrees away from `note` in the song's key (+2 is a third up,
 * -5 a sixth down). A note outside the scale keeps its chromatic offset. With
 * no key set: the parallel intervals a player reaches for without thinking —
 * a major third up, a minor sixth down. */
static int diatonic(const hatchet_t *a, int note, int steps) {
    int key = (int)val(a, "key");
    if (key == 0) return note + (steps == 2 ? 4 : steps == -5 ? -8 : 0);
    const int *sc = kScaleSteps[(int)val(a, "scale")];
    int rel = note - (key - 1);
    int oct = floordiv(rel, 12), pc = rel - oct * 12, d = 0;
    for (int i = 0; i < 7; i++) if (sc[i] <= pc) d = i;
    int t = d + steps, toct = floordiv(t, 7);
    return (key - 1) + (oct + toct) * 12 + sc[t - toct * 7] + (pc - sc[d]);
}

/* What a guitarist in the style frets for ONE played note: below Voice Split
 * the Low Voicing, at or above it the High Voicing. */
static int voice_notes(const hatchet_t *a, int note, int out[3]) {
    int v = (note < (int)val(a, "voice_split")) ? (int)val(a, "voicing") : (int)val(a, "voicing_hi");
    int add[3], n = 0, m = 0;
    if (v == 1) add[n++] = note + 7;
    if (v == 2) { add[n++] = note + 7; add[n++] = note + 12; }
    if (v == 3) add[n++] = note + 12;
    if (v == 4) add[n++] = diatonic(a, note, 2);
    if (v == 5) add[n++] = diatonic(a, note, -5);
    for (int i = 0; i < n; i++)
        if (add[i] != note && add[i] >= HATCHET_MIN_NOTE && add[i] <= HATCHET_MAX_NOTE) out[m++] = add[i];
    return m;
}

typedef struct { int note; float vel; int rel; int src; int string; } entry_t;
static void note_off(hatchet_t *a, int note);

/* A played note with its voicing, moved as a hand moves: the played string and
 * the strings carrying its added notes are re-fretted together, so a
 * harmonized line can still hammer and pull off. Returns 1 if it did. */
static int legato_linked(hatchet_t *a, int note, const int *d, int nd, int release) {
    int s = legato_string(a, note);
    if (s < 0) return 0;
    hatchet_string_t *st = &a->s[s];
    int old = st->note;
    int ds[6], nds = 0;
    for (int t = 0; t < HATCHET_STRINGS && nds < 6; t++)
        if (a->s[t].derived_of == old && a->s[t].nkeys > 0) ds[nds++] = t;
    if (nds != nd) return 0;
    for (int i = 1; i < nds; i++) for (int j = i; j > 0 && a->s[ds[j]].note < a->s[ds[j - 1]].note; j--) { int x = ds[j]; ds[j] = ds[j - 1]; ds[j - 1] = x; }
    int dd[3]; for (int i = 0; i < nd; i++) dd[i] = d[i];
    for (int i = 1; i < nd; i++) for (int j = i; j > 0 && dd[j] < dd[j - 1]; j--) { int x = dd[j]; dd[j] = dd[j - 1]; dd[j - 1] = x; }
    for (int i = 0; i < nd; i++) {
        hatchet_string_t *t = &a->s[ds[i]];
        if (!string_can_play(ds[i], dd[i]) || abs(dd[i] - t->note) > HATCHET_SLIDE_MAX || t->nkeys >= HATCHET_STACK) return 0;
    }
    st->keys[st->nkeys++] = note;
    refret(a, s, note);
    a->nderived[note] = 0;
    for (int i = 0; i < nd; i++) {
        hatchet_string_t *t = &a->s[ds[i]];
        t->keys[t->nkeys++] = dd[i];
        refret(a, ds[i], dd[i]);
        t->derived_of = note;
        a->derived[note][a->nderived[note]++] = dd[i];
    }
    if (release) note_off(a, note);                   /* pressed and let go in one block */
    return 1;
}

/* Everything that arrived since the last block, all at the same instant. */
static void process_inbox_inner(hatchet_t *a, int n);
static void process_inbox(hatchet_t *a) {
    int n = a->inbox_n;
    if (n == 0) return;
    a->inbox_n = 0;
    process_inbox_inner(a, n);
    /* the protocol's "next" controls were for these notes */
    a->nx_stroke = a->nx_range = a->nx_string = -1; a->nx_legato = a->nx_ghost = 0; a->nx_choke_ms = -1.0f;
}

/* Protocol: fret this note on the string sounding now (the last picked), if it
 * can reach it — a hammer, pull or slide the sender asked for explicitly. */
static int forced_legato(hatchet_t *a, int note) {
    int s = a->last_string;
    if (s < 0 || a->s[s].note < 0 || a->s[s].ev_active || a->s[s].nkeys >= HATCHET_STACK) return -1;
    if (!string_can_play(s, note) || abs(note - a->s[s].note) > HATCHET_SLIDE_MAX || note == a->s[s].note) return -1;
    return s;
}

static void process_inbox_inner(hatchet_t *a, int n) {

    int strum = on(a, "strum");
    uint64_t window = (uint64_t)ms_to_frames(HATCHET_GROUP_MS);
    int in_group = a->group_active && (a->now - a->group_start) <= window;

    entry_t e[HATCHET_INBOX + HATCHET_STRINGS];
    int ne = 0;
    for (int i = 0; i < n; i++) e[ne++] = (entry_t){a->inbox_note[i], a->inbox_vel[i], a->inbox_release[i], -1, -1};

    /* One note, on its own: voiced as the style frets it, then a pick, or a
     * legato step that carries its voicing along. */
    if (n == 1 && !in_group) {
        int note = e[0].note, d[3];
        int nd = voice_notes(a, note, d);
        if (nd == 0) {
            int s = a->nx_legato ? forced_legato(a, note) : legato_string(a, note);
            if (s >= 0) {
                hatchet_string_t *st = &a->s[s];
                st->keys[st->nkeys++] = note;
                refret(a, s, note);
                if (e[0].rel) { st->nkeys--; refret(a, s, st->keys[st->nkeys - 1]); }
                return;
            }
            s = (a->nx_string >= 0 && string_can_play(a->nx_string, note)) ? a->nx_string : choose_string(a, note);
            if (s < 0) return;
            int up = stroke_up(a, 0);
            schedule_pick(a, s, note, e[0].vel, up, a->now);
            a->s[s].ev_release = e[0].rel;
            a->group_active = 1; a->group_start = a->now; a->group_count = 1; a->group_up = up;
            return;
        }
        if (legato_linked(a, note, d, nd, e[0].rel)) return;
        for (int i = 0; i < nd; i++) e[ne++] = (entry_t){d[i], e[0].vel, e[0].rel, note, -1};
    } else if (on(a, "lift") && n >= 2) {
        /* Lift Chords: a chord played low on the pads is fretted up the neck,
         * where new wave and soul players put their partial chords. */
        for (int i = 0; i < ne; i++) {
            int src = e[i].note, to = src;
            while (to < 59 && to + 12 <= HATCHET_MAX_NOTE) to += 12;
            if (to != src) { e[i].note = to; a->lifted[src] = to; }
        }
    }

    /* Two or more starting together, or more arriving into a strum already
     * under way: one chord. */
    if (!in_group) {
        a->group_active = 1; a->group_start = a->now; a->group_count = 0;
        a->group_up = stroke_up(a, 1);
    }
    for (int i = 1; i < ne; i++)                         /* lowest note chooses first */
        for (int j = i; j > 0 && e[j].note < e[j - 1].note; j--) { entry_t t = e[j]; e[j] = e[j - 1]; e[j - 1] = t; }
    g_range_pref = a->nx_range >= 0 ? a->nx_range : (strum ? (int)val(a, "strum_rng") : 0);
    int m = 0;
    for (int k = 0; k < ne; k++) {
        int s = choose_string(a, e[k].note);
        if (s < 0) continue;
        /* An upstroke on the top strings rides over a low string that is
         * already sounding this note: it keeps ringing, it is not re-picked. */
        if (strum && a->group_up && (int)val(a, "up_rng") == 1 && s < 3
            && a->s[s].note == e[k].note && !a->s[s].ev_active) continue;
        a->s[s].note = e[k].note;                       /* claim it before the next one chooses */
        e[k].string = s;
        e[m++] = e[k];
    }
    g_range_pref = 0;
    /* Drones: open strings that are notes of the chord ring with it, the way a
     * chord shape leaves them open. Only the chord's own notes — never added
     * pitches. */
    if (on(a, "drones") && m >= 2) {
        int pcs = 0, low = e[0].note, lowsrc = e[0].src >= 0 ? e[0].src : e[0].note;
        for (int k = 0; k < m; k++) { pcs |= 1 << (e[k].note % 12); if (e[k].note < low) { low = e[k].note; lowsrc = e[k].src >= 0 ? e[k].src : e[k].note; } }
        for (int s = 0; s < HATCHET_STRINGS; s++) {
            if (a->s[s].note >= 0 || a->s[s].ev_active || !(pcs & (1 << (kOpen[s] % 12)))) continue;
            int dup = 0; for (int k = 0; k < m; k++) if (e[k].note == kOpen[s]) dup = 1;
            if (dup || m >= HATCHET_INBOX + HATCHET_STRINGS) continue;
            a->s[s].note = kOpen[s];
            e[m++] = (entry_t){kOpen[s], e[0].vel * 0.9f, 0, lowsrc, s};
        }
    }
    /* A downstroke meets the low strings first, an upstroke the high ones. */
    for (int i = 1; i < m; i++)
        for (int j = i; j > 0; j--) {
            int swap = a->group_up ? e[j].string > e[j - 1].string : e[j].string < e[j - 1].string;
            if (!swap) break;
            entry_t t = e[j]; e[j] = e[j - 1]; e[j - 1] = t;
        }
    for (int k = 0; k < m; k++) {
        float vel = a->group_up ? e[k].vel * 0.85f : e[k].vel;   /* an upstroke is lighter */
        uint64_t at = a->now;
        if (strum) {
            uint64_t slot = a->group_start + (uint64_t)((float)(a->group_count + k) * (float)ms_to_frames(strum_gap_ms(a, vel, a->group_up)));
            if (slot > at) at = slot;
        }
        int s = e[k].string;
        a->s[s].note = -1;                               /* schedule_pick re-claims it */
        schedule_pick(a, s, e[k].note, vel, a->group_up, at);
        a->s[s].ev_chord = m > 1;
        a->s[s].ev_release = e[k].rel;
        if (e[k].src >= 0) {
            a->s[s].derived_of = e[k].src;
            if (a->nderived[e[k].src] < 6) a->derived[e[k].src][a->nderived[e[k].src]++] = e[k].note;
        }
    }
    a->group_count += m;
}

static void inbox_add(hatchet_t *a, int note, float velocity) {
    if (a->inbox_n >= HATCHET_INBOX || note < 0 || note > 127) return;
    for (int i = 0; i < a->inbox_n; i++) if (a->inbox_note[i] == note) return;
    a->inbox_note[a->inbox_n] = note;
    a->inbox_vel[a->inbox_n] = velocity;
    a->inbox_release[a->inbox_n] = 0;
    a->inbox_n++;
}

static void note_on(hatchet_t *a, int note, float velocity) {
    if (note < 0 || note > 127) return;
    a->nderived[note] = 0;
    a->lifted[note] = -1;
    inbox_add(a, note, velocity);
}

static void note_off_one(hatchet_t *a, int note);
static void note_off(hatchet_t *a, int note) {
    if (note < 0 || note > 127) return;
    note_off_one(a, a->lifted[note] >= 0 ? a->lifted[note] : note);
    for (int i = 0; i < a->nderived[note]; i++) note_off_one(a, a->derived[note][i]);
    a->nderived[note] = 0;
    a->lifted[note] = -1;
}
static void note_off_one(hatchet_t *a, int note) {
    for (int i = 0; i < a->inbox_n; i++)                  /* not yet played: play it short */
        if (a->inbox_note[i] == note) { a->inbox_release[i] = 1; return; }
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        hatchet_string_t *st = &a->s[s];
        int k = -1;
        for (int i = 0; i < st->nkeys; i++) if (st->keys[i] == note) k = i;
        if (k < 0) continue;
        if (st->ev_active && st->ev_note == note) { st->ev_release = 1; continue; }
        int was_top = (k == st->nkeys - 1);
        for (int i = k; i < st->nkeys - 1; i++) st->keys[i] = st->keys[i + 1];
        st->nkeys--;
        if (!was_top) continue;                            /* a finger lifted behind the sounding one */
        if (st->nkeys > 0) { refret(a, s, st->keys[st->nkeys - 1]); continue; }   /* pull-off back */
        if (a->sustain_pedal) st->sustained = 1;
        else string_release(st);
    }
}

static void all_notes_off(hatchet_t *a) {
    for (int s = 0; s < HATCHET_STRINGS; s++) string_release(&a->s[s]);
    a->sustain_pedal = 0;
    a->inbox_n = 0;
    a->group_active = 0;
}

/* ======================================================================== *
 *  UI hierarchy / chain params / state
 * ======================================================================== */
static const char *kUiHierarchy =
"{\"modes\":null,\"levels\":{"
 "\"root\":{\"label\":\"HATCHET\","
   "\"knobs\":[\"style\",\"pickup\",\"tone\",\"bright\",\"loose\",\"pickpos\",\"sustain\",\"gain\"],"
   "\"params\":["
     "\"style\",\"pickup\",\"tone\",\"bright\",\"loose\",\"pickpos\",\"sustain\",\"gain\","
     "{\"level\":\"strum\",\"label\":\"Strum\"},"
     "{\"level\":\"voicing\",\"label\":\"Voicing\"},"
     "{\"level\":\"mute\",\"label\":\"Muting\"},"
     "{\"level\":\"hand\",\"label\":\"Left Hand\"},"
     "{\"level\":\"pick\",\"label\":\"Pick\"},"
     "{\"level\":\"midi\",\"label\":\"MIDI\"}"
   "]},"
 "\"strum\":{\"name\":\"Strum\",\"knobs\":[\"stroke\",\"strum\",\"strum_spd\",\"strum_rng\",\"up_rng\",\"roll\"],"
   "\"params\":[\"stroke\",\"strum\",\"strum_spd\",\"strum_rng\",\"up_rng\",\"roll\"]},"
 "\"voicing\":{\"name\":\"Voicing\",\"knobs\":[\"voicing\",\"voicing_hi\",\"voice_split\",\"lift\",\"drones\",\"key\",\"scale\"],"
   "\"params\":[\"voicing\",\"voicing_hi\",\"voice_split\",\"lift\",\"drones\",\"key\",\"scale\"]},"
 "\"mute\":{\"name\":\"Muting\",\"knobs\":[\"mute\",\"mute_dep\",\"mute_rule\",\"accent\",\"split\",\"dead\",\"ghost\",\"ghost_vel\"],"
   "\"params\":[\"mute\",\"mute_dep\",\"mute_rule\",\"accent\",\"split\",\"dead\",\"ghost\",\"ghost_vel\"]},"
 "\"hand\":{\"name\":\"Left Hand\",\"knobs\":[\"legato\",\"handpos\",\"position\",\"vib\",\"vib_rate\",\"vib_dly\",\"choke\",\"choke_on\"],"
   "\"params\":[\"legato\",\"handpos\",\"position\",\"vib\",\"vib_rate\",\"vib_dly\",\"choke\",\"choke_on\"]},"
 "\"pick\":{\"name\":\"Pick\",\"knobs\":[\"strike\",\"depth\",\"ring\"],"
   "\"params\":[\"strike\",\"depth\",\"ring\"]},"
 "\"midi\":{\"name\":\"MIDI\",\"knobs\":[\"pw_range\",\"sens\",\"bend_to\"],"
   "\"params\":[\"pw_range\",\"sens\",\"bend_to\"]}"
"}}";

static int build_chain_params(char *buf, int len) {
    int n = 0;
    n += snprintf(buf + n, len - n, "[");
    for (int i = 0; i < HATCHET_PARAM_COUNT && n < len - 1024; i++) {
        const param_def_t *p = &PARAMS[i];
        if (i) n += snprintf(buf + n, len - n, ",");
        if (p->kind == K_ENUM) {
            const char *const *opts; int no = enum_of(p->key, &opts);
            n += snprintf(buf + n, len - n,
                "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", p->key, p->name);
            for (int o = 0; o < no; o++)
                n += snprintf(buf + n, len - n, "%s\"%s\"", o ? "," : "", opts[o]);
            n += snprintf(buf + n, len - n, "],\"default\":\"%s\"}", opts[(int)p->def]);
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
    a->now = 0;
    a->inbox_n = 0;
    a->group_active = 0; a->group_up = 0; a->group_count = 0; a->group_start = 0;
    a->hand = 0;
    a->bend = 0.0f;
    a->nx_stroke = a->nx_range = a->nx_string = -1; a->nx_legato = a->nx_ghost = 0; a->nx_choke_ms = -1.0f;
    a->last_string = -1; a->string_bend = 0.0f;
    a->vib_phase = 0.0f;
    memset(a->nderived, 0, sizeof(a->nderived));
    for (int i = 0; i < 128; i++) a->lifted[i] = -1;
    for (int i = 0; i < HATCHET_STYLES; i++) kStyleOpts[i] = kStyles[i].name;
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
        st->z_legato     = st->zones.find("Articulation_Legato");
        st->z_glide_ms   = st->zones.find("Glide_Time");
        st->z_mute       = st->zones.find("Articulation_Mute");
        st->z_dead       = st->zones.find("Dead");
        st->choke_at     = 0;
        st->rule_mute = st->rule_dead = 0.0f;
        st->ev_mute = st->ev_dead = 0.0f; st->ev_chord = 0; st->derived_of = -1; st->ev_choke_ms = -1.0f;
        st->ev_active = 0; st->nkeys = 0; st->onset = 0; st->ev_release_pending = 0;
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

static void protocol_cc(hatchet_t *a, int cc, int v) {
    switch (cc) {
        case CC_STYLE:       if (v < HATCHET_STYLES) set_value(a, param_index("style"), (float)v); break;
        case CC_NEXT_STROKE: a->nx_stroke = v == 0 ? -1 : (v >= 64 ? 1 : 0); break;
        case CC_MUTE_DEPTH:
            set_value(a, param_index("mute"), v > 0 ? 1.0f : 0.0f);
            if (v > 0) set_value(a, param_index("mute_dep"), (float)v * 100.0f / 127.0f);
            break;
        case CC_DEAD:        set_value(a, param_index("dead"), v >= 64 ? 1.0f : 0.0f); break;
        case CC_NEXT_CHOKE:  a->nx_choke_ms = (float)v * 2.0f; break;
        case CC_STRUM_SPEED: set_value(a, param_index("strum_spd"), (float)v * 100.0f / 127.0f); break;
        case CC_NEXT_RANGE:  a->nx_range = v < 43 ? 0 : (v < 85 ? 1 : 2); break;
        case CC_NEXT_STRING: a->nx_string = (v >= 1 && v <= 6) ? v - 1 : -1; break;
        case CC_NEXT_LEGATO: a->nx_legato = v >= 64; break;
        case CC_VIBRATO:     set_value(a, param_index("vib"), (float)v * 100.0f / 127.0f); break;
        case CC_STRING_BEND: {
            float range = val(a, "pw_range");
            a->string_bend = range > 0.0f ? ((float)v - 64.0f) / 63.0f : 0.0f;   /* +-1 = the bend range */
            break;
        }
        case CC_NEXT_GHOST:  a->nx_ghost = v >= 64; break;
    }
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
            a->bend = ((float)(((int)d2 << 7) | (int)d1) - 8192.0f) / 8192.0f;
            for (int s = 0; s < HATCHET_STRINGS; s++)
                if (a->s[s].z_pitchwheel) *a->s[s].z_pitchwheel = (FAUSTFLOAT)a->bend;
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
            } else if (d1 >= 20 && d1 <= 31) {
                protocol_cc(a, d1, d2);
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
    if (p->kind == K_ENUM) {
        const char *const *opts; int no = enum_of(p->key, &opts);
        for (int o = 0; o < no; o++)
            if (strcmp(val, opts[o]) == 0) { set_value(a, i, (float)o); return; }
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
    if (p->kind == K_ENUM) return snprintf(buf, buf_len, "%d", (int)a->value[i]);
    return snprintf(buf, buf_len, "%.3f", a->value[i]);
}

static int v2_get_error(void *instance, char *buf, int buf_len) {
    (void)instance;
    if (buf && buf_len > 0) buf[0] = '\0';
    return 0;
}

/* Auto vibrato: a single held note — a lead line, not a chord — starts to
 * waver after Vib Delay, the way a held lead note is shaken. Written through
 * that string's own pitch-wheel zone, on top of the real wheel. */
static void apply_vibrato(hatchet_t *a, int frames) {
    float depth = val(a, "vib") / 100.0f * 0.5f;          /* semitones at 100% */
    float range = val(a, "pw_range");
    int held = -1, n = 0;
    for (int s = 0; s < HATCHET_STRINGS; s++)          /* played notes only; a harmony rides along */
        if (a->s[s].nkeys > 0 && !a->s[s].sustained && a->s[s].derived_of < 0) { held = s; n++; }
    a->vib_phase += 6.2831853f * val(a, "vib_rate") * (float)frames / (float)MOVE_SAMPLE_RATE;
    if (a->vib_phase > 6.2831853f) a->vib_phase -= 6.2831853f;
    for (int s = 0; s < HATCHET_STRINGS; s++) {
        hatchet_string_t *st = &a->s[s];
        /* The pitch wheel is a finger pushing a string. By default it bends the
         * string picked last (and any harmony riding with it), the way a
         * guitarist bends one note while the chord around it rings on — not
         * every string at once like a keyboard's wheel. */
        int bent = (int)val(a, "bend_to") == 1 || s == a->last_string
                   || (a->last_string >= 0 && st->derived_of >= 0 && st->derived_of == a->s[a->last_string].note);
        float w = bent ? a->bend : 0.0f;
        if (s == a->last_string) w += a->string_bend;
        int lead = n == 1 && (s == held || (st->derived_of >= 0 && st->derived_of == a->s[held].note));
        if (lead && depth > 0.0f && range > 0.0f && !st->ev_active) {
            float age_ms = (float)(a->now - a->s[held].onset) * 1000.0f / (float)MOVE_SAMPLE_RATE - val(a, "vib_dly");
            float ramp = clampf(age_ms / 250.0f, 0.0f, 1.0f);
            w += ramp * depth / range * sinf(a->vib_phase);
        }
        if (st->z_pitchwheel) *st->z_pitchwheel = (FAUSTFLOAT)w;
    }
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
    process_inbox(a);
    apply_vibrato(a, frames);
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
                if (st->note < 0 && !st->ev_active && !(ring_up && drive > HATCHET_SLEEP_LEVEL)) {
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

            /* Render in up to three runs: up to a scheduled pick, the one frame
             * with Trigger at 0 that makes its edge, and the rest. */
            int pos = 0;
            while (pos < n) {
                if (st->ev_active && st->ev_at <= a->now + (uint64_t)pos) fire_pick(a, st);
                int end = n;
                if (st->ev_active && st->ev_at < a->now + (uint64_t)n) end = (int)(st->ev_at - a->now);
                if (st->pending >= 0.0f) end = pos + 1;
                if (end <= pos) end = pos + 1;
                FAUSTFLOAT *in[1] = {cin + pos}, *out[2] = {tmp + pos, junk};
                st->dsp.compute(end - pos, in, out);
                if (st->pending >= 0.0f) {
                    if (st->z_trigger) *st->z_trigger = (FAUSTFLOAT)st->pending;
                    st->pending = -1.0f;
                    if (st->ev_release_pending) { st->ev_release_pending = 0; if (st->nkeys <= 1) string_release(st); }
                }
                pos = end;
            }
            /* Choke: the fret hand lets the note go shortly after the pick, key
             * held or not. The string is free again; the key stays down. */
            if (st->choke_at && a->now + (uint64_t)n >= st->choke_at) {
                st->choke_at = 0;
                if (st->z_gate) *st->z_gate = 0.0f;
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
        a->now += (uint64_t)n;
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
