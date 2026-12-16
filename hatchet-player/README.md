# Hatchet PLAYER

A guitarist for [Hatchet](../hatchet): a Schwung MIDI effect for Ableton Move that sits in
front of Hatchet in a chain. Hatchet is the guitar and the mechanics of the hands; PLAYER is the
player — it decides how a guitarist in a genre would play what you give it. Works in stock Schwung
and in dAVEBOx.

## User guide

**Set it up.** Put Hatchet PLAYER in a slot's MIDI effect, **Hatchet** in its instrument and
**Hatchet AMP** in its audio effect. Installing Hatchet PLAYER from Schwung Manager installs the
other two. In dAVEBOx, set the MIDI effect's Position to **Post**: dAVEBOx records notes, not the
controls PLAYER sends with them, so in Pre a recording loses the strokes, mutes and slides.

**Start from a preset.** The Presets page holds a few dozen whole rigs: a style, a pattern, the
guitar's sound and Hatchet AMP's. The amp changes with the first note you play after loading one.

**Mode** (knob 1)
- **Shape**: you play, and PLAYER plays it the way the Style's guitarist would: stroke
  direction, voicing, which notes are palm-muted or ghosted, hammer-ons and slides.
- **Pattern**: hold a chord and it plays a pattern in time with the transport (or at its own
  Tempo when nothing is running). **Latch** keeps it playing after you let go.
- **Off**: notes pass straight through.

**Style** (knob 2) is the genre: punk, post-punk, new wave, goth, indie, metal, soul, funk, hard
rock and more. It sets how PLAYER plays and the guitar's feel. With **Style Sound** On (the
default), choosing a style also sets the guitar's sound at once and the amp's with your next
note, the way that style's first preset does.

**Pattern** (knobs 3 and 4) is a code, 1A to 4D: the number is the groove and the letter its
variation (A the main figure, B busier, C sparser, D a break). A code the style does not have
rests and reads `---`. Knob 4, beside it, is the same choice by name ("1A Gallop"). A change made
while it plays waits for the next bar (**Change At** on the Song page sets that).

Style and the pattern name open as a list: hold the knob and click the jog.

Every knob is described under **Parameters** below.

## How it fits the suite

```
your notes ─► Hatchet PLAYER ──notes + how to play them──► Hatchet ──audio──► Hatchet AMP
                   │                                                              ▲
                   └──────────── amp settings, with the next note ────────────────┘
```

- **Hatchet PLAYER is the guitarist.** It makes no sound. It sends Hatchet notes, plus controls
  that say how to play each one: stroke direction, palm mute, dead note, choke, which string,
  hammer-on or slide. Hatchet does the playing; PLAYER decides what is played.
- **Who owns a setting.** A style sets Hatchet's feel (strum speed, roll, ring, vibrato, neck
  position) as overrides. Hatchet's knobs show what is playing; turn one there and it is yours
  again. Mode Off hands every setting back.
- **Two preset banks.** PLAYER's 33 set the whole chain: style and pattern, Hatchet's sound and
  Hatchet AMP's. Hatchet's own 14 are for playing it without PLAYER.
- **Style Sound** (On by default): choosing a style also sets the guitar at once and the amp with
  your next note, the way that style's first preset does.
- **Why the amp waits for a note.** Schwung passes a MIDI effect's output to the audio effect
  only alongside notes, so PLAYER sends Hatchet AMP's settings with the next note it plays.

## Parameters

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
| | **Key**, **Scale** | Host follows the set's (Move's, or dAVEBOx's); or pick one. Harmonized voicings use them |
| | **Swing On** | Swing 16ths or 8ths |
| | **Change At** | When a style or pattern change made while playing lands: Now, 1/16, 1/8, 1/4, 1/2 or 1 bar (the default) |
| | **Speed** | Plays the pattern at /4, /2, x1 (the default), x2 or x4 its written speed: each detent doubles or halves it, so x2 turns a part in 8ths into 16ths. Swing and Change At stay on the song's beat. Choosing a preset puts it back to x1 |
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

---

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

**Style Sound**, Off, leaves a style changing only how the guitar is played. A style with no
preset of its own (Literal, Shred-lite, Custom) sends nothing. A new PLAYER never retunes the
guitar it is put in front of.

**Key, scale and tempo from the host.** Key Host follows the set's key and Scale Host its scale,
each on its own (a key by hand over the set's scale, or the reverse): Move's in stock Schwung,
read through Schwung's `move_info.h` (`src/dsp/move_info.h`, MIT, Charles Vestal), and
dAVEBOx's through the same record. With no key from the host, or a scale that has no seven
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
