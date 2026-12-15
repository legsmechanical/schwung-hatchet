# Hatchet — a guitar suite for Schwung

Three modules for Ableton Move (stock Schwung and dAVEBOx), each in its own
folder with its own build, tests and history:

| Folder | Module | What it is |
|---|---|---|
| [`hatchet/`](hatchet/) | **Hatchet** (`sound_generator`) | a physically modeled six-string electric guitar, its strings derived from Punk Labs' OneTrick CHONK (GPL-3.0-or-later), with a control protocol Hatchet PLAYER drives |
| [`hatchet-player/`](hatchet-player/) | **Hatchet PLAYER** (`midi_fx`) | the guitarist: Shape and Pattern modes, genre styles and patterns, presets that set the whole rig |
| [`hatchet-amp/`](hatchet-amp/) | **Hatchet AMP** (`audio_fx`) | a light guitar amp and cabinet from Guitarix's tube, tone-stack and cabinet models, with Width and Room |

Chain: Hatchet PLAYER -> Hatchet -> Hatchet AMP.

## How the suite works together

```
your notes ─► Hatchet PLAYER ──notes + how to play them──► Hatchet ──audio──► Hatchet AMP
                   │                                                              ▲
                   └──────────── amp settings, with the next note ────────────────┘
```

- **Hatchet PLAYER is the guitarist.** It makes no sound. It sends Hatchet notes, plus controls
  that say how to play each one: stroke direction, palm mute, dead note, choke, which string,
  hammer-on or slide. In **Shape** mode it reshapes what you play; in **Pattern** mode it plays a
  part over the chord you hold.
- **Hatchet is the guitar and the player's hands.** Six modeled strings, pickups, and the
  mechanics of strumming, muting and fretting. It plays fine on its own too.
- **Hatchet AMP is the amp and cabinet.** It works on any guitar, and PLAYER can set it.

**Who owns a setting.** A PLAYER style sets Hatchet's feel (strum speed, roll, ring, vibrato,
neck position) as overrides. Hatchet's knobs show what is playing; turn one and it is yours
again, and it is saved with the set. PLAYER's Mode Off hands every setting back.

**Presets come in two banks.**
- **PLAYER's** (33, its Presets page) set the whole chain: style and pattern, Hatchet's sound,
  and Hatchet AMP's. The amp changes with the first note you play after loading one.
- **Hatchet's own** (14, its root page) are guitars for playing it without PLAYER.

**Style Sound** (On by default): choosing a style in PLAYER also sets the guitar at once and the
amp with your next note, the way that style's first preset does.

**Why the amp waits for a note.** Schwung passes a MIDI effect's output to the audio effect only
alongside notes, so PLAYER sends the amp's settings with the next note it plays.

**dAVEBOx:** set PLAYER's Position to **Post**. dAVEBOx records notes, not the controls PLAYER
sends with them, so in Pre a recording loses the strokes, mutes and slides.

## Parameters

### Hatchet PLAYER

| Page | Setting | What it does |
|---|---|---|
| Main | **Mode** | Off: notes pass through. Shape: you play, it plays it the Style's way. Pattern: hold a chord, it plays a part |
| | **Style** | The genre (29: punk, post-punk, new wave, goth, indie, metal, soul, funk, hard rock…). Sets how it strums, voices, mutes and picks |
| | **Pattern** | A code, 1A to 4D: groove number and variation (A main, B busier, C sparser, D a break). A code the style lacks rests (`---`) |
| | (pattern name) | The same choice, by name from the style's list ("1A Gallop") |
| | **Intensity** | Below 50 thins the weak hits; above 50 fills in upstrokes |
| | **Swing** | How far the off-beats are pushed late |
| | **Style Sound** | On: a style also sets the guitar and the amp |
| | **Latch** | Pattern keeps playing after you let go |
| Song | **Tempo From** | Host (the set's tempo) or Manual |
| | **Tempo** | The tempo when Manual, or when nothing is running |
| | **Key**, **Scale** | Host follows the set's; or pick one. Harmonized voicings use them |
| | **Swing On** | Swing 16ths or 8ths |
| | **Change At** | When a style or pattern change made while playing lands: Now to 1 bar |
| Hands | **Picking** | Alternate, Down Only, or follow the beat in 8ths or 16ths |
| | **Low Voicing**, **High Voicing** | What a single note becomes, below and above Voice Split: as played, Power 5, Power 8, octave, 3rds, 6ths |
| | **Voice Split** | The note where Low Voicing hands over to High |
| | **Lift Chords** | Moves chords played low up by octaves, into the middle of the neck |
| | **Legato** | Shape: a note played while the last is held is a hammer-on or slide |
| | **Humanize** | Varies the pattern's velocities |
| Muting | **Mute Rule** | Which notes are palm-muted: none, every note below Accent Vel (Soft Muted), or only those that are also below Mute Below (Low Muted) |
| | **Chug Depth** | How hard a palm mute damps |
| | **Accent Vel** | Notes at or above this velocity are accents and ring open |
| | **Mute Below** | The note under which Low Muted mutes |
| | **Ghosts** | Notes softer than Ghost Vel become dead-note scratches |
| | **Ghost Vel** | The velocity under which a note is a ghost |
| | **Stab Length** | Chokes a strum this many ms after it starts (0 lets it ring) |
| | **Stab On** | Which strums are choked: all, chords only, or upstrokes |

### Hatchet

| Page | Setting | What it does |
|---|---|---|
| Hatchet | **Pickup** | 11 setups: Strat bridge to neck and the in-between positions, humbuckers, P90s |
| | **Tone** | The guitar's tone knob |
| | **Brightness** | How bright the strings are |
| | **Loose** | How much each pick varies. 0 plays every note the same |
| | **Pick Pos** | Where along the string you pick, from the neck to the bridge |
| | **Sustain** | How long a held note rings |
| | **Pick Hard** | Soft to hard pick |
| | **Volume** | Output level |
| Strum | **Stroke** | Alternate up and down, or down only |
| | **Strum** | On: notes held together are strummed. Off: they sound at once |
| | **Strum Speed** | How fast a strum crosses the strings |
| | **Strum Range** | Which strings a strum prefers: all, the low 3, or the high 4 |
| | **Up Range** | Upstrums on all strings, or only the high 3 |
| | **Roll** | Spreads a strum into a slow arpeggio, up to 150 ms |
| | **Drones** | Open strings that are notes of the chord ring with it |
| Muting | **Palm Mute**, **Mute Depth** | Palm mute on, and how hard it damps |
| | **Dead Notes** | Fret-hand muting: every note is a scratch |
| | **Choke** | Stops each strum this many ms after it starts |
| Left Hand | **Auto Legato** | A note pressed while the last is held is a hammer-on or slide; letting go pulls off |
| | **Hand Pos** | On: a note goes to the string nearest where the hand already is, as a player stays in position. Off: the lowest fret |
| | **Position** | Open, or Up Neck (the hand at the 5th fret and above) |
| | **Vibrato**, **Vib Rate**, **Vib Delay** | Vibrato on a held note: depth, speed, and how long it waits |
| | **Noise** | The hands' own sounds: lifts, squeaks, hammer thuds, slide rub, fret buzz. 0 is clean |
| | **Slide Time** | Milliseconds per fret a slide takes |
| Pick | **Vel Bite** | How much harder a harder hit picks |
| | **Pick Depth** | How different an upstroke sounds from a downstroke |
| | **Ring** | How long notes ring after you let go |
| MIDI | **Bend Range** | Pitch-wheel range in semitones |
| | **Vel Sens** | How far velocity moves the sound |
| | **Bend** | The wheel bends the last string picked, or all of them |

Presets reset every page but MIDI.

### Hatchet AMP

| Setting | What it does |
|---|---|
| **Voice** | Clean (a Twin), Chime (an AC30), Crunch (a JCM800), Lead (a Soldano), Metal (boosted high gain), Heavy (a chug machine). Matched in loudness |
| **Gain** | Drive, not volume |
| **Bass**, **Mid**, **Treble** | The voice's own tone stack; they interact like a real one |
| **Presence** | The power amp's top end |
| **Cab** | Matched (the voice's own), Twin 2x12, AC30 2x12, 4x12, Mesa 4x12, High Gain 4x12, 1x12, or None (for an impulse response after it) |
| **Level** | Output level, −24 to +12 dB |
| **Width** | 0 is mono; up spreads it in stereo while the lows stay centered |
| **Room** | The room the cabinet is played in. 0 is dry; the lows stay dry |

## Install

From Schwung Manager (`move.local:7700`), install **Hatchet PLAYER**: it brings **Hatchet** and
**Hatchet AMP** with it. Then put Hatchet PLAYER in a slot's MIDI effect, Hatchet in its instrument
and Hatchet AMP in its audio effect, and load one of Hatchet PLAYER's presets. Each module's
README has the same guide, for that module alone.

## Building from source

    cd hatchet && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd hatchet-player && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd hatchet-amp && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh

Presets: `hatchet/presets/gen_presets.py` writes Hatchet's own bank
(`hatchet/src/dsp/factory_bank.h`) and PLAYER's whole-chain bank
(`hatchet-player/src/dsp/presets.h`); rebuild both modules after it.

## Releasing

All three modules share one version. Set it in each `*/src/module.json`, commit,
and push a tag `vX.Y.Z`: `.github/workflows/release.yml` tests and builds the
three, attaches `<id>-module.tar.gz` for each, and points `release.json` at
them.

## Catalog

One repository, three catalog modules (the shape Schwung's catalog uses for
Smack and Maze). [`catalog-entries.json`](catalog-entries.json) holds the
three entries for the Schwung catalog. Hatchet PLAYER's names the other two in
`requires_modules`, so installing PLAYER from Schwung Manager installs Hatchet
and Hatchet AMP first; each can still be installed on its own.
`requires_modules` is read from the catalog only, not from this repository, so
it takes effect once those entries are in the catalog.

Hatchet PLAYER, Hatchet and Hatchet AMP were developed in three repositories
(`legsmechanical/schwung-hatchet`, `-player`, `-amp`); this one carries all
three histories.

GPL-3.0-or-later. Third-party code keeps its own terms; see each folder's
README (OneTrick CHONK, Guitarix).
