# HATCHET PLAYER

A guitarist for [HATCHET](../schwung-hatchet): a Schwung MIDI effect for Ableton Move that sits in
front of HATCHET in a chain. Hold a chord and it plays a genre pattern in time — with the
transport, or at its own tempo when nothing is running. Works in stock Schwung and in dAVEBOx.

It makes no sound and spreads no strums itself. It sends HATCHET the notes of each hit and the
control-protocol CCs that say how to play them (HATCHET `docs/STYLES.md`): stroke direction, palm
mute, which strings, dead notes, and the style the pattern was written for.

**Patterns** — punk (Punk 8ths, Hardcore, Clash Stabs, Buzzcocks 16ths), post-punk (Gang of Four,
Joy Div Ostinato, Wire Choke), new wave (Cars Chug, Police Skank, Heads Scratch), goth (Sisters
Drive, Cure Arpeggio, Bauhaus Stabs), indie (Marr Jangle, Strokes 8ths, REM Arpeggio, Pixies
Verse/Chorus), classic metal (Maiden Gallop, Priest Chug, Sabbath Riff, Motorhead 8ths, Dio Ring),
soul (Stax 2 and 4, Mayfield Figure, Motown 16ths, Chicken Scratch), hard rock (ACDC Riff,
Zeppelin Ring, Lizzy Shuffle), and Downstrums / Down-Up 8ths / Folk Bass-Strum.

**Controls** — Pattern · Section (Verse palm-mutes the strums, Chorus opens them) · Intensity
(below 50 thins the weak hits, above 50 fills upstrokes) · Swing and Swing On (16ths, or 8ths for a
shuffle) · Humanize · Set Style (send HATCHET the pattern's style) · Latch · Mute Depth · Tempo
(used only when no transport runs) · Mode (Off passes notes straight through).

```sh
scripts/test.sh      # native tests, no device
scripts/build.sh     # cross-compile in Docker
scripts/install.sh   # copy to move.local (stock tree; dAVEBOx reads the same folder)
```

GPL-3.0-or-later.
