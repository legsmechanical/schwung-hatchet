# Hatchet AMP

A light guitar amp and speaker cabinet for [Schwung](https://github.com/charlesvestal/schwung) on
Ableton Move: an audio effect, built to sit behind [Hatchet](../hatchet) but fine behind
any guitar. 65–115 µs per 128-frame block on the Move (Hatchet itself is ~170), so it can sit on
every guitar track. Works in stock Schwung and in dAVEBOx.

## User guide

**Set it up.** Put Hatchet AMP in the audio effect of a slot playing **Hatchet**, or any guitar.
Hatchet PLAYER's presets, and its styles with Style Sound on, set the amp too: it changes with
the next note you play.

**Knobs**: Voice · Gain · Bass · Mid · Treble · Presence · Cab · Level, and **Width** and **Room**
in the list.

| Voice | Sounds like | For |
|---|---|---|
| Clean | a Fender Twin | soul, new wave, clean indie and goth |
| Chime | a Vox AC30 | jangle, post-punk, new wave |
| Crunch | a Marshall JCM800 | punk, hard rock, rhythm |
| Lead | a Soldano SLO | hard rock and metal leads |
| Metal | a boosted modern high-gain amp | NWOBHM to speed metal |
| Heavy | a chug machine | palm-muted chugs, modern metal |

Every knob is described under **Parameters** below.

## How it fits the suite

```
your notes ─► Hatchet PLAYER ──notes + how to play them──► Hatchet ──audio──► Hatchet AMP
                   │                                                              ▲
                   └──────────── amp settings, with the next note ────────────────┘
```

- **Hatchet AMP is the amp and cabinet.** It works on any guitar; Hatchet is what it was voiced
  for.
- **Hatchet PLAYER can set it.** PLAYER's presets, and its styles with Style Sound on, carry a
  voice, EQ, cabinet and width for the amp.
- **Why it changes on the next note.** Schwung passes a MIDI effect's output to the audio effect
  only alongside notes, so PLAYER sends the amp's settings with the next note it plays. Load a
  preset, play, and the amp follows.
- Its own knobs are always yours: PLAYER sends the settings once, so a knob you turn stays put.

## Parameters

| Setting | What it does |
|---|---|
| **Voice** | Clean (a Twin), Chime (an AC30), Crunch (a JCM800), Lead (a Soldano), Metal (boosted high gain), Heavy (a chug machine). Matched in loudness, so changing voice changes the character, not the level |
| **Gain** | Drive, not volume: each voice turns its output down as the preamp is turned up |
| **Bass**, **Mid**, **Treble** | The voice's own tone stack; they interact like a real one. On Crunch, Lead and Metal, Bass also sets the power section's low thump |
| **Presence** | The power amp's top end |
| **Cab** | Matched (the voice's own), Twin 2x12, AC30 2x12, 4x12, Mesa 4x12, High Gain 4x12, 1x12, or None (for an impulse response or NAM after it) |
| **Level** | Output level, −24 to +12 dB |
| **Width** | 0 is mono, like one miked cabinet; up spreads it in stereo while everything under 150 Hz stays centered |
| **Room** | The room the cabinet is played in. 0 is dry; the lows always stay dry |

---

**The amps are [Guitarix](https://guitarix.org)'s**: its triode and 6V6 tube models, its tone-stack
circuits and its cabinet impulse responses, arranged as five amps for the genres Hatchet PLAYER
plays:

| Voice | Built as | For |
|---|---|---|
| Clean | a Twin: two 12AU7 stages, the Twin's stack, Twin 2x12 | soul, new wave, clean indie and goth |
| Chime | an AC30 top boost: two 12AT7 stages driven bright, AC30 2x12 | jangle, post-punk, new wave |
| Crunch | a JCM800: three 12AX7 stages, the JCM800's stack, 4x12 | punk, hard rock, classic rock rhythm |
| Lead | a Soldano SLO: Guitarix's 12AX7 feedback cascade, Mesa 4x12 | hard rock and metal leads |
| Metal | a boosted modern high-gain amp: tight boost, cascade + one more stage, the Engl's stack, High Gain 4x12 | NWOBHM chugs to speed metal |
| Heavy | a chug machine: tight boost, two more stages, the Mesa's stack scooped, a 95 Hz speaker thump, Mesa 4x12 | palm-muted chugs, modern metal |

Every voice ends in Guitarix's push-pull 6V6 power amp.

On Crunch, Lead and Metal, Bass also sets the power section's low thump (a 5150's Resonance):
their tight preamps leave the stack little low end to work on. Width is Disperse, lifted from
[Stereoid](https://github.com/legsmechanical/schwung-stereoid), which keeps everything under
150 Hz in the middle and each ear's level steady.

**How it stays light.** Each voice is its own compiled Faust class and only the one in use runs
(a voice change crossfades over 8 ms). The tubes are table lookups. The preamp, tone stack and
power amp run at twice the sample rate between half-band filters; the cabinet is a short impulse
response (177–919 taps) convolved directly. Half a second of silence and it stops computing.

```sh
scripts/gen_dsp.sh   # Faust -> src/dsp/generated/ (workstation: brew install faust)
scripts/test.sh      # native audio tests on a Hatchet strum ("calibrate" prints each voice's level)
scripts/build.sh     # cross-compile in Docker
scripts/bench.sh     # time it on the Move
scripts/install.sh   # copy to move.local (stock tree; dAVEBOx reads the same folder)
```

The library is `hatchet-amp.so`: both hosts load an audio effect from `audio_fx/<id>/<id>.so`
and ignore module.json's `dsp` (synths and MIDI effects are `dsp.so`).

```sh
python3 tools/gen_cabs.py <guitarix>/trunk/src/gx_head/engine/gx_cabinet_data.cc   # the cabinet IRs
```

`tools/render in.wav out.wav key=value…` runs a WAV through it.

## License

GPL-3.0-or-later (see LICENSE). It contains Guitarix code and data, GPL-2.0-or-later
(Hermann Meyer, James Warden, Andreas Degert, Pete Shorthose and the Guitarix team):
`src/dsp/faust/guitarix.lib` and `tonestack.dsp`, `src/dsp/gx/valve.h` and its tube tables
(unmodified), and the cabinet impulse responses in `src/dsp/gx/cab_irs.h` (resampled and
level-matched by `tools/gen_cabs.py`). See `src/dsp/gx/COPYING.guitarix`. Width's Disperse is from
Stereoid (MIT, legsmechanical).
