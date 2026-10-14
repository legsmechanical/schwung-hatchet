# HATCHET on the dAVEBOx host — what the modules need

For the session working on the dAVEBOx host (dbx-host). Written 2026-10-14 from the HATCHET side.

**The modules.** HATCHET (`schwung-hatchet`, a `sound_generator`: a six-string physically modeled
guitar) and HATCHET PLAYER (`schwung-hatchet-player`, a `midi_fx`: hold a chord, it plays a genre
pattern into HATCHET). Both are installed in the stock tree. dbx-host's `sound_generators` and
`midi_fx` folders are symlinks to stock, so dAVEBOx already lists them. Both pass an on-device check
in stock Schwung. **Neither has been run on dAVEBOx yet.**

## 1. Key and scale through `schwung_move_info` (Josh: adding it)

The modules use upstream's `move_info.h` reader. It looks up the shim's exported
`schwung_move_info(void *out, size_t cap)` first, and maps `/schwung-move-info` only if that symbol
is absent. dbx-host currently exports a stub that returns 0, meaning "not provided". **Keep the
symbol exported:** with it absent, the reader would map the segment, which on a device that also
runs stock is stock's last-seen set, i.e. stale.

What the modules read:

| Field | Meaning |
|---|---|
| `valid` | 1 while a dAVEBOx session is running |
| `root_note` | 0 = C … 11 = B; −1 unknown (dAVEBOx's pad key) |
| `scale[24]` | scale name; `""` unknown (dAVEBOx's pad scale) |
| `tempo`, `playing` | nice to have; the modules already time from `get_beat_position` |

- **Scale names:** where a dAVEBOx scale is also one of Move's, use Move's spelling, so one name
  means one scale everywhere. For the rest, any stable names work; the modules will carry a
  table covering all 14 dAVEBOx scales.
- **Return value:** return 1 and fill the struct (`size`/`version` first; fields are append-only,
  copy `min(cap, size)`).
- **Thread:** the modules call it once in `create_instance`, then from the audio thread every
  block. It must be a copy out of memory already there: no syscalls, no locks held by non-RT
  threads.
- **Changes:** when the key or scale changes mid-session, the next read should show it. The
  modules follow live.

## 2. Pre/post-sequencer MIDI FX — what HATCHET PLAYER needs

- **Placement.** PLAYER generates notes in time from held chords.
  - Post-sequencer (sequencer → PLAYER → HATCHET) is the useful default: a clip records the
    chords you held, and the pattern is re-applied on playback, so it can still be changed later.
  - Pre-sequencer, the pattern's notes would be recorded into the clip, which bakes it in.
    That's legitimate as a deliberate choice, but not the default for PLAYER.
- **Transport.** PLAYER (and HATCHET's beat-following strokes) read `get_beat_position` from the
  host API they are given (+112 in `host_api_v1_t`, < 0 = no transport). dbx-host fills it from
  its transport (internal sequencer source); please keep it filled for MIDI FX in either position.
- **Modulation.** PLAYER will push HATCHET settings as overlays with `mod_emit_value(ctx,
  source_id, "synth", <param key>, …)`. Both hosts hand MIDI FX `subplugin_host_api` with these
  callbacks (checked in code: `chain_fx_load.c`). Please keep that true for the new positions.
- **Control CCs 20–31.** PLAYER drives HATCHET with CCs 20–31 on the track's MIDI channel (style,
  stroke, palm mute, choke, strings, legato, vibrato, bend, ghost). These must reach the synth
  unfiltered, and dAVEBOx shouldn't repurpose 20–31 on that path. Full map: HATCHET
  `docs/STYLES.md`, "Control protocol".
- **Throughput.** PLAYER sends at most 16 messages per block (the MIDI FX limit), typically up to
  6 note-offs, 4 CCs and 6 note-ons on a strum.

## 3. Checking it on the device

`schwung-hatchet/tests/device_check.py` drives a chain through the test bus. It addresses slot 0
only, refuses unless slot 0 is empty, and sends notes on cable 2, channel 1. Pointed at a dbx-host
`schwung-testd` (started after the session is up), it should run as-is once slot 0 is free. It is
the quickest way to confirm the modules, the key/scale read and the MIDI FX positions on dAVEBOx.
