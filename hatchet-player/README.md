# Hatchet PLAYER

A guitarist for [Hatchet](../schwung-hatchet): a Schwung MIDI effect for Ableton Move that sits in
front of Hatchet in a chain. Hatchet is the guitar and the mechanics of the hands; PLAYER is the
player — it decides how a guitarist in a genre would play what you give it. Works in stock Schwung
and in dAVEBOx.

It makes no sound and spreads no strums itself. It sends Hatchet notes plus the control-protocol
CCs that say how to play them (Hatchet `docs/STYLES.md`), so it gets better whenever the guitar
does.

**Modes**
- **Shape** — you play; PLAYER shapes it. Your notes keep their timing. The Style decides stroke
  direction, voicing (power chords, octaves, twin-lead 3rds, Cropper 6ths), which notes are
  palm-muted or ghosted, choke, and carries hammer-ons and slides through a harmonized line.
- **Pattern** — hold a chord and it plays a genre pattern in time with the transport, or at its own
  tempo when nothing is running.
- **Off** — notes pass straight through, and Hatchet gets its own settings back.

**Styles** — Natural, Literal; punk: Punk, Hardcore, Pop-Punk; post-punk: Angular, Atmospheric,
Motorik; new wave: New Wave, Skank, Nervous; goth: Goth, Ethereal; indie: Jangle, Garage,
Loud-Quiet, Shoegaze; metal: NWOBHM, Doom, Speed Metal, Thrash; soul: Stax, Motown, Chicken
Scratch, Funk; hard rock: Hard Rock, Arena, Glam; Shred-lite, Custom. A style writes PLAYER's
settings (visible and editable on its pages) and sets the feel Hatchet plays with — strum speed,
roll, ring, vibrato, neck position — as overrides. Those are Hatchet's to show and edit: its knobs
show what it is playing, and turning one there makes it yours. Mode Off hands them all back.

**Patterns** — 248, in a library per style (`tools/patterns.py` writes `src/dsp/patterns.h`).
Each style has 3–4 grooves, numbered, and variations of each, lettered: **A** the main figure,
**B** busier, **C** sparser, **D** a break. Pattern is the fixed codes 1A–4D, the same in every
style, so an automated value always means one code; a code the style lacks plays nothing and
reads `---`. The knob beside it lists the style's own patterns by name ("1A Gallop", "2A Chug &
Accents"), and the two draw as one cell. Choosing a style picks its 1A.
Literal, Shred-lite and Custom play Natural's (Downstrums, Down-Up 8ths, Bass-Strum). Saved sets
keep style and pattern by name, so adding patterns never changes what one plays.

**Pages**
- *Main:* Mode · Style · Pattern · Intensity (below 50
  thins the weak hits, above 50 fills upstrokes) · Swing · Style Sound · Latch
- *Song:* Tempo From (Host / Manual) · Tempo · Key (Host / Off / C…B) · Scale (Host / Major…) ·
  Swing On · Change At (Now / 1/16 / 1/8 / 1/4 / 1/2 / 1-bar: when a Style or Pattern change
  made while playing takes effect — dAVEBOx's Launch choices; default 1-bar)
- *Hands:* Picking (Alternate / Down Only / Beat 8ths / Beat 16ths) · Low and High Voicing either
  side of Voice Split · Lift Chords · Legato · Humanize

**Style Sound** (On by default): choosing a style also sets the guitar and Hatchet AMP the way
that style's first preset does — the guitar at once, the amp with the next note you play. Off, a
style changes only how the guitar is played. A style with no preset of its own (Literal,
Shred-lite, Custom) sends nothing. A new PLAYER never retunes the guitar it is put in front of.
- *Muting:* Mute Rule (Soft Muted / Low Muted) · Chug Depth · Accent Vel · Mute Below · Ghosts ·
  Ghost Vel · Stab Length · Stab On

**Key, scale and tempo from the host.** Key Host follows the set's key and Scale Host its scale,
each on its own (a key by hand over the set's scale, or the reverse): Move's in stock Schwung,
read through Schwung's `move_info.h` (`src/dsp/move_info.h`, MIT, Charles Vestal); dAVEBOx's once
its host publishes it through the same record. Until then, or with a scale that has no seven
notes (whole tone, diminished), harmonies use parallel intervals. Pentatonic and blues scales
harmonize in their parent major or minor. Tempo Host uses the host's tempo when no transport is
running, and falls back to the Tempo setting.

```sh
scripts/test.sh      # native tests, no device
scripts/build.sh     # cross-compile in Docker
scripts/install.sh   # copy to move.local (stock tree; dAVEBOx reads the same folder)
```

`tools/scenario` writes the MIDI PLAYER sends over a progression (Pattern, or `shape:<Style>`);
Hatchet's `tests/render_events` renders that file to audio.

GPL-3.0-or-later.
