# HATCHET

A physically modeled six-string electric guitar for [Schwung](https://github.com/charlesvestal/schwung)
on Ableton Move. Work in progress.

The string is the waveguide from **OneTrick CHONK** by Punk Labs LLC
(GPL-3.0-or-later, <https://punklabs.com/ot-chonk>), retuned for a guitar's range in
`src/dsp/faust/guitar.dsp`: losses specified per second, magnetic pickups in eleven configurations,
a pick point separate from the pickups, per-pick variation, hammer-ons that knock the string, and
weak coupling between strings. Changes from upstream are marked in the source.

Each of the six voices is one string, tuned E A D G B e, and plays only what that string can.

HATCHET is the guitar and the mechanics of the hands: strums, palm mute, dead notes, choke,
hammer-ons and slides, hand position, vibrato, drones. Genre styles — what a punk or metal or soul
guitarist does with what you play — live in its companion MIDI effect,
[HATCHET PLAYER](../schwung-hatchet-player), which plays HATCHET through the control protocol in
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

30-odd presets, each a whole guitar: HATCHET PLAYER's style and starting pattern, HATCHET's
pickup and pick, and HATCHET AMP's voice, EQ, cabinet and width. They are **built into HATCHET
PLAYER** and shown on its Presets page, like any module's factory presets; the amp settings go to
HATCHET AMP with the first note played after a preset loads. The same table also writes **full-rig
chain patches** ("HATCHET Thrash Machine"…) for the slot's patch list.

```sh
python3 presets/gen_presets.py    # PLAYER's src/dsp/presets.h + presets/patches/, checked against its library
scripts/install_presets.sh        # copy the patches to the Move (rebuild PLAYER for the built-ins)
```
