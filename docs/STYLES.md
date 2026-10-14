# HATCHET styles — design

Status: **steps 1-3 built (2026-10-14)**: articulations, the Style framework with 25 styles, voicings. ✅ marks what exists.

## The split

- **HATCHET is the guitar.** It turns notes into a physically modeled string performance.
- **Style is the guitarist's hands, inside HATCHET.** It *shapes what you play*: your hits keep
  their timing and their notes; the style decides how a guitarist in that genre would sound them —
  stroke direction, strum shape, voicing, muting, how long a note rings.
- **The companion (later) is the guitarist's arrangement.** A MIDI effect in front of HATCHET that
  *takes over*: hold a chord, it plays a pattern in time. It talks to HATCHET through notes and the
  control protocol below, so every pattern benefits from the guitar improving.

Principle (Josh): *as natural as possible without inferring more than we should about the player's
intent.* A style may carry a rule ("in Metal, unaccented low notes are muted") because choosing the
style is the player stating it. Nothing is inferred outside a chosen style. **Palm Mute is always
also a plain switch.**

## Toolkit — what a style is made of

Every style is a setting of these. **Custom** exposes them individually.

| Tool | Settings |
|---|---|
| **Stroke** | ✅ Alternate · Down Only · Beat 8ths · Beat 16ths |
| **Strum** | ✅ on/off · speed · string range (all / low 3 / high 4) · upstroke range (all / high 3) · roll |
| **Voicing** | ✅ Low and High Voicing either side of a split: as played · Power 5 · Power 8 · Octave · 3rds (twin harmony) · 6ths (double-stops); Key + Scale make 3rds/6ths diatonic · Lift Chords (low pad chords fretted up the neck) · Drones (open strings that are chord notes) |
| **Mute** | ✅ switch · depth · Soft Muted rule · Low Muted rule · accent velocity · split |
| **Length** | ✅ as played · choke (all / chords / upstrokes) · Ring |
| **Dead notes** | ✅ switch · Ghosts (soft hits become dead notes) |
| **Left hand** | ✅ auto legato (harmonies move with the line) · hand position · Position (Open / Up Neck) · auto vibrato (depth, rate, delay) |
| **Accent** | ✅ accent velocity opens the mute rules · (not yet: velocity to pick hardness per style) |

Not built: per-style velocity-to-pick-hardness, a "high partial triad" voicing beyond Lift Chords.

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

## Control protocol ✅ (HATCHET listens; anything can send)

For the companion, dAVEBOx automation and external MIDI, on HATCHET's channel. CCs 20–31 are
undefined in the MIDI spec and unused by either host. "Next" controls apply to the next note or
chord and then reset; the others are state.

| CC | Control | Kind | Values |
|---|---|---|---|
| 20 | Style | state | style index (0 Natural, 1 Literal, 2 Punk … see the Style list) |
| 21 | Stroke | next | 0 auto · 1–63 down · 64–127 up |
| 22 | Palm mute | state | 0 off · 1–127 on at that depth |
| 23 | Dead notes | state | ≥ 64 on |
| 24 | Choke | next | value × 2 ms (0 = none) |
| 25 | Strum speed | state | 0–127 |
| 26 | Strum range | next | 0–42 all · 43–84 low 3 · 85–127 high 4 |
| 27 | Force string | next | 1–6 = low E … high E · 0 auto |
| 28 | Force legato | next | ≥ 64: fret the next note on the sounding string instead of picking it |
| 29 | Vibrato | state | 0–127 depth |
| 30 | Last-string bend | state | 64 none · 0/127 = ± the Bend Range, on the most recently picked string only |
| 31 | Ghost | next | ≥ 64: the next pick is a dead note |

## Takeover patterns (companion, after shaping is nailed)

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

1. Engine articulations: palm mute **depth**, **dead notes**, **choke**.
2. Style framework in HATCHET (the toolkit as parameters, styles as named settings, Custom).
3. Voicing engine (power chords, octaves, double-stops, partial triads, drones), then strum
   ranges and roll.
4. The genre styles above, a family at a time, each with an audition render for Josh.
5. Control protocol. ✅
6. Companion: takeover patterns.
