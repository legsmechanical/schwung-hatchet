"""The Hatchet preset library, two banks, the same shape as Plank's:

  ../hatchet-player/src/dsp/presets.h   (table P below)
      Hatchet PLAYER's built-in presets, for the whole chain, on PLAYER's
      Presets page: style and starting pattern; the guitar (g_*: pickup, pick,
      tone...), sent to Hatchet as overrides; and the amp (a_*), sent to
      Hatchet AMP with the first note played.
  ../src/dsp/factory_bank.h             (table INSTRUMENT below)
      Hatchet's own presets, on its root page, for playing it without PLAYER:
      the guitar and the hands (strum, muting, ring, vibrato). Each sets every
      setting but the MIDI page; anything a preset does not name is Hatchet's
      default. The first is Hatchet's defaults, loaded when Hatchet is created.

    python3 presets/gen_presets.py      then rebuild hatchet and hatchet-player

A Pattern preset starts on one groove; its style's other grooves and
variations (6-12 of them) are the alternatives on PLAYER's Pattern knob.
Styles and patterns are named, never numbered (PLAYER state v4), and checked
here against PLAYER's pattern library.

In a PLAYER preset, Hatchet's feel knobs (strum, ring, vibrato, position) are
not set: the style sends them. What it sets on Hatchet is the instrument —
pickup, tone, brightness, looseness, pick.
"""
import json, os, sys, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PLAYER_LIB = os.path.join(HERE, "..", "..", "hatchet-player", "tools", "patterns.py")
spec = importlib.util.spec_from_file_location("patterns", PLAYER_LIB)
lib = importlib.util.module_from_spec(spec)
sys.argv_saved = sys.argv; spec.loader.exec_module(lib)   # (it also regenerates patterns.h: harmless)

PICKUPS = ["Strat Bridge", "Strat Br+Mid", "Strat Middle", "Strat Mid+Nk", "Strat Neck",
           "HB Bridge", "HB Both", "HB Neck", "P90 Bridge", "P90 Both", "P90 Neck"]
VOICES = ["Clean", "Chime", "Crunch", "Lead", "Metal", "Heavy"]
CABS = ["Matched", "Twin 2x12", "AC30 2x12", "4x12", "Mesa 4x12", "High Gain 4x12", "1x12", "None"]
MODES = {"Shape": 1, "Pattern": 2}

def pattern_names(style):
    out = []
    for g, (gname, vars_, _) in enumerate(lib.LIB.get(style, []), 1):
        for letter, _ in vars_: out.append("%d%s %s" % (g, letter, gname))
    return out

# name, style, first pattern ("" for Shape), mode, guitar{}, player extra{}, amp{}
P = [
 # punk
 ("Punk Buzzsaw",      "Punk",        "1A 8th Downstrokes",   "Pattern", dict(pickup="P90 Bridge", tone=80, bright=75), {}, dict(voice="Crunch", gain=65, treble=60)),
 ("Punk Verse Chug",   "Punk",        "3A Muted 8ths",        "Pattern", dict(pickup="HB Bridge"), {}, dict(voice="Crunch", gain=60)),
 ("Hardcore Rager",    "Hardcore",    "1A 16th Downpicking",  "Pattern", dict(pickup="HB Bridge", strike=75), {}, dict(voice="Metal", gain=55)),
 ("Pop-Punk Bounce",   "Pop-Punk",    "1A 16th Down-Up",      "Pattern", dict(pickup="HB Bridge"), {}, dict(voice="Crunch", gain=60, mid=60)),
 # post-punk
 ("Angular Scratch",   "Angular",     "1A Scratch & Stab",    "Pattern", dict(pickup="Strat Bridge", bright=80), {}, dict(voice="Chime", gain=40, treble=65)),
 ("Cold Ostinato",     "Atmospheric", "1A High Ostinato",     "Pattern", dict(pickup="Strat Br+Mid"), {}, dict(voice="Chime", gain=30, width=25)),
 ("Motorik Drive",     "Motorik",     "1A Motorik 8ths",      "Pattern", dict(pickup="Strat Middle"), {}, dict(voice="Chime", gain=40)),
 # new wave
 ("New Wave Chug",     "New Wave",    "1A Muted 8ths",        "Pattern", dict(pickup="Strat Br+Mid"), {}, dict(voice="Clean", gain=45, presence=60)),
 ("Off-beat Skank",    "Skank",       "1A Off-beat Skank",    "Pattern", dict(pickup="Strat Middle"), {}, dict(voice="Clean", gain=35)),
 ("Nervous Scratch",   "Nervous",     "1A 16th Scratch",      "Pattern", dict(pickup="Strat Bridge"), {}, dict(voice="Clean", gain=40, treble=60)),
 # goth
 ("Goth Drive",        "Goth",        "1A 16th Drive",        "Pattern", dict(pickup="Strat Mid+Nk"), {}, dict(voice="Chime", gain=40, width=40)),
 ("Ethereal Arps",     "Ethereal",    "1A Arpeggio",          "Pattern", dict(pickup="Strat Neck"), {}, dict(voice="Clean", gain=30, width=50)),
 # indie
 ("Jangle Pop",        "Jangle",      "1A Jangle Arpeggio",   "Pattern", dict(pickup="Strat Br+Mid", bright=80), {}, dict(voice="Chime", gain=35, treble=60)),
 ("Garage Fuzz",       "Garage",      "1A Dyad 8ths",         "Pattern", dict(pickup="P90 Bridge"), {}, dict(voice="Crunch", gain=75)),
 ("Loud-Quiet",        "Loud-Quiet",  "1A Quiet Verse",       "Pattern", dict(pickup="HB Both"), {}, dict(voice="Crunch", gain=70)),
 ("Shoegaze Wall",     "Shoegaze",    "1A Wall of Strums",    "Pattern", dict(pickup="P90 Both", loose=80), {}, dict(voice="Chime", gain=75, width=60)),
 # metal
 ("NWOBHM Gallop",     "NWOBHM",      "1A Gallop",            "Pattern", dict(pickup="HB Bridge"), {}, dict(voice="Metal", gain=55, bass=60, mid=55)),
 ("Doom Sludge",       "Doom",        "1A Slow Riff",         "Pattern", dict(pickup="HB Neck", tone=70), {}, dict(voice="Heavy", gain=55, bass=65)),
 ("Speed Metal",       "Speed Metal", "1A 8th Downpicking",   "Pattern", dict(pickup="HB Bridge", strike=70), {}, dict(voice="Metal", gain=65)),
 ("Thrash Machine",    "Thrash",      "1A Downpicked 16ths",  "Pattern", dict(pickup="HB Bridge", strike=75), {}, dict(voice="Heavy", gain=60, mid=40)),
 # soul
 ("Stax Stabs",        "Stax",        "1A Stabs on 2 & 4",    "Pattern", dict(pickup="Strat Bridge"), {}, dict(voice="Clean", gain=30, cab="1x12")),
 ("Motown Chops",      "Motown",      "1A 16th Stabs",        "Pattern", dict(pickup="Strat Middle"), {}, dict(voice="Clean", gain=30)),
 ("Chicken Scratch",   "Chicken Scratch", "1A Scratch",       "Pattern", dict(pickup="Strat Mid+Nk"), {}, dict(voice="Clean", gain=35)),
 ("Disco Funk",        "Funk",        "1A Disco 16ths",       "Pattern", dict(pickup="Strat Br+Mid"), {}, dict(voice="Clean", gain=30, presence=60)),
 ("JB Chank",          "Chicken Scratch", "4A 9th Chank",     "Pattern", dict(pickup="Strat Middle", bright=80), {}, dict(voice="Clean", gain=30, treble=60)),
 ("Afrobeat Lines",    "Afrobeat",    "1A Interlocking 16ths", "Pattern", dict(pickup="Strat Middle"), {}, dict(voice="Clean", gain=30, treble=60)),
 ("Minneapolis Funk",  "Minneapolis", "1A Muted 16ths & Stabs", "Pattern", dict(pickup="Strat Br+Mid"), {}, dict(voice="Clean", gain=35, presence=60)),
 # hard rock
 ("Hard Rock Riffs",   "Hard Rock",   "1A Riff with Rests",   "Pattern", dict(pickup="HB Bridge"), {}, dict(voice="Crunch", gain=60)),
 ("Arena Anthem",      "Arena",       "2A Anthem 8ths",       "Pattern", dict(pickup="HB Both"), {}, dict(voice="Crunch", gain=55, width=30)),
 ("Glam Stomp",        "Glam",        "1A Boogie Stomp",      "Pattern", dict(pickup="HB Bridge"), {}, dict(voice="Crunch", gain=60)),
 # you play it (Shape)
 ("Twin Lead",         "NWOBHM",      "",                     "Shape",   dict(pickup="HB Neck"), {}, dict(voice="Lead", gain=60, mid=60)),
 ("Clean Picking",     "Natural",     "",                     "Shape",   dict(pickup="Strat Mid+Nk"), {}, dict(voice="Clean", gain=35)),
 ("Punk Power Chords", "Punk",        "",                     "Shape",   dict(pickup="HB Bridge"), {}, dict(voice="Crunch", gain=65)),
]

# Hatchet's defaults for what a preset may set (hatchet_plugin.cpp PARAMS)
GUITAR = dict(pickup=4, loose=60, pickpos=40, bright=70, tone=85, sustain=100, strike=50, depth=100, gain=0)
AMP = dict(voice=2, gain=50, bass=50, mid=50, treble=50, presence=50, cab=0, level=0, width=0, room=0)
# Hatchet AMP's Room, by style unless a preset says otherwise: the big, washy
# styles get a real room; the tight, fast ones a little air; none of them dry.
ROOM = {"Atmospheric": 45, "Ethereal": 50, "Shoegaze": 45, "Goth": 40, "Loud-Quiet": 35,
        "Jangle": 30, "Arena": 35, "Glam": 30, "Hard Rock": 25, "Doom": 30, "Natural": 25,
        "Stax": 25, "Motown": 25, "New Wave": 25, "Motorik": 20, "Angular": 20,
        "Thrash": 12, "Speed Metal": 12, "Hardcore": 12, "NWOBHM": 18}
ROOM_DEFAULT = 20

player_presets = []
names = set()
for name, style, pat, mode, guitar, player, amp in P:
    pats = pattern_names(style) or pattern_names("Natural")
    if mode == "Pattern": assert pat in pats, (name, style, pat, pats)
    assert name not in names; names.add(name)
    g = dict(GUITAR); g.update(guitar)
    if isinstance(g["pickup"], str): g["pickup"] = PICKUPS.index(g["pickup"])
    a = dict(AMP); a["room"] = ROOM.get(style, ROOM_DEFAULT); a.update(amp)
    a["voice"] = VOICES.index(a["voice"]) if isinstance(a["voice"], str) else a["voice"]
    a["cab"] = CABS.index(a["cab"]) if isinstance(a["cab"], str) else a["cab"]
    pl = {"v": 4, "sty": style, "pat": pat or pats[0], "mode": MODES[mode]}
    pl.update(player)
    rig = dict(pl)
    for k in ("pickup", "pickpos", "tone", "bright", "loose", "strike"): rig["g_" + k] = g[k]
    for k in ("voice", "gain", "bass", "mid", "treble", "presence", "cab", "width", "room", "level"): rig["a_" + k] = a[k]
    player_presets.append((name, json.dumps(rig, separators=(",", ":"))))

header = os.path.join(HERE, "..", "..", "hatchet-player", "src", "dsp", "presets.h")
with open(header, "w") as f:
    f.write("/* Generated by hatchet/presets/gen_presets.py — edit the table there, not here.\n"
            " * Hatchet PLAYER's built-in presets: each is a PLAYER state (style, pattern, and the\n"
            " * guitar g_* and amp a_* it sets). */\n")
    f.write("static const struct { const char *name; const char *state; } kPresets[] = {\n")
    for name, st in player_presets:
        f.write("    {%s, %s},\n" % (json.dumps(name), json.dumps(st)))
    f.write("};\n#define N_PRESETS ((int)(sizeof(kPresets) / sizeof(kPresets[0])))\n")

# Hatchet's own presets: name, {setting: value}. Values are display units;
# Pickup, Stroke, Strum Range and Position take their option names. Volume (gain)
# evens the levels out: bridge pickups and palm muting come out quieter.
INSTRUMENT = [
    ("Standard",       {}),
    ("Glassy Neck",    dict(pickup="Strat Neck", bright=80, tone=90, pickpos=30, strike=35, ring=25)),
    ("Quack",          dict(pickup="Strat Br+Mid", bright=75, tone=80, pickpos=55, gain=3)),
    ("Bridge Twang",   dict(pickup="Strat Bridge", bright=85, tone=90, pickpos=75, strike=60, gain=4)),
    ("Jangle",         dict(pickup="Strat Middle", bright=80, tone=90, ring=70, strum_spd=40)),
    ("Funk Chank",     dict(pickup="Strat Mid+Nk", bright=80, strum_rng="High 4", strum_spd=75, choke=40, gain=3)),
    ("Jazz Box",       dict(pickup="HB Neck", tone=40, bright=35, pickpos=25, strike=25, loose=40,
                            vel_bite=15, sustain=80, noise=30)),
    ("Humbucker Rock", dict(pickup="HB Bridge", strike=65, pickpos=55, gain=3)),
    ("Fat Rhythm",     dict(pickup="HB Both", tone=75, strike=55)),
    ("Chug",           dict(pickup="HB Bridge", strike=70, stroke="Down Only", strum_rng="Low 3",
                            mute=1, mute_dep=55, gain=4)),
    ("P90 Grit",       dict(pickup="P90 Bridge", bright=75, strike=65, pickpos=60, gain=3)),
    ("Warm P90",       dict(pickup="P90 Neck", tone=65, bright=55, pickpos=30, gain=-1)),
    ("Slow Roll",      dict(pickup="Strat Neck", roll=90, ring=80, vib=15)),
    ("Singing Lead",   dict(pickup="HB Neck", strum=0, ring=20, vib=35, vib_dly=250,
                            position="Up Neck", legato=1, gain=-6)),
]
OPTS = {"pickup": PICKUPS, "stroke": ["Alternate", "Down Only"], "strum_rng": ["All", "Low 3", "High 4"],
        "position": ["Open", "Up Neck"]}
# Every key Hatchet has (hatchet_plugin.cpp PARAMS), so a typo fails here.
KEYS = set("pickup loose pickpos bright tone sustain strike depth vel_bite gain ring stroke strum strum_spd "
           "strum_rng up_rng roll drones mute mute_dep dead choke legato handpos position vib vib_rate "
           "vib_dly noise slide_ms".split())
rows = []
for name, d in INSTRUMENT:
    assert all(k in KEYS for k in d), (name, d)
    st = {k: (OPTS[k].index(v) if isinstance(v, str) else v) for k, v in d.items()}
    rows.append((name, json.dumps(st, separators=(",", ":"))))
assert len({n for n, _ in rows}) == len(rows)
bank = os.path.join(HERE, "..", "src", "dsp", "factory_bank.h")
with open(bank, "w") as f:
    f.write("/* Generated by hatchet/presets/gen_presets.py — edit the INSTRUMENT table there, not here.\n"
            " * Hatchet's own presets: the settings each one changes from Hatchet's defaults\n"
            " * (every setting but the MIDI page is reset first). */\n")
    f.write("static const struct { const char *name; const char *state; } HATCHET_FACTORY[] = {\n")
    for name, st in rows:
        f.write("    {%s, %s},\n" % (json.dumps(name), json.dumps(st)))
    f.write("};\n#define HATCHET_FACTORY_COUNT ((int)(sizeof(HATCHET_FACTORY) / sizeof(HATCHET_FACTORY[0])))\n")
print("%d PLAYER presets -> hatchet-player presets.h; %d Hatchet presets -> factory_bank.h" % (len(P), len(rows)))
