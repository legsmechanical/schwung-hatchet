# Hatchet styles — design

Status: **built (2026-10-14)**: articulations, styles, voicings, control protocol, Hatchet PLAYER
with Shape and Pattern modes. Reworked the same day so that each thing is decided in one place.

## The split

- **Hatchet is the guitar and the mechanics of the hands.** Strings, pickups, the pick; how a
  chord is strummed (speed, range, roll); palm mute, dead notes, choke; hammer-ons, pull-offs and
  slides; which string a note goes on (hand position); vibrato; open-string drones. It decides
  nothing about genre. Played on its own it is a plain, natural guitar.
- **Hatchet PLAYER is the guitarist.** Its **Style** decides how a guitarist in a genre plays what
  you give it — stroke direction, voicing, which notes are muted or ghosted, choke, legato — and
  tells Hatchet through notes and the control protocol below. **Shape** mode shapes what you play
  (your hits keep their timing and notes); **Pattern** mode takes over: hold a chord, it plays.
- Each decision is made once. Hatchet does not re-interpret what PLAYER sends: a note PLAYER says
  is muted is muted, a note it says to fret from another is fretted, nothing else is added.

Principle (Josh): *as natural as possible without inferring more than we should about the player's
intent.* A style may carry a rule ("in Metal, unaccented low notes are muted") because choosing the
style is the player stating it. Nothing is inferred outside a chosen style. **Palm Mute is always
also a plain switch** on Hatchet.

## Toolkit — what a style is made of

Every style is a setting of these. The guitarist's decisions are on PLAYER's pages; the feel
(strum, ring, vibrato, position) is shown and edited on Hatchet, where the style sets it as
overrides. **Custom** keeps whatever they are set to.

| Tool | Settings | Reaches Hatchet as |
|---|---|---|
| **Stroke** | Alternate · Down Only · Beat 8ths · Beat 16ths | CC 21 on each stroke |
| **Strum** | on/off · speed · string range (all / low 3 / high 4) · upstroke range (all / high 3) · roll | feel overrides |
| **Voicing** | Low and High Voicing either side of a split: as played · Power 5 · Power 8 · Octave · 3rds (twin harmony) · 6ths (double-stops); Key + Scale make 3rds/6ths diatonic · Lift Chords · Drones | the extra notes; Drones as an override |
| **Mute** | Mute Rule (Soft Muted / Low Muted) · depth · accent velocity · split | CC 102 per note |
| **Length** | choke (all / chords / upstrokes) · Ring | CC 24 per stroke; Ring override |
| **Dead notes** | Ghosts (soft hits become dead notes) | CC 31 per note |
| **Left hand** | Legato (a harmonized line moves together) · Hand Pos · Position (Open / Up Neck) · vibrato (depth, rate, delay) | CC 103 per note; overrides |

Mute depths are against Hatchet's palm mute curve (900·d² dB/s): about 40% is a half mute, 58% a
medium chug, 75% a tight chug.

## The styles

Grouped by Josh's genres. Each lists the idiom, then how the style shapes a pad performance.

### Punk — Ramones, Sex Pistols, Buzzcocks, The Clash, Dead Kennedys
- Idiom: relentless 8th-note **downstrokes**, power chords low on the neck, tight fast strums,
  palm-muted verses into open choruses.
- Shaping: downstrokes only · one note → R58 power chord · strum low 3 strings, very tight ·
  velocity mute rule (soft = muted, hard = open) · hard pick.
- Variants: **Punk** (Ramones/Pistols), **Hardcore** (faster, more mute), **Pop-punk/Buzzcocks**
  (alternate on 16ths, brighter).

### Post-punk — Joy Division, Gang of Four, Wire, Siouxsie, The Cure (early), PiL, Television
- Idiom: angular single-note lines high on the neck, octaves and dyads, choppy scratchy strums
  (Gang of Four), thin bright tone, space between notes.
- Shaping: single notes → optional octave · chords → high partial triads, choked · dead-note
  scratches when hit soft · hand position up the neck · no legato smoothing.
- Variants: **Angular** (Gang of Four/Wire: choke + dead notes), **Atmospheric** (Joy
  Division/early Cure: let ring, high single notes, slow roll).

### New wave — The Cars, Blondie, The Police, Talking Heads, Devo, Elvis Costello
- Idiom: palm-muted 8th-note chugs under clean verses (The Cars), upstroke skanks (Police),
  add9/sus2 partial voicings, clean and chorused.
- Shaping: 8th pendulum · velocity mute rule with a lighter mute · high partial chords · choke on
  upstrokes · upstrokes on high 3 strings.
- Variants: **New Wave** (Cars/Blondie), **Skank** (Police: off-beat upstrokes, choked),
  **Nervous** (Talking Heads/Devo: 16ths, dead notes, tight).

### Goth — Sisters of Mercy, Bauhaus, The Cure, Siouxsie, The Cult, Fields of the Nephilim
- Idiom: ringing chords with open-string drones, arpeggiated chord tones left to ring, high minor
  voicings; the chorus/flange/delay is the amp chain's job.
- Shaping: Ring held up · chords → **roll** (slow arpeggiated strum) · open-string drones added ·
  single notes ring through · sympathetic coupling up.
- Variants: **Goth** (Sisters/Cult: driving, rolled), **Ethereal** (Cure/Cocteau-adjacent: high,
  slow, let ring).

### Indie — The Smiths, Pixies, Pavement, The Strokes, Interpol, R.E.M.
- Idiom: Johnny Marr jangle (arpeggios with open strings ringing), Strokes dyads and palm-muted
  8ths, R.E.M. picked arpeggios, Pixies quiet/loud.
- Shaping: chords → open-position arpeggiation with drones (jangle) · single notes → optional
  dyad · light 16th pendulum strums.
- Variants: **Jangle** (Marr/R.E.M.), **Garage** (Strokes: dyads, mute rule, tight), **Loud-Quiet**
  (Pixies: velocity drives mute AND pick hardness hard).

### Classic metal — Black Sabbath, Judas Priest, Iron Maiden, Dio, Motörhead
- Idiom: power chords, palm-muted **gallops** (Maiden), chugs with open accents (Priest), Iommi's
  heavy slow riffs with bends, twin harmony leads, wide vibrato (Dio-era leads), legato runs.
- Shaping: low register → power chords with the register mute rule (low muted unless accented) ·
  downstrokes for 8ths, alternate for faster · high register → single-note lead with auto legato
  and wide delayed vibrato · optional twin harmony (needs a key).
- Variants: **NWOBHM** (Maiden/Priest: gallops, twin leads), **Doom** (Sabbath: slower, heavier,
  let chords ring, bends), **Speed** (Motörhead: downstroke fury, more open).

### Soul — Steve Cropper, Curtis Mayfield, Motown/Funk Brothers, Stax, Al Green, Nile Rodgers
- Idiom: double-stops in 6ths with slides (Cropper), Mayfield hammer-on embellishments,
  chicken-scratch 16ths with dead notes, short chord stabs on 2 and 4, high partial triads.
- Shaping: single notes → optional double-stop in 6ths · chords → top 3–4 strings, choked stabs ·
  16th pendulum · soft hits = dead-note scratches · auto legato with small grace hammer-ons.
- Variants: **Stax/Memphis** (Cropper: 6ths, stabs), **Motown** (choked high stabs),
  **Chicken Scratch** (16th dead notes, funk-leaning).

### Hard rock — AC/DC, Led Zeppelin, Aerosmith, Van Halen, Guns N' Roses, Thin Lizzy
- Idiom: open-string riffs, power chords that ring through rests, partial chords, blues
  hammer/pull licks, big bends with vibrato, Thin Lizzy twin leads.
- Shaping: power chords that ring (Ring part-way up) · accents open · alternate picking · auto
  legato · moderate auto vibrato on held notes · open-position preference.
- Variants: **Hard Rock** (AC/DC/Zeppelin), **Arena** (wider strums, more ring),
  **Shred-lite** (legato runs, wide vibrato).

### Utility
- **Natural** ✅ (today's defaults) · **Literal** (no shaping at all: exactly what arrives) ·
  **Custom** (the individual tools).

## Control protocol ✅ (Hatchet listens; anything can send)

For Hatchet PLAYER, dAVEBOx automation, a sequencer or a controller, on Hatchet's channel. All the
CCs used are undefined in the MIDI spec. Four kinds:

- **next** — applies to the next note or chord, then resets.
- **per-note** — latched onto every note-on that follows it in the same block, then spent; a
  value sent after the last note-on of a block waits for the next note.
- **feel** — an **override** of one of Hatchet's settings. Overrides sit on top of the saved
  values and never change them: they are not saved, CC 119 clears them all, loading a state
  clears them, and turning that setting on Hatchet yourself takes it back.
- **state** — stays until changed.

| CC | Control | Kind | Values |
|---|---|---|---|
| 21 | Stroke | next | 0 Hatchet decides · 1–63 down · 64–127 up |
| 22 | Palm mute | feel | 0 off · 1–127 on at that depth |
| 23 | Dead notes | feel | ≥ 64 on |
| 24 | Choke | next | value × 2 ms (0 = none, even if Hatchet's Choke is set) |
| 25 | Strum speed | feel | 0–127 |
| 26 | Strum range | next | 0–42 all · 43–84 low 3 · 85–127 high 4 |
| 27 | Force string | next | 1–6 = low E … high E · 0 auto |
| 28 | Force legato | next | ≥ 64: fret the next note on the string sounding last |
| 29 | Vibrato | feel | 0–127 depth |
| 30 | String bend | state | 64 none · 0/127 = ± the Bend Range, on what was picked last |
| 31 | Ghost | per-note | ≥ 64: a dead note |
| 102 | Note mute | per-note | 0 open · 1–127 palm-muted at that depth (the heavier of this and the Palm Mute switch wins) |
| 103 | Legato from | the next note-on | the note to fret it from: the string sounding that note is fretted, not picked. A harmonized step sends 103 + note-on for each voice. If no string can, the note is picked. A release of that note in the same instant is held until after the hammer. |
| 104 | Drones | feel | ≥ 64 on |
| 106 | Roll | feel | 0–127 → 0–150 ms |
| 107 | Ring | feel | 0–127 |
| 108 | Vib rate | feel | 0–127 → 2–9 Hz |
| 109 | Vib delay | feel | 0–127 → 0–1000 ms |
| 110 | Position | feel | ≥ 64 Up Neck |
| 111 | Strum range (default) | feel | as CC 26 |
| 112 | Up range | feel | ≥ 64 High 3 |
| 113 | Auto legato | feel | ≥ 64 on |
| 114 | Hand pos | feel | ≥ 64 on |
| 115 | Strum | feel | ≥ 64 on |
| 119 | Clear overrides | — | any value |

The pitch wheel bends what was picked last: one string, or both strings of a double-stop (all
strings with Bend set to All Strings). Vibrato shakes a held lead note or double-stop, never a
chord.

## Takeover patterns (Hatchet PLAYER, Pattern mode) ✅

Since 2026-10-14 each pattern belongs to one style and is named for its rhythm ("Gallop",
"Off-beat Stabs"); the Pattern knob lists only the current style's. The band names below are
what each was written after.

Per genre, hold a chord and it plays. A first list to grow from:

- **Punk:** straight 8th downstrokes · verse mute / chorus open · Clash off-beat stabs ·
  Buzzcocks 16ths.
- **Post-punk:** Gang of Four scratch-and-stab · Joy Division high single-note ostinato over root
  · Wire choked 8ths.
- **New wave:** Cars muted 8ths · Police skank · Talking Heads 16th scratch.
- **Goth:** Sisters 16th-roll drive · Cure arpeggio · Bauhaus sparse stabs with ring.
- **Indie:** Marr jangle arpeggios · Strokes 8th dyads · R.E.M. picked arpeggio · Pixies
  quiet-verse/loud-chorus.
- **Metal:** Maiden gallop · Priest chug-with-accents · Sabbath slow riff with ring · Motörhead
  8th downstrokes · Dio power-chord-and-ring.
- **Soul:** Stax 2-and-4 stabs · Mayfield hammer-on figure · Motown 16th choke · chicken scratch.
- **Hard rock:** AC/DC open-string riff with rests · Zeppelin power chords with ring · Lizzy
  shuffle.

Controls: Pattern, Intensity, Mute/Open (verse/chorus), Swing, Humanize, Fill pad.

## Build order

1. Engine articulations: palm mute depth, dead notes, choke. ✅
2. Style framework, voicings, strum ranges and roll. ✅
3. The genre styles. ✅
4. Control protocol. ✅
5. Hatchet PLAYER: takeover patterns. ✅
6. The split (2026-10-14): styles and the shaping toolkit move to PLAYER (Shape mode); Hatchet
   keeps the mechanics; feel overrides; key and tempo from the host. ✅
