"""The Hatchet preset library, written two ways from one table:

  ../schwung-hatchet-player/src/dsp/presets.h
                                 Hatchet PLAYER's BUILT-IN presets, compiled
                                 into the module and shown on its Presets page
                                 (preset / preset_count / preset_name, like
                                 OB-Xd's).
                                 The whole rig: style and starting pattern; the
                                 guitar (g_*: pickup, pick, tone...), sent to
                                 Hatchet as overrides; and the amp (a_*), sent
                                 to Hatchet AMP with the first note played.
  presets/patches/hatchet_*.json Full rigs — Schwung chain patches in the slot's
                                 patch list: Hatchet (pickup, tone, pick), PLAYER
                                 and Hatchet AMP (voice, EQ, cabinet, width, room) in
                                 one load. A MIDI effect cannot reach the amp, so
                                 only a patch sets all three.

    python3 presets/gen_presets.py
    scripts/install_presets.sh          (copies both to the Move)

A Pattern preset starts on one groove; its style's other grooves and
variations (6-12 of them) are the alternatives on PLAYER's Pattern knob.
Styles and patterns are named, never numbered (PLAYER state v4), and checked
here against PLAYER's pattern library.

Hatchet's feel knobs (strum, ring, vibrato, position) are not set here: the
style sends them. What a preset sets on Hatchet is the instrument — pickup,
tone, brightness, looseness, pick.
"""
import json, os, sys, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PLAYER_LIB = os.path.join(HERE, "..", "..", "schwung-hatchet-player", "tools", "patterns.py")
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

out_dir = os.path.join(HERE, "patches"); os.makedirs(out_dir, exist_ok=True)
for f in os.listdir(out_dir):
    if f.startswith("hatchet_"): os.remove(os.path.join(out_dir, f))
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
    full = "Hatchet " + name
    chain = {
        "custom_name": full,
        "synth": {"module": "hatchet", "config": {"state": g}, "bypassed": 0},
        "midi_fx": [{"type": "hatchet-player", "params": {"state": pl}}],
        "audio_fx": [{"type": "hatchet-amp", "params": {"state": a}, "bypassed": 0}],
    }
    fn = "hatchet_" + "".join(c.lower() if c.isalnum() else "_" for c in name).strip("_") + ".json"
    with open(os.path.join(out_dir, fn), "w") as f:
        json.dump({"name": full, "version": 1, "chain": chain}, f, indent=2); f.write("\n")
    player_presets.append((name, json.dumps(rig, separators=(",", ":"))))

header = os.path.join(HERE, "..", "..", "schwung-hatchet-player", "src", "dsp", "presets.h")
with open(header, "w") as f:
    f.write("/* Generated by schwung-hatchet/presets/gen_presets.py — edit the table there, not here.\n"
            " * Hatchet PLAYER's built-in presets: each is a PLAYER state (style, pattern, and the\n"
            " * guitar g_* and amp a_* it sets). */\n")
    f.write("static const struct { const char *name; const char *state; } kPresets[] = {\n")
    for name, st in player_presets:
        f.write("    {%s, %s},\n" % (json.dumps(name), json.dumps(st)))
    f.write("};\n#define N_PRESETS ((int)(sizeof(kPresets) / sizeof(kPresets[0])))\n")
print("%d presets -> PLAYER's built-in presets.h and presets/patches/" % len(P))
