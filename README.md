# HATCHET PLAYER

A guitarist for [HATCHET](../schwung-hatchet): a Schwung MIDI effect for Ableton Move that sits in
front of HATCHET in a chain. HATCHET is the guitar and the mechanics of the hands; PLAYER is the
player — it decides how a guitarist in a genre would play what you give it. Works in stock Schwung
and in dAVEBOx.

It makes no sound and spreads no strums itself. It sends HATCHET notes plus the control-protocol
CCs that say how to play them (HATCHET `docs/STYLES.md`), so it gets better whenever the guitar
does.

**Modes**
- **Shape** — you play; PLAYER shapes it. Your notes keep their timing. The Style decides stroke
  direction, voicing (power chords, octaves, twin-lead 3rds, Cropper 6ths), which notes are
  palm-muted or ghosted, choke, and carries hammer-ons and slides through a harmonized line.
- **Pattern** — hold a chord and it plays a genre pattern in time with the transport, or at its own
  tempo when nothing is running.
- **Off** — notes pass straight through, and HATCHET gets its own settings back.

**Styles** — Natural, Literal, Punk, Hardcore, Pop-Punk, Angular, Atmospheric, New Wave, Skank,
Nervous, Goth, Ethereal, Jangle, Garage, Loud-Quiet, NWOBHM, Doom, Speed Metal, Stax, Motown,
Chicken Scratch, Hard Rock, Arena, Shred-lite, Custom. A style writes PLAYER's settings (visible
and editable on its pages) and sets the feel HATCHET plays with — strum speed, roll, ring,
vibrato, neck position — as overrides. Those are HATCHET's to show and edit: its knobs show what
it is playing, and turning one there makes it yours. Mode Off hands them all back.

**Patterns** belong to a style and are named for their rhythm; Pattern lists only the current
style's, and choosing a style picks its first. Punk: 8th Downstrokes, Off-beat Stabs · Hardcore:
16th Downpicking · Pop-Punk: 16th Down-Up · Angular: Scratch & Stab, Choked 8ths · Atmospheric:
High Ostinato · New Wave: Muted 8ths · Skank: Off-beat Skank · Nervous: 16th Scratch · Goth: 16th
Drive, Sparse Stabs · Ethereal: Arpeggio · Jangle: Jangle Arpeggio, Picked Arpeggio · Garage: Dyad
8ths · Loud-Quiet: Quiet Verse, Loud Chorus · NWOBHM: Gallop, Chug & Accents · Doom: Slow Riff ·
Speed Metal: 8th Downpicking · Arena: Ring Out · Stax: Stabs on 2 & 4, Picked Figure · Motown: 16th
Stabs · Chicken Scratch: Scratch · Hard Rock: Riff with Rests, Ring Out, Shuffle · Natural (and any
style without its own): Downstrums, Down-Up 8ths, Bass-Strum.

**Pages**
- *Main:* Mode · Style · Pattern · Section (Verse palm-mutes, Chorus opens) · Intensity (below 50
  thins the weak hits, above 50 fills upstrokes) · Swing · Humanize · Latch
- *Song:* Tempo From (Host / Manual) · Tempo · Key (Host / Off / C…B) · Scale · Swing On
- *Hands:* Picking (Alternate / Down Only / Beat 8ths / Beat 16ths) · Low and High Voicing either
  side of Voice Split · Lift Chords · Legato
- *Muting:* Mute Rule (Soft Muted / Low Muted) · Chug Depth · Accent Vel · Mute Below · Ghosts ·
  Ghost Vel · Stab Length · Stab On

**Key and tempo from the host.** Key Host follows the set's key and scale: Move's in stock Schwung,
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
HATCHET's `tests/render_events` renders that file to audio.

GPL-3.0-or-later.
