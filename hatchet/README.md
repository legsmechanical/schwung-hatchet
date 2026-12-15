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

**Pages**

| Page | Knobs |
|---|---|
| Hatchet | Pickup · Tone · Brightness · Loose · Pick Pos · Sustain · Pick Hard · Volume |
| Strum | Stroke · Strum · Strum Speed · Strum Range · Up Range · Roll · Drones |
| Muting | Palm Mute · Mute Depth · Dead Notes · Choke |
| Left Hand | Auto Legato · Hand Pos · Position · Vibrato · Vib Rate · Vib Delay · Noise · Slide Time |
| Pick | Pick Hard · Vel Bite · Pick Depth · Ring |
| MIDI | Bend Range · Vel Sens · Bend |

- **Pickup**: 11 setups (single coils, humbuckers, P90s, and their combinations).
- **Loose**: how much each pick varies. 0 plays every note the same.
- **Pick Pos**: where along the string you pick, from the neck to the bridge.
- **Noise**: the hands' own sounds: fingers lifting, squeaks between chords, hammer thuds,
  slide and bend rub, fret buzz on hard picks. 0 is a clean, sequenced guitar.
- **Slide Time**: milliseconds per fret a slide takes (12 is quick, 60 a slow drag).

**Presets.** Hatchet's root page browses 14 guitars for playing it on its own (Standard, Jazz
Box, Chug, Singing Lead…). For the whole chain, use PLAYER's presets instead.

**With Hatchet PLAYER** in front, the player sets the guitar's feel for its style (strum speed,
roll, ring, vibrato, neck position). Hatchet's knobs show what is playing; turn one and it is
yours again. PLAYER's Mode Off hands every one back.

On the device, **Module Help** (a row on the Module page after Hatchet's own pages) covers the
same ground.

---

The string is the waveguide from **OneTrick CHONK** by Punk Labs LLC
(GPL-3.0-or-later, <https://punklabs.com/ot-chonk>), retuned for a guitar's range in
`src/dsp/faust/guitar.dsp`: losses specified per second, magnetic pickups in eleven configurations,
a pick point separate from the pickups, per-pick variation, hammer-ons that knock the string, and
weak coupling between strings. Changes from upstream are marked in the source.

Each of the six voices is one string, tuned E A D G B e, and plays only what that string can.

Hatchet is the guitar and the mechanics of the hands: strums, palm mute, dead notes, choke,
hammer-ons and slides, hand position, vibrato, drones. Genre styles — what a punk or metal or soul
guitarist does with what you play — live in its companion MIDI effect,
[Hatchet PLAYER](../hatchet-player), which plays Hatchet through the control protocol in
`docs/STYLES.md`.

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
