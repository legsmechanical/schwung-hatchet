# HATCHET AMP

A lightweight guitar amp and speaker cabinet for [Schwung](https://github.com/charlesvestal/schwung)
on Ableton Move: an audio effect, built to sit behind [HATCHET](../schwung-hatchet) but fine
behind any guitar. About 65 µs per 128-frame block on the Move — a fraction of a neural amp
capture — so it can sit on every guitar track. Works in stock Schwung and in dAVEBOx.

**Knobs** — Voice · Gain · Bass · Mid · Treble · Presence · Cab · Level, and Width in the list
below them.

- **Voice**: Clean (Twin-style), Crunch (JCM800-style), Lead (Mark-style), Metal Rhythm
  (5150-style: tight, scooped), Metal Lead (SLO-style: fuller mids, spongier). Each voice is its
  own gain staging, tone-stack circuit and power-amp feel. At the same Gain the voices are
  loudness-matched, so switching changes the character, not the level.
- **Gain** is the preamp. On the metal voices the knob's range is spread so low Gain is a crunch;
  Metal Rhythm at 65 and Metal Lead at 75 are the settings the voices were tuned at.
- **Bass / Mid / Treble** are the voice's tone-stack circuit (they interact, like the real one);
  **Presence** is the power amp's top end.
- **Cab**: 1x12 Open, 2x12 Alnico, 4x12 Closed, None (for a cabinet IR or NAM after it).
- **Level**: output, dB.
- **Width**: 0 is mono, as one miked cabinet is. Turning it up spreads the amp across the stereo
  field with Disperse (lifted from [Stereoid](../schwung-stereoid), MIT) while keeping everything
  under 150 Hz in the middle and each ear's level steady. The mono sum is the dry amp.

**How it works.** The gain stages (`src/dsp/faust/amp_common.lib`, `pre`) run at twice the sample
rate between half-band filters so the clipping aliases less; the tone stack (Faust's
`tonestacks.lib` component models), power amp with supply sag, and an eleven-biquad cabinet
(`post`) run at the normal rate. Silence in for half a second and the amp stops computing.

```sh
scripts/gen_dsp.sh   # Faust -> src/dsp/generated/ (workstation: brew install faust)
scripts/test.sh      # native audio tests, no device ("calibrate" prints each voice's level)
scripts/build.sh     # cross-compile in Docker
scripts/bench.sh     # time it on the Move
scripts/install.sh   # copy to move.local (stock tree; dAVEBOx reads the same folder)
```

`tools/render in.wav out.wav key=value…` runs a WAV through it.

MIT (see LICENSE).
