/*
 * Hatchet PLAYER — a guitarist for Hatchet. A Schwung MIDI effect.
 *
 * Hatchet is the guitar and the mechanics of the hands. PLAYER is the
 * guitarist: it decides how a player in a genre (its Style) would play what
 * you give it, and tells Hatchet through notes plus Hatchet's control protocol
 * (Hatchet docs/STYLES.md). It never makes sound and never spreads a strum
 * itself, so everything it does gets better whenever the guitar does.
 *
 *   Shape    you play; PLAYER shapes it. Your notes keep their timing; the
 *            Style decides stroke direction, voicing (power chords, octaves,
 *            twin-lead 3rds, 6ths), which notes are palm-muted or ghosted,
 *            choke, and carries hammer-ons through a harmonized line.
 *   Pattern  hold a chord and PLAYER plays a genre pattern in time.
 *   Off      notes pass straight through.
 *
 * The Style also sets the feel Hatchet plays with (strum speed, roll, ring,
 * vibrato, neck position…). Those are sent as OVERRIDES: they never change
 * Hatchet's saved settings, and Mode Off hands them back.
 *
 * Key and tempo come from the host by default (Move's set; dAVEBOx once its
 * host publishes them) and fall back to the manual settings.
 *
 * Patterns are 16th-note step strings, one or two bars:
 *
 *   D d   downstrum, accent / normal          U u   upstrum
 *   H h   downstrum on the high strings       K k   upstrum on the high strings
 *   M m   power-chord hit on the low strings: M open accent, m palm-muted chug
 *   x     dead-note strum (fret-hand muted)   b     the chord's lowest note alone
 *   1-6   pick one chord tone, lowest = 1 (arpeggios; tones ring on)
 *   T t   top-3-string "chank", down          Y y   ... up (funk 9th grips)
 *   ! @ # $   one chord tone (1-4), short and palm-muted (single-note lines)
 *   /     slide in: the top-3 grip a fret below; the next hit slides up into it
 *   -     stop everything (a choke / rest)    .     let it ring
 *
 * Lowercase hits are the WEAK ones that Intensity thins out.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <new>

#include "move_info.h"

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

/* ---- Hatchet's control protocol (Hatchet docs/STYLES.md) ---- */
enum { CC_NEXT_STROKE = 21, CC_NEXT_CHOKE = 24, CC_STRUM_SPEED = 25, CC_NEXT_RANGE = 26,
       CC_VIBRATO = 29, CC_NEXT_GHOST = 31, CC_NOTE_MUTE = 102, CC_LEGATO_FROM = 103,
       CC_DRONES = 104, CC_ROLL = 106, CC_RING = 107, CC_VIB_RATE = 108, CC_VIB_DELAY = 109,
       CC_POSITION = 110, CC_STRUM_RANGE = 111, CC_UP_RANGE = 112, CC_LEGATO = 113,
       CC_HAND_POS = 114, CC_STRUM = 115, CC_CLEAR_FEEL = 119 };
enum { RANGE_LOW = 64, RANGE_HIGH = 110 };

#define FRAMES_PER_MS 44.1
#define GROUP_MS      30      /* notes starting this close together are one chord (as Hatchet) */
#define SLIDE_MAX     12      /* frets: the longest legato step Hatchet frets          */
#define ALT_RESET_MS  1000    /* a rest this long puts the pick back on a downstroke   */

/* ======================================================================== *
 *  Styles: named settings of the guitarist (docs: Hatchet docs/STYLES.md)
 * ======================================================================== */
/* A style WRITES PLAYER's settings, like a preset for the player, so
 * everything it does is visible and editable afterwards. Every style starts
 * from kStyleBase, so switching style resets what the last one set. "Custom"
 * writes nothing.
 *
 * Mute depths are against Hatchet's palm mute (900·d² dB/s, settling in over
 * the first 30 ms): ~35% is a half mute, ~48% a medium chug, ~62% a tight one.
 * They were a fifth deeper until 2026-10-15 — Josh: "really sterile". */
static const char *kStyleBase =
    "ring=0 stroke=0 strum=1 strum_spd=50 strum_rng=0 up_rng=0 roll=0 voicing=0 voicing_hi=0 voice_split=60 lift=0 drones=0 "
    "mute_dep=44 mute_rule=0 accent=100 split=52 ghost=0 ghost_vel=55 choke=0 choke_on=0 "
    "legato=1 handpos=1 position=0 vib=0 vib_rate=5 vib_dly=300 vel_bite=30 noise=50";
static const struct { const char *name, *set; } kStyles[] = {
    {"Natural",        ""},
    {"Literal",        "stroke=1 strum=0 legato=0 handpos=0 vel_bite=0 noise=20"},
    /* punk */
    {"Punk",           "stroke=1 strum_spd=85 strum_rng=1 voicing=2 voice_split=60 mute_rule=1 accent=96 mute_dep=48 legato=0 vel_bite=60 noise=65"},
    {"Hardcore",       "stroke=1 strum_spd=95 strum_rng=1 voicing=2 voice_split=60 mute_rule=1 accent=108 mute_dep=58 legato=0 vel_bite=70 noise=70"},
    {"Pop-Punk",       "stroke=3 strum_spd=75 voicing=2 voice_split=60 mute_rule=1 accent=90 mute_dep=40 legato=0 vel_bite=50 noise=55"},
    /* post-punk */
    {"Angular",        "stroke=3 strum_rng=2 position=1 voicing=3 voice_split=72 choke=80 choke_on=1 ghost=1 ghost_vel=60 legato=0 vel_bite=40 noise=60"},
    {"Atmospheric",    "stroke=2 roll=35 ring=70 position=1 voicing=3 voice_split=76 vib=15 vib_dly=400 drones=1 vel_bite=20 noise=30"},
    {"Motorik",        "stroke=1 strum_spd=80 strum_rng=2 mute_rule=1 accent=100 mute_dep=36 position=1 legato=0 vel_bite=30 noise=45"},
    /* new wave */
    {"New Wave",       "stroke=2 strum_spd=70 strum_rng=2 mute_rule=1 accent=95 mute_dep=32 position=1 lift=1 vel_bite=35 noise=45"},
    {"Skank",          "stroke=2 strum_rng=2 up_rng=1 choke=90 position=1 lift=1 vel_bite=30 noise=50"},
    {"Nervous",        "stroke=3 strum_spd=80 strum_rng=2 ghost=1 ghost_vel=65 choke=60 choke_on=1 position=1 lift=1 vel_bite=40 noise=55"},
    /* goth */
    {"Goth",           "stroke=3 roll=12 ring=80 position=1 vib=10 drones=1 vel_bite=25 noise=40"},
    {"Ethereal",       "stroke=2 roll=60 ring=100 position=1 vib=20 vib_dly=500 drones=1 vel_bite=15 noise=25"},
    /* indie */
    {"Jangle",         "stroke=3 roll=25 ring=60 strum_spd=55 drones=1 vel_bite=25 noise=45"},
    {"Garage",         "stroke=2 strum_spd=75 voicing=1 voice_split=72 mute_rule=1 accent=100 mute_dep=36 legato=0 vel_bite=55 noise=70"},
    {"Loud-Quiet",     "stroke=2 strum_spd=70 mute_rule=1 accent=85 mute_dep=64 vel_bite=70 noise=60"},
    {"Shoegaze",       "stroke=2 roll=20 ring=100 strum_spd=40 vib=25 vib_rate=4 vib_dly=0 drones=1 vel_bite=20 noise=35"},
    /* classic metal */
    {"NWOBHM",         "stroke=0 strum_spd=85 strum_rng=1 voicing=1 voice_split=55 mute_rule=2 split=55 accent=100 mute_dep=60 vib=35 vib_rate=6 vib_dly=250 voicing_hi=4 vel_bite=50 noise=55"},
    {"Doom",           "stroke=1 strum_spd=60 strum_rng=1 voicing=2 voice_split=57 ring=40 vib=40 vib_dly=300 vel_bite=40 noise=50"},
    {"Speed Metal",    "stroke=1 strum_spd=95 strum_rng=1 voicing=2 voice_split=57 mute_rule=2 split=55 accent=95 mute_dep=56 vib=30 vel_bite=60 noise=55"},
    {"Thrash",         "stroke=1 strum_spd=95 strum_rng=1 voicing=2 voice_split=57 mute_rule=2 split=57 accent=100 mute_dep=62 legato=0 vib=30 vib_rate=7 vel_bite=65 noise=60"},
    /* soul */
    {"Stax",           "stroke=3 strum_rng=2 choke=110 choke_on=1 position=1 vib=12 vib_dly=350 voicing_hi=5 voice_split=60 vel_bite=15 noise=45"},
    {"Motown",         "stroke=3 strum_spd=85 strum_rng=2 choke=70 choke_on=1 position=1 lift=1 vel_bite=15 noise=40"},
    {"Chicken Scratch","stroke=3 strum_spd=90 strum_rng=2 ghost=1 ghost_vel=75 choke=50 position=1 lift=1 vel_bite=25 noise=60"},
    {"Funk",           "stroke=3 strum_spd=90 strum_rng=2 ghost=1 ghost_vel=70 choke=45 position=1 lift=1 vel_bite=30 noise=60"},
    {"Afrobeat",       "stroke=3 strum_spd=95 strum_rng=2 ghost=1 ghost_vel=60 choke=40 position=1 lift=1 mute_dep=36 vel_bite=25 noise=55"},
    {"Minneapolis",    "stroke=3 strum_spd=85 strum_rng=2 ghost=1 ghost_vel=65 choke=55 choke_on=1 position=1 lift=1 vel_bite=35 noise=50"},
    /* hard rock */
    {"Hard Rock",      "stroke=0 strum_spd=70 voicing=2 voice_split=55 ring=35 vib=25 vib_rate=6 vel_bite=50 noise=60"},
    {"Arena",          "stroke=2 strum_spd=50 voicing=2 voice_split=55 ring=60 vib=30 vel_bite=45 noise=50"},
    {"Glam",           "stroke=0 strum_spd=65 voicing=2 voice_split=55 ring=40 vib=20 vel_bite=50 noise=55"},
    {"Shred-lite",     "stroke=0 voicing=2 voice_split=52 position=1 vib=40 vib_rate=7 vib_dly=200 vel_bite=40 noise=45"},
    {"Custom",         NULL},
};
#define N_STYLES ((int)(sizeof(kStyles) / sizeof(kStyles[0])))
enum { S_NATURAL = 0, S_LITERAL, S_PUNK, S_HARDCORE, S_POPPUNK, S_ANGULAR, S_ATMOS, S_MOTORIK,
       S_NEWWAVE, S_SKANK, S_NERVOUS, S_GOTH, S_ETHEREAL, S_JANGLE,
       S_GARAGE, S_LOUDQUIET, S_SHOEGAZE, S_NWOBHM, S_DOOM, S_SPEED, S_THRASH, S_STAX,
       S_MOTOWN, S_CHICKEN, S_FUNK, S_AFROBEAT, S_MPLS, S_HARDROCK, S_ARENA, S_GLAM, S_SHRED, S_CUSTOM };

/* The style list before 2026-10-14's additions: old saved states index it. */
static const char *kOldStyles[] = {"Natural", "Literal", "Punk", "Hardcore", "Pop-Punk", "Angular", "Atmospheric",
    "New Wave", "Skank", "Nervous", "Goth", "Ethereal", "Jangle", "Garage", "Loud-Quiet", "NWOBHM", "Doom",
    "Speed Metal", "Stax", "Motown", "Chicken Scratch", "Hard Rock", "Arena", "Shred-lite", "Custom"};
static int style_by_name(const char *n) {
    for (int i = 0; i < N_STYLES; i++) if (!strcmp(kStyles[i].name, n)) return i;
    return -1;
}

/* ======================================================================== *
 *  Patterns
 * ======================================================================== */
/* The pattern library: src/dsp/patterns.h, generated by tools/patterns.py.
 * Each style has grooves (numbered) and variations of each (lettered: A the
 * main figure, B busier, C sparser, D a break), shown as "1A Gallop"; the
 * Pattern knob lists only the current style's.
 * swing > 0 swings the off-16ths; < 0 swings the off-EIGHTHS by -swing (a shuffle). */
typedef struct { const char *name; const char *steps; const char *style; int swing; } pattern_t;
#include "patterns.h"
#define N_PATTERNS ((int)(sizeof(kPatterns) / sizeof(kPatterns[0])))
/* The Pattern knob is a FIXED list of codes, 1A..4D — the same for every
 * style — so a value means the same code in every style: automation stores
 * an option INDEX, and dAVEBOx reads a module's option list once, at load. A
 * code the style lacks is EMPTY: it rests and reads "---" (play_g). The knob
 * beside it (key "groove") lists the style's OWN patterns by full name ("1A
 * Gallop"), a second way to choose; that list changes with Style, and the
 * hosts re-read option lists on an is_loading 1 -> 0 edge, so a Style change
 * raises one (set_value). The library (272 patterns) is past the host's 128
 * options per enum, hence a style's list, never the whole library. */
#define N_CODES 16
static const char *kCodes[N_CODES] = {"1A", "1B", "1C", "1D", "2A", "2B", "2C", "2D",
                                      "3A", "3B", "3C", "3D", "4A", "4B", "4C", "4D"};
#define N_LEGACY ((int)(sizeof(kLegacyPatterns) / sizeof(kLegacyPatterns[0])))
/* Built-in presets (hatchet/presets/gen_presets.py): each a whole rig —
 * style, pattern, guitar, amp — served like any module's factory presets
 * (preset / preset_count / preset_name) on a Presets page. */
#include "presets.h"
static int g_pstyle[N_PATTERNS];  /* each pattern's style index, from its name (filled at init) */
static void resolve_pattern_styles(void) {
    for (int i = 0; i < N_PATTERNS; i++) g_pstyle[i] = style_by_name(kPatterns[i].style);
}

/* A style with none of its own (Literal, Shred-lite, Custom) plays Natural's. */
static int style_has_patterns(int style) {
    for (int i = 0; i < N_PATTERNS; i++) if (g_pstyle[i] == style) return 1;
    return 0;
}
static int library_style(int style) { return style_has_patterns(style) ? style : S_NATURAL; }

/* The pattern a style has under a code (its index in kPatterns), or -1. */
static int find_code(int style, int code) {
    style = library_style(style);
    size_t n = strlen(kCodes[code]);
    for (int i = 0; i < N_PATTERNS; i++)
        if (g_pstyle[i] == style && !strncmp(kPatterns[i].name, kCodes[code], n) && kPatterns[i].name[n] == ' ')
            return i;
    return -1;
}
/* The pattern a code plays in a style, or -1: an EMPTY code, which plays
 * nothing and says so, rather than quietly playing a neighbour. */
static int play_g(int style, int code) {
    if (code < 0 || code > N_CODES - 1) return -1;
    return find_code(style, code);
}
#define EMPTY_NAME "---"
/* A code's place in kCodes from a pattern name ("2B Reverse Gallop" -> 5), or -1. */
static int code_of(const char *name) {
    for (int c = 0; c < N_CODES; c++) {
        size_t n = strlen(kCodes[c]);
        if (!strncmp(name, kCodes[c], n) && name[n] == ' ') return c;
    }
    return -1;
}

/* ======================================================================== *
 *  Key and scale
 * ======================================================================== */
/* Seven-note scales a twin lead can be harmonized in. */
static const int kSteps[][7] = {
    {0, 2, 4, 5, 7, 9, 11},   /* 0 Major          */
    {0, 2, 3, 5, 7, 8, 10},   /* 1 Minor          */
    {0, 2, 3, 5, 7, 9, 10},   /* 2 Dorian         */
    {0, 1, 3, 5, 7, 8, 10},   /* 3 Phrygian       */
    {0, 2, 4, 6, 7, 9, 11},   /* 4 Lydian         */
    {0, 2, 4, 5, 7, 9, 10},   /* 5 Mixolydian     */
    {0, 1, 3, 5, 6, 8, 10},   /* 6 Locrian        */
    {0, 2, 3, 5, 7, 8, 11},   /* 7 Harmonic Minor */
    {0, 2, 3, 5, 7, 9, 11},   /* 8 Melodic Minor  */
    {0, 2, 4, 5, 7, 8, 11},   /* 9 Harmonic Major */
    {0, 1, 4, 5, 7, 8, 10},   /* 10 Phrygian Dominant */
    {0, 2, 4, 6, 7, 9, 10},   /* 11 Lydian Dominant   */
    {0, 1, 3, 4, 6, 8, 10},   /* 12 Super Locrian     */
};
/* The Scale menu: dAVEBOx's fourteen scales. A scale without seven notes is
 * harmonized in its parent (the minor pentatonic and blues in minor…); whole
 * tone and diminished have none, and harmonize in parallel intervals. */
static const char *kScaleOpts[] = {"Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian", "Locrian",
                                   "Harmonic Minor", "Melodic Minor", "Pentatonic Major", "Pentatonic Minor",
                                   "Blues", "Whole Tone", "Diminished"};
#define N_SCALES 14
static const int kScaleParent[N_SCALES] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 1, 1, -1, -1};
/* The Scale knob: Host (the set's scale, like Key's Host), then the fourteen.
 * Its value is the menu index, so a fixed scale is value - 1. Saved states
 * before v5 stored the scale without Host (migrated in "state"). */
static const char *kScaleMenu[N_SCALES + 1] = {"Host", "Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian",
                                               "Locrian", "Harmonic Minor", "Melodic Minor", "Pentatonic Major",
                                               "Pentatonic Minor", "Blues", "Whole Tone", "Diminished"};

/* A host's scale NAME to a step table (or -1: no seven-note scale). Spelling,
 * case and spaces vary between Move, Push and dAVEBOx, so compare letters. */
static int scale_by_name(const char *name) {
    static const struct { const char *n; int t; } k[] = {
        {"major", 0}, {"ionian", 0}, {"minor", 1}, {"aeolian", 1}, {"naturalminor", 1}, {"dorian", 2},
        {"phrygian", 3}, {"lydian", 4}, {"mixolydian", 5}, {"locrian", 6}, {"harmonicminor", 7},
        {"melodicminor", 8}, {"harmonicmajor", 9}, {"phrygiandominant", 10}, {"lydiandominant", 11},
        {"superlocrian", 12}, {"pentatonicmajor", 0}, {"majorpentatonic", 0}, {"pentatonicminor", 1},
        {"minorpentatonic", 1}, {"blues", 1}, {"minorblues", 1}, {"majorblues", 0},
    };
    char c[32]; int n = 0;
    for (const char *p = name; *p && n < 31; p++) if (isalnum((unsigned char)*p)) c[n++] = (char)tolower((unsigned char)*p);
    c[n] = 0;
    for (size_t i = 0; i < sizeof k / sizeof k[0]; i++) if (!strcmp(c, k[i].n)) return k[i].t;
    return -1;
}

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
enum Kind { K_INT, K_ENUM };
typedef struct { const char *key, *name; Kind kind; int min, max, def; const char *unit; } param_def_t;

/* Only the guitarist's decisions live here. The feel a style plays with
 * (strum, ring, vibrato, neck position...) is Hatchet's to show and edit:
 * the style sends it there as overrides.
 *
 * Order is the order state is restored in: Style (which writes the settings
 * below it and picks its first pattern) comes before Pattern, and both before
 * what they write, so edits made after them survive a reload. */
static const param_def_t PARAMS[] = {
    {"mode",       "Mode",        K_ENUM,  0,   2,   2, NULL},
    {"style",      "Style",       K_ENUM,  0,   N_STYLES - 1, 0, NULL},
    {"pattern",    "Pattern",     K_ENUM,  0,   N_CODES - 1, 0, NULL},
    {"intensity",  "Intensity",   K_INT,   0, 100,  50, "%"},
    {"swing",      "Swing",       K_INT,   0,  75,   0, "%"},
    {"swing_on",   "Swing On",    K_ENUM,  0,   1,   0, NULL},
    {"humanize",   "Humanize",    K_INT,   0, 100,  30, "%"},
    {"latch",      "Latch",       K_ENUM,  0,   1,   0, NULL},
    /* 1 = choosing a Style also sends that style's sound: the guitar and the
     * amp of its first built-in preset, exactly as choosing that preset does
     * (guitar from tick, amp with the next note). Off: a style changes only
     * how the guitar is played. */
    {"style_snd",  "Style Sound", K_ENUM,  0,   1,   1, NULL},
    /* the song */
    {"tempo_src",  "Tempo From",  K_ENUM,  0,   1,   0, NULL},
    {"bpm",        "Tempo",       K_INT,  40, 240, 120, "bpm"},
    {"key",        "Key",         K_ENUM,  0,  13,   0, NULL},
    /* When a Style or Pattern change made while playing takes effect: the
     * same choices as dAVEBOx's Launch. Default 1-bar. */
    {"change_q",   "Change At",   K_ENUM,  0,   5,   5, NULL},
    /* Speed: the pattern's steps at /4 .. x4 their length, so a part written
     * in 8ths can run in 16ths. Each detent doubles or halves. */
    {"speed",      "Speed",       K_ENUM,  0,   4,   2, NULL},
    {"scale",      "Scale",       K_ENUM,  0,  N_SCALES,     0, NULL},   /* 0 Host, then kScaleOpts */
    /* the hands */
    {"stroke",     "Picking",     K_ENUM,  0,   3,   0, NULL},
    {"voicing",    "Low Voicing", K_ENUM,  0,   5,   0, NULL},
    {"voicing_hi", "High Voicing",K_ENUM,  0,   5,   0, NULL},
    {"voice_split","Voice Split", K_INT,   0, 127,  60, NULL},
    {"lift",       "Lift Chords", K_ENUM,  0,   1,   0, NULL},
    {"legato",     "Legato",      K_ENUM,  0,   1,   1, NULL},
    /* muting and length */
    {"mute_rule",  "Mute Rule",   K_ENUM,  0,   2,   0, NULL},
    {"mute_dep",   "Chug Depth",  K_INT,   0, 100,  55, "%"},
    {"accent",     "Accent Vel",  K_INT,   1, 127, 100, NULL},
    {"split",      "Mute Below",  K_INT,   0, 127,  52, NULL},
    {"ghost",      "Ghosts",      K_ENUM,  0,   1,   0, NULL},
    {"ghost_vel",  "Ghost Vel",   K_INT,   1, 127,  55, NULL},
    {"choke",      "Stab Length", K_INT,   0, 250,   0, "ms"},
    {"choke_on",   "Stab On",     K_ENUM,  0,   2,   0, NULL},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static const char *kModeOpts[]     = {"Off", "Shape", "Pattern"};
static const char *kOffOn[]        = {"Off", "On"};
static const char *kSwingOpts[]    = {"16ths", "8ths"};
static const char *kTempoOpts[]    = {"Host", "Manual"};
static const char *kChangeQOpts[]  = {"Now", "1/16", "1/8", "1/4", "1/2", "1-bar"};
static const int   kChangeQSteps[] = {1, 1, 2, 4, 8, 16};   /* in 16ths; the PLAYER plays 16ths, so Now = 1/16 */
static const char *kSpeedOpts[]    = {"/4", "/2", "x1", "x2", "x4"};
static const char *kKeyOpts[]      = {"Host", "Off", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const char *kVoicingOpts[]  = {"As Played", "Power 5", "Power 8", "Octave", "3rds", "6ths"};
static const char *kMuteRuleOpts[] = {"None", "Soft Muted", "Low Muted"};
static const char *kChokeOnOpts[]  = {"All", "Chords", "Upstrokes"};
static const char *kStrokeOpts[]   = {"Alternate", "Down Only", "Beat 8ths", "Beat 16ths"};
static const char *kStyleOpts[N_STYLES];

static int enum_opts(const char *key, const char *const **opts) {
    static const struct { const char *key; const char *const *opts; int n; } t[] = {
        {"mode", kModeOpts, 3}, {"style", kStyleOpts, N_STYLES}, {"pattern", kCodes, N_CODES},
        {"latch", kOffOn, 2}, {"style_snd", kOffOn, 2}, {"swing_on", kSwingOpts, 2},
        {"tempo_src", kTempoOpts, 2}, {"key", kKeyOpts, 14}, {"change_q", kChangeQOpts, 6}, {"speed", kSpeedOpts, 5}, {"scale", kScaleMenu, N_SCALES + 1},
        {"voicing", kVoicingOpts, 6}, {"voicing_hi", kVoicingOpts, 6}, {"lift", kOffOn, 2},
        {"legato", kOffOn, 2}, {"mute_rule", kMuteRuleOpts, 3}, {"ghost", kOffOn, 2}, {"choke_on", kChokeOnOpts, 3},
        {"stroke", kStrokeOpts, 4},
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) if (!strcmp(key, t[i].key)) { *opts = t[i].opts; return t[i].n; }
    *opts = NULL; return 0;
}
static int pidx(const char *key) {
    for (int i = 0; i < N_PARAMS; i++) if (!strcmp(PARAMS[i].key, key)) return i;
    return -1;
}

/* The feel Hatchet is told to play with, as overrides: the style's value
 * (kStyleBase + the style's own), the CC, and how a value becomes 0-127.
 * Legato is the one PLAYER also shows: it decides harmonized hammer-ons. */
enum Scale7 { V_PCT, V_ONOFF, V_ROLL, V_RATE, V_DELAY, V_RANGE };
static const struct { const char *key; int cc; Scale7 how; } kFeel[] = {
    {"strum_spd", CC_STRUM_SPEED, V_PCT},   {"vib", CC_VIBRATO, V_PCT},        {"drones", CC_DRONES, V_ONOFF},
    {"roll", CC_ROLL, V_ROLL},              {"ring", CC_RING, V_PCT},          {"vib_rate", CC_VIB_RATE, V_RATE},
    {"vib_dly", CC_VIB_DELAY, V_DELAY},     {"position", CC_POSITION, V_ONOFF}, {"strum_rng", CC_STRUM_RANGE, V_RANGE},
    {"up_rng", CC_UP_RANGE, V_ONOFF},       {"legato", CC_LEGATO, V_ONOFF},    {"handpos", CC_HAND_POS, V_ONOFF},
    {"strum", CC_STRUM, V_ONOFF},           {"vel_bite", 63, V_PCT},
    {"noise", 62, V_PCT},
};
#define N_FEEL ((int)(sizeof(kFeel) / sizeof(kFeel[0])))

/* A preset can carry the whole rig. The GUITAR settings go to Hatchet as
 * overrides from tick, like the feel. The AMP settings go to Hatchet AMP with
 * the next note after a preset loads: both hosts give an audio effect what a
 * MIDI effect returns when a note arrives (never what it sends from tick), so
 * the amp has changed before that note sounds. Saved in state as g_<key> and
 * a_<key>; not on PLAYER's pages (the knobs are Hatchet's and the amp's). */
static const struct { const char *key; int cc; int max; } kGuitar[] = {     /* value 0..max */
    {"pickup", 20, 10}, {"pickpos", 3, 100}, {"tone", 105, 100}, {"bright", 116, 100},
    {"loose", 117, 100}, {"strike", 118, 100},
};
#define N_GUITAR ((int)(sizeof(kGuitar) / sizeof(kGuitar[0])))
static const struct { const char *key; int cc; int lo, hi; } kAmp[] = {      /* value lo..hi */
    {"voice", 85, 0, 5}, {"gain", 86, 0, 100}, {"bass", 87, 0, 100}, {"mid", 89, 0, 100},
    {"treble", 90, 0, 100}, {"presence", 9, 0, 100}, {"cab", 14, 0, 7}, {"width", 15, 0, 100}, {"room", 16, 0, 100},
    {"level", 12, -24, 12},
};
#define N_AMP ((int)(sizeof(kAmp) / sizeof(kAmp[0])))
#define UNSET (-1000)
static int guitar_cc_value(int g, int v) { return kGuitar[g].max == 100 ? (v * 127 + 50) / 100 : v; }
static int amp_cc_value(int k, int v) {
    if (!strcmp(kAmp[k].key, "voice") || !strcmp(kAmp[k].key, "cab")) return v;
    return ((v - kAmp[k].lo) * 127 * 2 + (kAmp[k].hi - kAmp[k].lo)) / (2 * (kAmp[k].hi - kAmp[k].lo));
}
static int feel_value(int v, Scale7 how) {
    switch (how) {
        case V_PCT:   return (v * 127 + 50) / 100;
        case V_ONOFF: return v ? 127 : 0;
        case V_ROLL:  return (v * 127 + 75) / 150;
        case V_RATE:  return ((v - 2) * 127 + 3) / 7;
        case V_DELAY: return (v * 127 + 500) / 1000;
        case V_RANGE: return v == 0 ? 0 : (v == 1 ? 64 : 127);
    }
    return 0;
}

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
#define MAX_NOTES 12
#define QUEUE     32
#define VOICES     3      /* sounding notes one played note can become */

typedef struct { uint8_t on, note, vel; } ev_t;

typedef struct {
    int      value[N_PARAMS];
    int      mode_was;                        /* mode at the last tick, -1 before the first */
    int      channel;
    uint64_t now;                             /* frames since create                 */
    uint64_t relist_until;                    /* is_loading reads 1 until then (Style changed) */
    int      ref[128];                        /* note-ons sent per note and not yet released */
    /* Pattern */
    int      held[MAX_NOTES], nheld;          /* keys down now, ascending           */
    int      chord[MAX_NOTES], nchord;        /* what is being played (latched)     */
    int      playing;
    int      speed_was;                       /* Speed at the last pattern tick       */
    int64_t  next_step;                       /* absolute 16th index of the next hit */
    double   free_beat;                       /* own clock when no transport runs   */
    double   last_beat;
    /* Shape */
    ev_t     queue[QUEUE]; int nqueue;        /* notes in, waiting for the block    */
    int      out_of[128][VOICES], nout[128];  /* what each played note sounds as    */
    uint64_t onset[128];                      /* frame each held played note began  */
    int      down[MAX_NOTES], ndown;          /* played notes held, in press order  */
    int      group_active; uint64_t group_start;
    int      next_up;
    uint64_t idle_since;
    int      slide_from;                      /* the last pattern hit was a '/': the next slides from it */
    /* the feel the style sends Hatchet, and what is still to send */
    int      feel[16];
    uint32_t feel_dirty;
    /* the rig a preset carries (UNSET where it does not say) */
    int      guitar[8], amp[12];
    uint32_t guitar_dirty;
    int      amp_pending;                     /* send the amp settings with the next note */
    int      preset;                          /* the built-in preset last loaded, -1 none */
    int      play_g;                          /* the pattern PLAYING (kPatterns index): a new
                                                 Style or Pattern takes over at the next bar */
    /* key */
    int      root, steps;                     /* -1 = no key / no seven-note scale  */
    int      info_tick;
    uint32_t rng;
} player_t;

static int val(const player_t *p, const char *key) { return p->value[pidx(key)]; }

static float rnd01(player_t *p) {
    uint32_t x = p->rng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; p->rng = x;
    return (float)(x >> 8) / 16777216.0f;
}

static void set_value(player_t *p, int i, int v);

static int feel_index(const char *key) {
    for (int f = 0; f < N_FEEL; f++) if (!strcmp(kFeel[f].key, key)) return f;
    return -1;
}
static int feel_get(const player_t *p, int f) {
    return !strcmp(kFeel[f].key, "legato") ? val(p, "legato") : p->feel[f];
}

static void apply_style(player_t *p, int style) {
    if (style < 0 || style >= N_STYLES || !kStyles[style].set) return;   /* Custom */
    for (int pass = 0; pass < 2; pass++) {
        const char *s = pass ? kStyles[style].set : kStyleBase;
        while (*s) {
            while (*s == ' ') s++;
            char key[24]; int k = 0;
            while (*s && *s != '=' && k < 23) key[k++] = *s++;
            key[k] = 0;
            if (*s != '=') break;
            int v = atoi(++s);
            while (*s && *s != ' ') s++;
            int i = pidx(key), f = feel_index(key);
            if (i >= 0) set_value(p, i, v);
            else if (f >= 0) { p->feel[f] = v; p->feel_dirty |= 1u << f; }
        }
    }
}

/* Style Sound: the guitar and amp of the style's first built-in preset, as
 * that preset would set them (guitar from tick, amp with the next note). A
 * style with no preset of its own (Natural, Literal, Custom…) sends nothing. */
static void style_sound(player_t *p, int style) {
    if (style < 0 || style >= N_STYLES) return;
    char sty[48]; snprintf(sty, sizeof sty, "\"sty\":\"%s\"", kStyles[style].name);
    for (int j = 0; j < N_PRESETS; j++) {
        const char *st = kPresets[j].state;
        if (!strstr(st, sty)) continue;
        for (int g = 0; g < N_GUITAR; g++) {
            char k[24]; snprintf(k, sizeof k, "\"g_%s\":", kGuitar[g].key);
            const char *q = strstr(st, k);
            if (q) { p->guitar[g] = atoi(q + strlen(k)); p->guitar_dirty |= 1u << g; }
        }
        int any = 0;
        for (int a = 0; a < N_AMP; a++) {
            char k[24]; snprintf(k, sizeof k, "\"a_%s\":", kAmp[a].key);
            const char *q = strstr(st, k);
            if (q) { p->amp[a] = atoi(q + strlen(k)); any = 1; }
        }
        if (any) p->amp_pending = 1;
        return;
    }
}

static void set_value(player_t *p, int i, int v) {
    const param_def_t *d = &PARAMS[i];
    if (!strcmp(d->key, "pattern")) {
        /* Any of the sixteen is kept as set, even one the style lacks (2D
         * where groove 2 has A-C, or a 4th groove): that one is empty and
         * rests (play_g). It used to be stepped past and wrapped to 1A. */
        if (v < 0) v = 0;
        if (v > N_CODES - 1) v = N_CODES - 1;
    }
    if (v < d->min) v = d->min;
    if (v > d->max) v = d->max;
    p->value[i] = v;
    int f = feel_index(d->key);
    if (f >= 0) p->feel_dirty |= 1u << f;
    if (!strcmp(d->key, "style")) {
        /* a style brings its settings, its feel, and its first pattern. Its
         * Groove list is its own, so report "loading" briefly: the hosts
         * re-read option lists on the 1 -> 0 edge (polled every 8 UI ticks). */
        p->relist_until = p->now + 18000;
        apply_style(p, v);
        set_value(p, pidx("pattern"), 0);
        /* A saved set or a preset restores its own sound right after this. */
        if (val(p, "style_snd")) style_sound(p, v);
    }
    if (!strcmp(d->key, "pattern")) {
        /* a pattern brings its swing (still editable) */
        int g = play_g(val(p, "style"), v);
        if (g >= 0) {
            p->value[pidx("swing")] = abs(kPatterns[g].swing);
            p->value[pidx("swing_on")] = kPatterns[g].swing < 0 ? 1 : 0;
        }
    }
}

/* ---- the song: key and tempo ---- */
static void read_key(player_t *p) {
    int key = val(p, "key"), scale = val(p, "scale");
    p->root = -1; p->steps = -1;
    if (key == 1) return;                                       /* Off */
    /* Key and Scale each follow the host (Host) or are fixed. Host: Move's set
     * (stock Schwung), or dAVEBOx's, through the same record. Not provided: no
     * key, and harmonies use parallel intervals. */
    move_info_t mi;
    int host = (key == 0 || scale == 0) && move_info_read(&mi) && mi.valid;
    int root = key >= 2 ? key - 2 : (host && mi.root_note >= 0 && mi.root_note <= 11 ? mi.root_note : -1);
    if (root < 0) return;
    int steps = scale >= 1 ? kScaleParent[scale - 1] : (host && mi.scale[0] ? scale_by_name(mi.scale) : -1);
    if (key == 0 && scale == 0 && steps < 0) return;            /* the host's scale has no seven notes */
    /* A key set by hand with Scale Host and no scale from the host: Major, the
     * Scale knob's own default before it had Host. */
    if (scale == 0 && steps < 0 && !(host && mi.scale[0])) steps = 0;
    p->root = root; p->steps = steps;
}

static double tempo(const player_t *p) {
    if (val(p, "tempo_src") == 0 && g_host && g_host->get_bpm) {
        float b = g_host->get_bpm();
        if (b > 20.0f && b < 400.0f) return b;
    }
    return val(p, "bpm");
}

/* ---- output ---- */
typedef struct { uint8_t (*msgs)[3]; int *lens; int n, max; } out_t;
static int emit(out_t *o, uint8_t a, uint8_t b, uint8_t c) {
    if (o->n >= o->max) return 0;
    o->msgs[o->n][0] = a; o->msgs[o->n][1] = b; o->msgs[o->n][2] = c; o->lens[o->n] = 3; o->n++;
    return 1;
}
static void cc(player_t *p, out_t *o, int num, int v) { emit(o, (uint8_t)(0xB0 | p->channel), (uint8_t)num, (uint8_t)v); }
static void sound_on(player_t *p, out_t *o, int n, int v) {
    if (n < 0 || n > 127) return;
    if (!emit(o, (uint8_t)(0x90 | p->channel), (uint8_t)n, (uint8_t)v)) return;   /* not sent: not owed an off */
    p->ref[n]++;
}
static void sound_off(player_t *p, out_t *o, int n) {             /* one owner lets go */
    if (n < 0 || n > 127 || p->ref[n] <= 0) return;
    if (--p->ref[n] == 0) emit(o, (uint8_t)(0x80 | p->channel), (uint8_t)n, 0);
}
static void release_note(player_t *p, out_t *o, int n) {          /* every owner */
    if (n < 0 || n > 127 || p->ref[n] <= 0) return;
    p->ref[n] = 0; emit(o, (uint8_t)(0x80 | p->channel), (uint8_t)n, 0);
}
static void release_all(player_t *p, out_t *o) {
    for (int n = 0; n < 128; n++) release_note(p, o, n);
}
static int mute_cc(const player_t *p) { int v = (val(p, "mute_dep") * 127 + 50) / 100; return v < 1 ? 1 : v; }

/* ======================================================================== *
 *  Shape: the guitarist's hands on what you play
 * ======================================================================== */
static int floordiv(int x, int d) { return x >= 0 ? x / d : -((-x + d - 1) / d); }

/* `steps` scale degrees away from `note` in the song's key (+2 is a third up,
 * -5 a sixth down). A note outside the scale keeps its chromatic offset. With
 * no key: the parallel intervals a player reaches for without thinking — a
 * major third up, a minor sixth down. */
static int diatonic(const player_t *p, int note, int steps) {
    if (p->root < 0 || p->steps < 0) return note + (steps == 2 ? 4 : steps == -5 ? -8 : 0);
    const int *sc = kSteps[p->steps];
    int rel = note - p->root;
    int oct = floordiv(rel, 12), pc = rel - oct * 12, d = 0;
    for (int i = 0; i < 7; i++) if (sc[i] <= pc) d = i;
    int t = d + steps, toct = floordiv(t, 7);
    return p->root + (oct + toct) * 12 + sc[t - toct * 7] + (pc - sc[d]);
}

/* What a guitarist in the style frets for ONE played note: below Voice Split
 * the Low Voicing, at or above it the High Voicing. Returns the played note
 * first, then what it adds. */
static int voice_notes(const player_t *p, int note, int out[VOICES]) {
    int v = (note < val(p, "voice_split")) ? val(p, "voicing") : val(p, "voicing_hi");
    int m = 0;
    out[m++] = note;
    int add[2], n = 0;
    if (v == 1) add[n++] = note + 7;
    if (v == 2) { add[n++] = note + 7; add[n++] = note + 12; }
    if (v == 3) add[n++] = note + 12;
    if (v == 4) add[n++] = diatonic(p, note, 2);
    if (v == 5) add[n++] = diatonic(p, note, -5);
    for (int i = 0; i < n; i++) if (add[i] != note && add[i] >= 38 && add[i] <= 88) out[m++] = add[i];
    return m;
}

/* Which way the pick goes for a new stroke.
 *   Alternate   single notes alternate; strums follow the beat in 8ths
 *   Down Only   every stroke down
 *   Beat 8ths   both follow an 8th-note pendulum: down on the beat, up on "and"
 *   Beat 16ths  both follow a 16th-note pendulum (funk, soul, jangle)
 * "Follow the beat" needs the transport; with it stopped, strokes alternate
 * while you keep playing and start down after a rest. */
static int stroke_up(player_t *p, int chord) {
    int mode = val(p, "stroke");
    if (mode == 1) { p->next_up = 0; return 0; }
    double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
    int per_beat = (mode == 3) ? 4 : 2;
    int follow = bp >= 0.0 && (mode >= 2 || chord);
    int up = follow ? fmod(bp * per_beat + 0.25, 2.0) >= 1.0 : p->next_up;
    p->next_up = !up;
    return up;
}

static void drop_down(player_t *p, int note) {
    for (int i = 0; i < p->ndown; i++)
        if (p->down[i] == note) { memmove(&p->down[i], &p->down[i + 1], sizeof(int) * (size_t)(p->ndown - i - 1)); p->ndown--; return; }
}

/* The per-note values Hatchet latches (CC 102, CC 31): sent only when they
 * change within a block. */
typedef struct { int mute, ghost; } latch_t;

static void shape_note_on(player_t *p, out_t *o, int note, int vel, int batch_ons, latch_t *lt) {
    uint64_t window = (uint64_t)(GROUP_MS * FRAMES_PER_MS);
    int in_group = p->group_active && p->now - p->group_start <= window;
    int chord = batch_ons >= 2 || in_group;
    if (p->nout[note]) {                              /* pressed again without a release */
        for (int i = 0; i < p->nout[note]; i++) sound_off(p, o, p->out_of[note][i]);
        p->nout[note] = 0; drop_down(p, note);
    }

    int out[VOICES], n;
    if (chord) {
        /* Lift Chords: a chord played low on the pads is fretted up the neck,
         * where new wave and soul players put their partial chords. */
        int to = note;
        if (val(p, "lift")) while (to < 59 && to + 12 <= 88) to += 12;
        out[0] = to; n = 1;
    } else {
        n = voice_notes(p, note, out);
    }

    /* Legato: a lone note pressed while exactly one played note is still held
     * (and was not just pressed with it) is fretted from it — the played note
     * AND each note of its voicing on its own string, so a harmonized line
     * hammers and slides as one hand. */
    if (!chord && val(p, "legato") && p->ndown == 1) {
        int prev = p->down[0];
        if (p->now - p->onset[prev] >= window && p->nout[prev] == n) {
            int ok = 1;
            int a[VOICES], b[VOICES];
            for (int i = 0; i < n; i++) { a[i] = p->out_of[prev][i]; b[i] = out[i]; }
            for (int i = 1; i < n; i++) for (int j = i; j > 0 && a[j] < a[j - 1]; j--) { int t = a[j]; a[j] = a[j - 1]; a[j - 1] = t; }
            for (int i = 1; i < n; i++) for (int j = i; j > 0 && b[j] < b[j - 1]; j--) { int t = b[j]; b[j] = b[j - 1]; b[j - 1] = t; }
            for (int i = 0; i < n; i++) if (a[i] == b[i] || abs(a[i] - b[i]) > SLIDE_MAX) ok = 0;
            if (ok) {
                for (int i = 0; i < n; i++) {
                    cc(p, o, CC_LEGATO_FROM, a[i]);
                    sound_on(p, o, b[i], vel);
                    p->out_of[note][i] = b[i];
                }
                p->nout[note] = n;
                p->onset[note] = p->now;
                if (p->ndown < MAX_NOTES) p->down[p->ndown++] = note;
                return;
            }
        }
    }

    /* A pick. The first note of a stroke decides its direction and choke. */
    if (!in_group) {
        p->group_active = 1; p->group_start = p->now;
        int up = stroke_up(p, chord);
        cc(p, o, CC_NEXT_STROKE, up ? 127 : 1);
        int ch = val(p, "choke"), on = val(p, "choke_on");
        if (ch > 0) cc(p, o, CC_NEXT_CHOKE, (on == 0 || (on == 1 && chord) || (on == 2 && up)) ? (ch + 1) / 2 : 0);
    }
    /* The style's rules, decided from how THIS note was played. */
    int accent = vel >= val(p, "accent");
    int rule = val(p, "mute_rule");
    int muted = (rule == 1 && !accent) || (rule == 2 && !accent && note < val(p, "split"));
    int mute = muted ? mute_cc(p) : 0;
    int ghost = val(p, "ghost") && vel < val(p, "ghost_vel");
    if (mute != lt->mute) { cc(p, o, CC_NOTE_MUTE, mute); lt->mute = mute; }
    if (ghost != lt->ghost) { cc(p, o, CC_NEXT_GHOST, ghost ? 127 : 0); lt->ghost = ghost; }
    for (int i = 0; i < n; i++) { sound_on(p, o, out[i], vel); p->out_of[note][i] = out[i]; }
    p->nout[note] = n;
    p->onset[note] = p->now;
    if (p->ndown < MAX_NOTES) p->down[p->ndown++] = note;
}

static void shape_note_off(player_t *p, out_t *o, int note) {
    for (int i = 0; i < p->nout[note]; i++) sound_off(p, o, p->out_of[note][i]);
    p->nout[note] = 0;
    drop_down(p, note);
}

/* The notes that came in since the last block, in order. Each note's messages
 * go out whole or wait for the next block, so a block never ends between a
 * per-note CC and the note it is for. */
static void shape_tick(player_t *p, out_t *o) {
    int ons = 0;
    for (int i = 0; i < p->nqueue; i++) ons += p->queue[i].on;
    latch_t lt = {-1, 0};      /* the first note of a block always says its mute */
    int done = 0;
    for (; done < p->nqueue; done++) {
        if (o->max - o->n < 12) break;               /* the worst case for one note */
        const ev_t *e = &p->queue[done];
        if (e->on) shape_note_on(p, o, e->note, e->vel, ons, &lt);
        else shape_note_off(p, o, e->note);
    }
    memmove(p->queue, p->queue + done, sizeof(ev_t) * (size_t)(p->nqueue - done));
    p->nqueue -= done;
    if (p->ndown == 0) { if (!p->idle_since) p->idle_since = p->now; }
    else p->idle_since = 0;
    if (p->idle_since && p->now - p->idle_since >= (uint64_t)(ALT_RESET_MS * FRAMES_PER_MS)) p->next_up = 0;
}

/* ======================================================================== *
 *  Pattern: a guitarist playing a part over the chord you hold
 * ======================================================================== */
static void sort_notes(int *v, int n);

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

    /* Patterns say what is muted (m, ! @ # $); a strum is open. (Section —
     * Verse muting every strum — retired 2026-10-15: the grooves do it now.) */
    const int verse = 0;
    /* The style's hand on the chord, as in Shape: a lone held note is voiced
     * (Power 5 holds as a power chord), a chord can be lifted up the neck. */
    int c[MAX_NOTES], n = 0;
    if (p->nchord == 1) n = voice_notes(p, p->chord[0], c);
    else for (int i = 0; i < p->nchord; i++) {
        int to = p->chord[i];
        if (val(p, "lift")) while (to < 59 && to + 12 <= 88) to += 12;
        c[n++] = to;
    }
    sort_notes(c, n);

    /* muted single notes (shifted digits): one chord tone, short and palm-muted,
     * the line before it stopped — JB and Nile single-note figures */
    const char *mutedTones = "!@#$%^";
    if (t && strchr(mutedTones, t)) {
        int k = (int)(strchr(mutedTones, t) - mutedTones);
        int note = c[k % n] + 12 * (k / n);
        release_all(p, o);
        p->slide_from = 0;
        cc(p, o, CC_NEXT_STROKE, (step & 1) ? 127 : 1);
        cc(p, o, CC_NOTE_MUTE, mute_cc(p));
        sound_on(p, o, note, vel_of(p, (step % 4 == 0) ? 104 : 92));
        return;
    }
    /* slide in: the top-3 grip a fret below, picked; the next hit slides up
     * into the chord on the same strings (fretted, not picked) */
    if (t == '/') {
        int lo = n > 3 ? n - 3 : 0;
        release_all(p, o);
        cc(p, o, CC_NEXT_STROKE, 1);
        cc(p, o, CC_NEXT_RANGE, RANGE_HIGH);
        cc(p, o, CC_NOTE_MUTE, 0);
        for (int i = lo; i < n; i++) sound_on(p, o, c[i] - 1, vel_of(p, 100));
        p->slide_from = 1;
        return;
    }

    if (t >= '1' && t <= '6') {                      /* arpeggio: one chord tone, the others ring on */
        int k = t - '1';
        int note = c[k % n] + 12 * (k / n);
        release_note(p, o, note);
        cc(p, o, CC_NEXT_STROKE, (step & 1) ? 127 : 1);
        cc(p, o, CC_NOTE_MUTE, verse ? mute_cc(p) : 0);
        sound_on(p, o, note, vel_of(p, (step % 4 == 0) ? 104 : 92));
        return;
    }
    if (t == 'b') {                                  /* the bass note alone */
        release_all(p, o);
        cc(p, o, CC_NEXT_STROKE, 1);
        cc(p, o, CC_NOTE_MUTE, 0);
        sound_on(p, o, c[0], vel_of(p, 104));
        return;
    }

    int up = (t == 'U' || t == 'u' || t == 'K' || t == 'k' || t == 'Y' || t == 'y');
    int lo = 0, hi = n;                              /* which chord notes this hit takes */
    int range = -1, muted = verse, ghost = 0, base = weak ? 88 : 116;
    switch (t) {
        case 'H': case 'h': case 'K': case 'k': range = RANGE_HIGH; if (n > 4) lo = n - 4; break;
        case 'T': case 't': case 'Y': case 'y': range = RANGE_HIGH; if (n > 3) lo = n - 3; muted = 0; break;   /* the top-3 "chank" */
        case 'M': range = RANGE_LOW; if (n > 3) hi = 3; muted = 0; base = 120; break;
        case 'm': range = RANGE_LOW; if (n > 3) hi = 3; muted = 1; base = 100; break;
        case 'x': ghost = 1; muted = 0; base = 70; break;
        default: break;
    }
    if (p->slide_from) {
        /* arriving from '/': each note whose fret-below is still sounding is
         * slid into on its string (CC 103); the rest are picked. The old notes
         * are let go after — Hatchet holds that release until the slide. */
        p->slide_from = 0;
        int slid[MAX_NOTES], ns = 0;
        cc(p, o, CC_NEXT_STROKE, up ? 127 : 1);
        if (range >= 0) cc(p, o, CC_NEXT_RANGE, range);
        cc(p, o, CC_NOTE_MUTE, 0);
        for (int i = lo; i < hi; i++) {
            if (c[i] - 1 >= 0 && p->ref[c[i] - 1] > 0) { cc(p, o, CC_LEGATO_FROM, c[i] - 1); slid[ns++] = c[i] - 1; }
            sound_on(p, o, c[i], vel_of(p, base));
        }
        for (int i = 0; i < ns; i++) release_note(p, o, slid[i]);
        for (int k = 0; k < 128; k++) {                /* anything else from before stops */
            int keep = 0; for (int i = lo; i < hi; i++) if (c[i] == k) keep = 1;
            if (!keep && p->ref[k] > 0) release_note(p, o, k);
        }
        return;
    }
    release_all(p, o);
    cc(p, o, CC_NEXT_STROKE, up ? 127 : 1);
    if (range >= 0) cc(p, o, CC_NEXT_RANGE, range);
    cc(p, o, CC_NOTE_MUTE, muted ? mute_cc(p) : 0);
    if (ghost) cc(p, o, CC_NEXT_GHOST, 127);
    for (int i = lo; i < hi; i++) sound_on(p, o, c[i], vel_of(p, base));
}

/* Where step k falls, in beats. Swing pushes the off-beats late: the off-16ths
 * (up to half a 16th), or with Swing On = 8ths the off-eighths (up to three
 * quarters of a 16th; 66% is a triplet shuffle). */
static double sixteenth_time(const player_t *p, int64_t k) {
    double t = (double)k * 0.25, sw = (double)val(p, "swing") / 100.0;
    if (val(p, "swing_on") == 1) { if (k % 4 == 2) t += sw * 0.25; }
    else if (k & 1) t += sw * 0.125;
    return t;
}

/* Speed as a power of two: -2 (/4) .. 2 (x4). A step is a 16th / 2^e. */
static int speed_e(const player_t *p) { return val(p, "speed") - 2; }
static double steps_per_beat(const player_t *p) { return ldexp(4.0, speed_e(p)); }

/* Where pattern step k falls, in beats, at Speed. Swing stays on the song's
 * 16ths and 8ths whatever the Speed: a step that lands on a 16th takes that
 * 16th's place, and a step between two (x2, x4) sits evenly between them. */
static double step_time(const player_t *p, int64_t k) {
    const int e = speed_e(p);
    if (e <= 0) return sixteenth_time(p, k << -e);
    const int64_t n = k >> e, f = k & ((1 << e) - 1);
    const double a = sixteenth_time(p, n);
    return f ? a + (sixteenth_time(p, n + 1) - a) * (double)f / (double)(1 << e) : a;
}

static void pattern_tick(player_t *p, out_t *o, int frames, double sr) {
    double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
    int transport = bp >= 0.0;
    double step_beats = frames / sr * tempo(p) / 60.0;

    if (p->nchord == 0) {                             /* hands off: stop, let go of everything */
        if (p->playing) { release_all(p, o); p->playing = 0; }
        if (!transport) p->free_beat += step_beats;
        return;
    }
    if (!p->playing) {
        /* With the transport running the pattern stays on the bar and picks up
         * at the next 16th; without it, it starts from its top on the press. */
        p->playing = 1;
        p->play_g = play_g(val(p, "style"), val(p, "pattern"));   /* a new start takes the new pattern at once */
        p->speed_was = val(p, "speed");
        if (transport) p->next_step = (int64_t)ceil(bp * steps_per_beat(p) - 1e-9);
        else { p->free_beat = 0.0; p->next_step = 0; }
    }
    double now = transport ? bp : p->free_beat;
    if (val(p, "speed") != p->speed_was) {            /* a new Speed: the next step on its grid */
        p->speed_was = val(p, "speed");
        p->next_step = (int64_t)ceil(now * steps_per_beat(p) - 1e-9);
    }
    if (transport && (now < p->last_beat - 0.01 || now > step_time(p, p->next_step) + 1.0))
        p->next_step = (int64_t)ceil(now * steps_per_beat(p) - 1e-9);   /* the transport jumped: rejoin it */
    p->last_beat = now;

    /* Change At: a Style or Pattern change made while playing waits for the
     * next boundary (default the bar line, as a clip launch does). One that
     * arrives in a boundary's first 16th — its first hit played, nothing after
     * it yet — belongs to THAT boundary. A host writes automation between
     * blocks, and dAVEBOx renders its sequencer after every chain in the block:
     * a point on the line arrives just after this tick crossed it, and without
     * this it plays a whole unit late. */
    /* in steps: Change At counts the song's 16ths, whatever the Speed */
    const int q16 = kChangeQSteps[val(p, "change_q")], se = speed_e(p);
    const int q = se >= 0 ? q16 << se : ((q16 >> -se) > 0 ? q16 >> -se : 1);
    if (q > 1 && (p->next_step % q) == 1) p->play_g = play_g(val(p, "style"), val(p, "pattern"));

    int guard = 0;
    while (step_time(p, p->next_step) <= now + 1e-9 && guard++ < 4) {
        if ((p->next_step % q) == 0) p->play_g = play_g(val(p, "style"), val(p, "pattern"));
        if (p->play_g < 0) {
            /* An empty code: a bar of rest. Lets go of what was ringing. */
            release_all(p, o);                        /* sends nothing if nothing rings */
            p->next_step++;
            continue;
        }
        const char *steps = kPatterns[p->play_g].steps;
        int len = (int)strlen(steps);
        char t = steps[p->next_step % len];
        if (t == '.' && val(p, "intensity") > 50 && (p->next_step & 1) && strchr("DUdu", steps[(p->next_step + len - 1) % len])
            && rnd01(p) < (val(p, "intensity") - 50) / 100.0f)
            t = 'u';                                  /* a busier hand fills the upstroke */
        play_token(p, o, t, p->next_step);
        p->next_step++;
    }
    if (!transport) p->free_beat += step_beats;
}

/* ======================================================================== *
 *  API
 * ======================================================================== */
static void *create_instance(const char *module_dir, const char *config_json) {
    (void)module_dir; (void)config_json;
    player_t *p = new (std::nothrow) player_t();
    if (!p) return NULL;
    for (int i = 0; i < N_STYLES; i++) kStyleOpts[i] = kStyles[i].name;
    resolve_pattern_styles();
    memset(p, 0, sizeof *p);
    for (int i = 0; i < N_PARAMS; i++) p->value[i] = PARAMS[i].def;
    /* Natural: its settings, feel and first pattern — but not its SOUND. A
     * new PLAYER must not retune the guitar and amp it was put in front of;
     * Style Sound answers a style the user chooses. */
    p->value[pidx("style_snd")] = 0;
    set_value(p, pidx("style"), 0);
    p->value[pidx("style_snd")] = PARAMS[pidx("style_snd")].def;
    p->mode_was = -1;
    p->last_beat = -1.0;
    p->feel_dirty = (1u << N_FEEL) - 1;
    for (int g = 0; g < N_GUITAR; g++) p->guitar[g] = UNSET;
    for (int k = 0; k < N_AMP; k++) p->amp[k] = UNSET;
    p->preset = -1;
    p->rng = 0x2545F491u;
    read_key(p);              /* the first host read here, not on the audio thread */
    return p;
}
static void destroy_instance(void *inst) { delete (player_t *)inst; }

static void sort_notes(int *v, int n) {
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { int t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
}

static int process_midi(void *inst, const uint8_t *in, int len, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    if (!p || len < 1 || max_out < 1) return 0;
    uint8_t st = in[0] & 0xF0;
    int is_note = (st == 0x90 || st == 0x80) && len >= 3;
    int mode = val(p, "mode");
    if (mode == 0 || !is_note) {                       /* Off, or not a note: pass it through */
        for (int i = 0; i < len && i < 3; i++) out_msgs[0][i] = in[i];
        out_lens[0] = len;
        return 1;
    }
    p->channel = in[0] & 0x0F;
    int note = in[1], on = (st == 0x90 && in[2] > 0);
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (on && p->amp_pending) {                     /* the amp a preset set: reaches Hatchet AMP from here, not from tick */
        for (int k = 0; k < N_AMP; k++)
            if (p->amp[k] != UNSET) cc(p, &o, kAmp[k].cc, amp_cc_value(k, p->amp[k]));
        p->amp_pending = 0;
    }
    if (mode == 1) {                                   /* Shape: played at the next block, with the rest of its chord */
        if (p->nqueue < QUEUE) p->queue[p->nqueue++] = (ev_t){(uint8_t)on, (uint8_t)note, in[2]};
        return o.n;
    }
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
    return o.n;   /* notes are the player's to play, not passed on (amp settings may be) */
}

static int tick(void *inst, int frames, int sample_rate, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (!p) return 0;
    double sr = sample_rate > 0 ? sample_rate : 44100;
    int mode = val(p, "mode");

    if (mode != p->mode_was) {
        /* Changing mode lets go of whatever the last one was playing. Off
         * hands Hatchet its own settings back; anything else sends the feel. */
        if (p->mode_was >= 0) {
            release_all(p, &o);
            memset(p->nout, 0, sizeof p->nout); p->ndown = 0; p->nqueue = 0;
            p->nheld = p->nchord = 0; p->playing = 0;
        }
        if (mode == 0) { if (p->mode_was >= 0) cc(p, &o, CC_CLEAR_FEEL, 0); }
        else { p->feel_dirty = (1u << N_FEEL) - 1; p->guitar_dirty = (1u << N_GUITAR) - 1; }
        p->mode_was = mode;
    }
    if (++p->info_tick >= 32) { p->info_tick = 0; read_key(p); }   /* ~10 times a second */

    if (mode == 1) shape_tick(p, &o);
    if (mode == 2) pattern_tick(p, &o, frames, sr);

    /* The guitar a preset set, then the feel, with whatever room the notes left. */
    for (int g = 0; mode != 0 && p->guitar_dirty && g < N_GUITAR && o.n < o.max; g++)
        if (p->guitar_dirty & (1u << g)) {
            if (p->guitar[g] != UNSET) cc(p, &o, kGuitar[g].cc, guitar_cc_value(g, p->guitar[g]));
            p->guitar_dirty &= ~(1u << g);
        }
    for (int f = 0; mode != 0 && p->feel_dirty && f < N_FEEL && o.n < o.max; f++)
        if (p->feel_dirty & (1u << f)) {
            cc(p, &o, kFeel[f].cc, feel_value(feel_get(p, f), kFeel[f].how));
            p->feel_dirty &= ~(1u << f);
        }
    p->now += (uint64_t)frames;
    return o.n;
}

/* ---- parameters / hierarchy ---- */
/* One label for the pair, and one picture (canvas.js, custom:hatchetpattern):
 * Pattern's cell says PATTRN (PATTERN does not fit a cell), the next says
 * nothing -- " " is a declared short_name that draws blank, "" falls back. */
static const char *kPatternViz = "\"short_name\":\"Pattrn\",\"viz\":{\"group\":\"pattern\",\"role\":\"code\",\"kind\":\"custom:hatchetpattern\"}";
static const char *kGrooveViz  = "\"short_name\":\" \",\"viz\":{\"group\":\"pattern\",\"role\":\"name\"}";
static int param_json(const player_t *p, char *buf, int len, int i) {
    const param_def_t *d = &PARAMS[i];
    (void)p;
    if (!strcmp(d->key, "pattern")) {
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int c = 0; c < N_CODES && n < len; c++) n += snprintf(buf + n, len - n, "%s\"%s\"", c ? "," : "", kCodes[c]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":0,%s}", kPatternViz);
        return n;
    }
    if (d->kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(d->key, &opts);
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int k = 0; k < no && n < len; k++) n += snprintf(buf + n, len - n, "%s\"%s\"", k ? "," : "", opts[k]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":%d}", d->def);
        return n;
    }
    return snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d,\"step\":1%s%s%s}",
                    d->key, d->name, d->min, d->max, d->def, d->unit ? ",\"unit\":\"" : "", d->unit ? d->unit : "", d->unit ? "\"" : "");
}
/* Groove (named Pattern on screen): the style's own patterns by full name, a
 * second way to choose what Pattern chooses. Not a parameter of its own (it
 * is not saved; Style and Pattern are). */
static int groove_json(const player_t *p, char *buf, int len) {
    int n = snprintf(buf, len, "{\"key\":\"groove\",\"name\":\"Pattern\",\"type\":\"enum\",\"options\":[");
    for (int c = 0, k = 0; c < N_CODES && n < len; c++) {
        int g = find_code(val(p, "style"), c);
        if (g >= 0) n += snprintf(buf + n, len - n, "%s\"%s\"", k++ ? "," : "", kPatterns[g].name);
    }
    if (n < len) n += snprintf(buf + n, len - n, "],\"default\":0,%s}", kGrooveViz);
    return n;
}

static int build_params_json(const player_t *p, char *buf, int len) {
    int n = snprintf(buf, len, "[");
    for (int i = 0; i < N_PARAMS && n < len - 1024; i++) {
        if (i) n += snprintf(buf + n, len - n, ",");
        n += param_json(p, buf + n, len - n, i);
        if (!strcmp(PARAMS[i].key, "pattern")) { n += snprintf(buf + n, len - n, ","); n += groove_json(p, buf + n, len - n); }
    }
    n += snprintf(buf + n, len - n, "]");
    return n;
}

/* Pages. Each parameter is on exactly one page, typed, so the host's table
 * (built from every level) has each once. */
static const struct { const char *id, *name; const char *keys[9]; } kPages[] = {
    {"root",   "Hatchet PLAYER", {"mode", "style", "pattern", "groove", "intensity", "swing", "style_snd", "latch", NULL}},
    {"song",   "Song",           {"tempo_src", "bpm", "key", "scale", "swing_on", "change_q", "speed", NULL}},
    {"hands",  "Hands",          {"stroke", "voicing", "voicing_hi", "voice_split", "lift", "legato", "humanize", NULL}},
    {"mute",   "Muting",         {"mute_rule", "mute_dep", "accent", "split", "ghost", "ghost_vel", "choke", "choke_on", NULL}},
};
#define N_PAGES ((int)(sizeof(kPages) / sizeof(kPages[0])))

static int build_hierarchy(const player_t *p, char *buf, int len) {
    /* The built-in presets are on ROOT, so they are the first page: a level
     * that carries list_param / count_param is planned as its preset browser
     * first and its knobs after, and root is planned first. (They were a
     * level of their own, reached from root's menu: a page further in.) */
    int n = snprintf(buf, len, "{\"modes\":null,\"levels\":{");
    for (int g = 0; g < N_PAGES && n < len - 2048; g++) {
        n += snprintf(buf + n, len - n, "%s\"%s\":{\"%s\":\"%s\",%s\"params\":[", g ? "," : "", kPages[g].id,
                      g ? "name" : "label", kPages[g].name,
                      g ? "" : "\"list_param\":\"preset\",\"count_param\":\"preset_count\",\"name_param\":\"preset_name\",");
        int k = 0;
        for (; kPages[g].keys[k]; k++) {
            if (k) n += snprintf(buf + n, len - n, ",");
            if (!strcmp(kPages[g].keys[k], "groove")) n += groove_json(p, buf + n, len - n);
            else n += param_json(p, buf + n, len - n, pidx(kPages[g].keys[k]));
        }
        if (g == 0) {
            for (int s = 1; s < N_PAGES; s++)
                n += snprintf(buf + n, len - n, ",{\"level\":\"%s\",\"label\":\"%s\"}", kPages[s].id, kPages[s].name);
        }
        n += snprintf(buf + n, len - n, "],\"knobs\":[");
        for (int j = 0; j < k && j < 8; j++) n += snprintf(buf + n, len - n, "%s\"%s\"", j ? "," : "", kPages[g].keys[j]);
        n += snprintf(buf + n, len - n, "]}");
    }
    n += snprintf(buf + n, len - n, "}}");
    return n;
}

/* A pattern by name: one of the current style's ("1A Gallop"), or any
 * style's full "Style: 1A Gallop", or a name from before the library
 * ("Maiden Gallop") — those also choose its style. Returns 1 if found. */
static int choose_pattern(player_t *p, int style, const char *name) {
    int c = code_of(name);
    if (c < 0 && strlen(name) == 2) for (int k = 0; k < N_CODES; k++) if (!strcmp(name, kCodes[k])) c = k;   /* a bare code */
    if (c < 0) return 0;
    int g = find_code(style, c);
    /* A bare code may be an empty one (a saved set can hold it); a full name
     * must be one of this style's. */
    if (strlen(name) > 2 && (g < 0 || strcmp(name, kPatterns[g].name))) return 0;
    if (val(p, "style") != style) set_value(p, pidx("style"), style);
    set_value(p, pidx("pattern"), c);
    return 1;
}
static int set_pattern_by_name(player_t *p, const char *v) {
    if (choose_pattern(p, val(p, "style"), v)) return 1;
    const char *colon = strstr(v, ": ");
    if (colon) {
        char st[32]; snprintf(st, sizeof st, "%.*s", (int)(colon - v), v);
        int style = style_by_name(st);
        if (style >= 0 && choose_pattern(p, style, colon + 2)) return 1;
    }
    for (int i = 0; i < N_LEGACY; i++)
        if (!strcmp(v, kLegacyPatterns[i].old))
            return choose_pattern(p, style_by_name(kLegacyPatterns[i].style), kLegacyPatterns[i].name);
    return 0;
}

/* A string value from a state blob: "key":"value". */
static int state_string(const char *json, const char *key, char *out, int len) {
    char k[40]; snprintf(k, sizeof k, "\"%s\":\"", key);
    const char *q = strstr(json, k);
    if (!q) return 0;
    q += strlen(k);
    int n = 0; while (q[n] && q[n] != '"' && n < len - 1) { out[n] = q[n]; n++; }
    out[n] = 0;
    return 1;
}

static void set_param(void *inst, const char *key, const char *v) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !v) return;
    if (!strcmp(key, "state")) {
        const char *ver = strstr(v, "\"v\":");
        int version = ver ? atoi(ver + 4) : 1;
        /* Which style and pattern. From v4 they are saved by NAME, so adding
         * styles or patterns never moves what a saved set plays. Before:
         *   v1, v2  "pattern" indexed the whole old pattern list (and Set
         *           Style picked its style): kLegacyPatterns;
         *   v3      "style" indexed the old style list (kOldStyles) and
         *           "pattern" the old patterns of that style, in order. */
        int style = -1; char pat[64] = "";
        char sty[32];
        if (version >= 4) {
            if (state_string(v, "sty", sty, sizeof sty)) style = style_by_name(sty);
            state_string(v, "pat", pat, sizeof pat);
        } else {
            const char *q = strstr(v, "\"style\":"), *r = strstr(v, "\"pattern\":");
            int so = q ? atoi(q + 8) : -1, po = r ? atoi(r + 10) : -1;
            if (version < 3 && po >= 0 && po < N_LEGACY) {
                style = style_by_name(kLegacyPatterns[po].style);
                snprintf(pat, sizeof pat, "%s", kLegacyPatterns[po].name);
            } else if (version == 3 && so >= 0 && so < (int)(sizeof kOldStyles / sizeof kOldStyles[0])) {
                style = style_by_name(kOldStyles[so]);
                for (int i = 0, k = 0; i < N_LEGACY; i++)
                    if (!strcmp(kLegacyPatterns[i].style, kOldStyles[so]) && k++ == po) { snprintf(pat, sizeof pat, "%s", kLegacyPatterns[i].name); break; }
            }
        }
        if (style >= 0) set_value(p, pidx("style"), style);
        if (pat[0] && style >= 0) choose_pattern(p, style, pat);
        char prs[64]; p->preset = -1;                   /* the preset it came from, for its name */
        if (state_string(v, "prs", prs, sizeof prs))
            for (int j = 0; j < N_PRESETS; j++) if (!strcmp(prs, kPresets[j].name)) p->preset = j;
        for (int g = 0; g < N_GUITAR; g++) {
            char k[24]; snprintf(k, sizeof k, "\"g_%s\":", kGuitar[g].key);
            const char *q = strstr(v, k);
            p->guitar[g] = q ? atoi(q + strlen(k)) : UNSET;
            if (q) p->guitar_dirty |= 1u << g;
        }
        int any_amp = 0;
        for (int k2 = 0; k2 < N_AMP; k2++) {
            char k[24]; snprintf(k, sizeof k, "\"a_%s\":", kAmp[k2].key);
            const char *q = strstr(v, k);
            p->amp[k2] = q ? atoi(q + strlen(k)) : UNSET;
            if (q) any_amp = 1;
        }
        p->amp_pending = any_amp;
        for (int i = 0; i < N_PARAMS; i++) {
            if (!strcmp(PARAMS[i].key, "style") || !strcmp(PARAMS[i].key, "pattern")) continue;
            char s[40]; snprintf(s, sizeof s, "\"%s\":", PARAMS[i].key);
            const char *q = strstr(v, s);
            if (!q) continue;
            int x = atoi(q + strlen(s));
            if (version < 2 && !strcmp(PARAMS[i].key, "mode") && x == 1) x = 2;   /* "Play" */
            set_value(p, i, x);
        }
        /* v5 put Host at the top of the Scale menu. Before it, a fixed scale
         * was its index, and Key Host took the set's scale whatever the
         * Scale knob said — so that becomes Scale Host. */
        if (version < 5) {
            const char *q = strstr(v, "\"scale\":");
            if (q) set_value(p, pidx("scale"), val(p, "key") == 0 ? 0 : atoi(q + 8) + 1);
        }
        read_key(p);
        return;
    }
    if (!strcmp(key, "preset")) {
        /* A built-in preset is a PLAYER state: loaded the way a saved set is,
         * so style, pattern, the guitar (to Hatchet now) and the amp (with
         * the next note) all follow. By number, or by name. */
        int k = -1;
        for (int j = 0; j < N_PRESETS; j++) if (!strcmp(v, kPresets[j].name)) k = j;
        if (k < 0) { char *end; long x = strtol(v, &end, 10); if (end != v) k = (int)x; }
        if (k < 0 || k >= N_PRESETS) return;
        set_param(inst, "state", kPresets[k].state);
        set_value(p, pidx("speed"), 2);               /* a preset plays its pattern as written: x1 */
        p->preset = k;
        return;
    }
    if (!strcmp(key, "groove")) {
        /* By full name, as its list offers it, or by index into that list
         * (the style's own patterns). Past the end: the style's last. */
        if (choose_pattern(p, val(p, "style"), v)) return;
        char *end; long x = strtol(v, &end, 10);
        if (end == v || *end || x < 0) return;
        int last = -1;
        for (int c = 0, k = 0; c < N_CODES; c++) {
            if (find_code(val(p, "style"), c) < 0) continue;
            last = c;
            if (k++ == x) { set_value(p, pidx("pattern"), c); return; }
        }
        if (last >= 0) set_value(p, pidx("pattern"), last);
        return;
    }
    int i = pidx(key);
    if (i < 0) return;
    if (!strcmp(key, "pattern")) {
        /* A bare code is the knob's own value (empty if the style lacks it);
         * a name chooses a pattern; a number is one of the sixteen -- the
         * same code in every style, which is what automation writes. */
        for (int c = 0; c < N_CODES; c++) if (!strcmp(v, kCodes[c])) { set_value(p, i, c); return; }
        if (!set_pattern_by_name(p, v)) set_value(p, i, atoi(v));
        return;
    }
    if (PARAMS[i].kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(key, &opts);
        for (int k = 0; k < no; k++) if (!strcmp(v, opts[k])) { set_value(p, i, k); goto done; }
    }
    set_value(p, i, atoi(v));
done:
    if (!strcmp(key, "key") || !strcmp(key, "scale")) read_key(p);
}

static int get_param(void *inst, const char *key, char *buf, int len) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !buf || len <= 0) return -1;
    if (!strcmp(key, "ui_hierarchy")) return build_hierarchy(p, buf, len);
    if (!strcmp(key, "chain_params")) return build_params_json(p, buf, len);
    if (!strcmp(key, "state")) {
        int g = play_g(val(p, "style"), val(p, "pattern"));
        int n = snprintf(buf, len, "{\"v\":5,\"sty\":\"%s\",\"pat\":\"%s\"", kStyles[val(p, "style")].name,
                         g >= 0 ? kPatterns[g].name : kCodes[val(p, "pattern")]);
        for (int i = 0; i < N_PARAMS; i++)
            if (strcmp(PARAMS[i].key, "style") && strcmp(PARAMS[i].key, "pattern"))
                n += snprintf(buf + n, len - n, ",\"%s\":%d", PARAMS[i].key, p->value[i]);
        if (p->preset >= 0) n += snprintf(buf + n, len - n, ",\"prs\":\"%s\"", kPresets[p->preset].name);
        for (int g = 0; g < N_GUITAR; g++)
            if (p->guitar[g] != UNSET) n += snprintf(buf + n, len - n, ",\"g_%s\":%d", kGuitar[g].key, p->guitar[g]);
        for (int k = 0; k < N_AMP; k++)
            if (p->amp[k] != UNSET) n += snprintf(buf + n, len - n, ",\"a_%s\":%d", kAmp[k].key, p->amp[k]);
        n += snprintf(buf + n, len - n, "}");
        return n;
    }
    /* What the harmonies are in right now, wherever it came from. */
    if (!strcmp(key, "key_now")) {
        static const char *names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        static const char *tables[] = {"Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian", "Locrian",
                                       "Harmonic Minor", "Melodic Minor", "Harmonic Major", "Phrygian Dominant",
                                       "Lydian Dominant", "Super Locrian"};
        if (p->root < 0 || p->steps < 0) return snprintf(buf, len, "Off");
        return snprintf(buf, len, "%s %s", names[p->root], tables[p->steps]);
    }
    if (!strcmp(key, "tempo_now")) return snprintf(buf, len, "%.1f", tempo(p));
    if (!strcmp(key, "preset_count")) return snprintf(buf, len, "%d", N_PRESETS);
    if (!strcmp(key, "preset")) return snprintf(buf, len, "%d", p->preset < 0 ? 0 : p->preset);
    if (!strcmp(key, "preset_name")) return snprintf(buf, len, "%s", p->preset < 0 ? "-" : kPresets[p->preset].name);
    /* Groove: the full name of what Pattern is on, or "---" for an empty code */
    if (!strcmp(key, "groove")) {
        int g = play_g(val(p, "style"), val(p, "pattern"));
        return snprintf(buf, len, "%s", g >= 0 ? kPatterns[g].name : EMPTY_NAME);
    }
    if (!strcmp(key, "is_loading")) return snprintf(buf, len, "%d", p->now < p->relist_until ? 1 : 0);
    int i = pidx(key);
    if (i < 0) return -1;
    /* the pattern by its name: the UI shows what this returns as-is */
    if (!strcmp(key, "pattern")) return snprintf(buf, len, "%s", kCodes[p->value[i]]);
    return snprintf(buf, len, "%d", p->value[i]);
}

static midi_fx_api_v1_t g_api = {1, create_instance, destroy_instance, process_midi, tick, set_param, get_param};

extern "C" midi_fx_api_v1_t *move_midi_fx_init(const host_api_v1_t *host) {
    g_host = host;
    return &g_api;
}
