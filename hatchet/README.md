# Hatchet

A physically modeled six-string electric guitar for [Schwung](https://github.com/charlesvestal/schwung)
on Ableton Move.

## User guide

**Set it up.** Load Hatchet as a slot's instrument. For the whole rig, put **Hatchet PLAYER** in
the slot's MIDI effect and **Hatchet AMP** in its audio effect; installing Hatchet PLAYER from
Schwung Manager installs the other two with it. Without an amp, Hatchet sounds like a guitar
plugged straight into the desk.

**Play it.**
- Six voices, one per string, tuned E A D G B e. A note goes to a string that can play it, as a
  hand would.
- Notes held together are strummed: down, low string first.
- With **Auto Legato** on (Left Hand page; Singing Lead turns it on), a note pressed while the
  last one is held is a hammer-on or a slide on its string, and letting go is a pull-off.
- The pitch wheel bends the string you picked last (or all of them: **Bend** on the MIDI page).

Every knob is described under **Parameters** below.

**Presets.** Hatchet's root page browses 14 guitars for playing it on its own (Standard, Jazz
Box, Chug, Singing Lead…). For the whole chain, use PLAYER's presets instead.

On the device, **Module Help** (a row on the Module page after Hatchet's own pages) covers the
same ground.

## How it fits the suite

```
your notes ─► Hatchet PLAYER ──notes + how to play them──► Hatchet ──audio──► Hatchet AMP
```

- **Hatchet is the guitar and the player's hands**: six modeled strings, pickups, and the
  mechanics of strumming, muting and fretting. On its own it plays what you play, strummed.
- **Hatchet PLAYER** in front is the guitarist. Before each note it sends controls that say how
  to play it: stroke direction, palm mute, dead note, choke, which string, hammer-on or slide.
  Without PLAYER, the same things come from Hatchet's own knobs.
- **Who owns a setting.** A PLAYER style sets Hatchet's feel (strum speed, roll, ring, vibrato,
  neck position) as overrides. Hatchet's knobs show what is playing; turn one and it is yours
  again, and it is saved with the set. PLAYER's Mode Off hands every setting back.
- **Two preset banks.** Hatchet's own 14 are guitars for playing it without PLAYER. PLAYER's 33
  set the whole chain, Hatchet and Hatchet AMP included.
- **Hatchet AMP** after it is the amp and cabinet. Without one, Hatchet sounds like a guitar
  plugged straight into the desk.

## Parameters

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
| | **Noise** | The hands' own sounds: fingers lifting, squeaks between chords, hammer thuds, slide and bend rub, fret buzz on hard picks. 0 is a clean, sequenced guitar |
| | **Slide Time** | Milliseconds per fret a slide takes (12 is quick, 60 a slow drag) |
| Pick | **Pick Hard** | The same knob as on the Hatchet page |
| | **Vel Bite** | How much harder a harder hit picks |
| | **Pick Depth** | How different an upstroke sounds from a downstroke |
| | **Ring** | How long notes ring after you let go |
| MIDI | **Bend Range** | Pitch-wheel range in semitones |
| | **Vel Sens** | How far velocity moves the sound |
| | **Bend** | The wheel bends the last string picked, or all of them |

Presets reset every page but MIDI.

---

The string is the waveguide from **OneTrick CHONK** by Punk Labs LLC
(GPL-3.0-or-later, <https://punklabs.com/ot-chonk>), retuned for a guitar's range in
`src/dsp/faust/guitar.dsp`: losses specified per second, magnetic pickups in eleven configurations,
a pick point separate from the pickups, per-pick variation, hammer-ons that knock the string, and
weak coupling between strings. Changes from upstream are marked in the source.

Each of the six voices is one string, tuned E A D G B e, and plays only what that string can.

Genre styles — what a punk or metal or soul guitarist does with what you play — live in its
companion MIDI effect, [Hatchet PLAYER](../hatchet-player), which plays Hatchet through the
control protocol in `docs/STYLES.md`.

```sh
scripts/gen_dsp.sh     # Faust -> src/dsp/generated/ (workstation: brew install faust)
scripts/test.sh        # native audio tests, no device
scripts/build.sh       # cross-compile in Docker
scripts/install.sh     # copy to move.local (stock Schwung tree)
```

`proto/` holds the offline renderer used to audition the model and the prototype of a lightweight
amp and cabinet that will become a separate audio effect module.

GPL-3.0-or-later.

## Presets

Two banks, both built into the modules, the same way Plank's are:

- **Hatchet's own** (14, on its root page): guitars for playing Hatchet without PLAYER. Each sets
  every page but MIDI; a setting a preset does not name goes back to its default.
- **Hatchet PLAYER's** (33, on its Presets page): the whole chain. PLAYER's style and starting
  pattern, Hatchet's pickup and pick, and Hatchet AMP's voice, EQ, cabinet and width; the amp
  settings go to Hatchet AMP with the first note played after a preset loads.

```sh
python3 presets/gen_presets.py    # writes src/dsp/factory_bank.h and PLAYER's src/dsp/presets.h
```
