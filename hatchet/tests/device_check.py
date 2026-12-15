"""On-device check of Hatchet (+ Hatchet PLAYER) in a real chain, through the
schwung test bus. Loads into SLOT 0 and empties it again afterwards — run it
only when slot 0 is empty (it refuses otherwise).

    ssh ableton@move.local 'SCHWUNG_TEST_PORT=47779 nohup setsid \\
        /data/UserData/schwung/bin/schwung-testd > /data/UserData/testd.log 2>&1 < /dev/null &'
    ssh -f -N -L 47779:127.0.0.1:47779 ableton@move.local
    SCHWUNG_TEST_PORT=47779 PYTHONPATH=<schwung>/tools/pytest-schwung/src python3 tests/device_check.py

Notes reach the synth on CABLE 2, channel 1 (a cable-0 pad injection is
broadcast to audio FX only and never reaches a synth — see schwung's
tests/e2e/test_voice_contract.py). Slot 0 must receive on channel 1.
"""
import re, subprocess, sys, time
from schwung_bus.client import SchwungBus

fails = 0
def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    if not ok: fails += 1

def rd(bus, key, tries=8):
    """A param read has three answers; an error is 'no information', not ''."""
    for _ in range(tries):
        try: return bus.get_param(key, overtake=False).strip()
        except Exception: bus.wait_frame(4)
    return None

def put(bus, key, val):
    for _ in range(5):
        try: bus.set_param(key, val, overtake=False); return
        except Exception: bus.wait_frame(4)
    raise RuntimeError("could not set " + key)

def note(bus, n, on, vel=100):
    bus.inject_midi(bytes([0x29, 0x90, n, vel]) if on else bytes([0x28, 0x80, n, 0]))
    bus.wait_frame(3)

def slot0_synth_us(seconds):
    """Peak per-block render time of slot 0's synth, from [spi_timing] lines
    logged while we waited (one line every 5 s)."""
    t0 = time.time(); time.sleep(seconds)
    log = subprocess.run(["ssh", "-o", "BatchMode=yes", "ableton@move.local",
                          "tail -n 4000 /data/UserData/schwung/debug.log | grep 'Slot synth max' | tail -n 3"],
                         capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
    vals = [int(m) for m in re.findall(r"Slot synth max\(us\): s0=(\d+)", log)]
    return vals

with SchwungBus() as bus:
    if rd(bus, "synth_module") not in ("", None) or rd(bus, "midi_fx_count") not in ("0", None):
        print("slot 0 is not empty — refusing to touch it"); sys.exit(2)
    if rd(bus, "slot:receive_channel") != "1":
        print("slot 0 does not receive on channel 1"); sys.exit(2)
    try:
        # ---- Hatchet alone ----
        put(bus, "synth:module", "hatchet")
        hier = None
        for _ in range(60):
            bus.wait_frame(5)
            hier = rd(bus, "synth:ui_hierarchy", tries=1)
            if hier and "Hatchet" in hier: break
        check(bool(hier and "Hatchet" in hier), "Hatchet loads into a stock slot and serves its pages")
        check(rd(bus, "synth_module") == "hatchet", "the slot reports hatchet as its synth")
        # chain_params is larger than one test-bus line (4 KiB): fetch it through a device-side file
        bus.dump_param_to_file("synth:chain_params", "/tmp/hatchet_cp.json", overtake=False)
        cp = subprocess.run(["ssh", "-o", "BatchMode=yes", "ableton@move.local", "cat /tmp/hatchet_cp.json; rm -f /tmp/hatchet_cp.json"],
                            capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
        check(cp.count('"key"') >= 30, "it serves its typed parameter table (%d params)" % cp.count('"key"'))
        put(bus, "synth:ring", "100"); bus.wait_frame(10)
        check(rd(bus, "synth:ring") == "100.000", "a setting can be written and read back")
        # Hatchet's own presets, as Plank's: root page browses them
        check(rd(bus, "synth:preset_count") == "14" and rd(bus, "synth:preset_name") == "Standard",
              "Hatchet serves its 14 presets, starting on Standard")
        put(bus, "synth:preset", "6"); bus.wait_frame(10)
        check(rd(bus, "synth:preset_name") == "Jazz Box" and rd(bus, "synth:pickup") == "7" and rd(bus, "synth:ring") == "0.000",
              "choosing a preset loads it (Jazz Box: HB Neck, Ring back to 0)")
        put(bus, "synth:preset", "0"); bus.wait_frame(10)
        put(bus, "synth:ring", "100"); bus.wait_frame(10)

        for n in (40, 47, 52, 56, 59, 64): note(bus, n, True, 110)
        bus.wait_frame(30)
        check(rd(bus, "synth:polyphony") == "6", "an E chord on cable 2 sounds six strings")
        us = slot0_synth_us(11)
        print("      slot 0 synth peak per block, chord ringing: %s us" % us)
        check(bool(us) and max(us) < 1200, "six ringing strings stay well inside the block budget on the device")
        for n in (40, 47, 52, 56, 59, 64): note(bus, n, False)
        bus.wait_frame(30)
        check(rd(bus, "synth:polyphony") == "0", "letting go frees the strings")

        # ---- Hatchet PLAYER in front ----
        put(bus, "synth:ring", "0")
        put(bus, "midi_fx1:module", "hatchet-player")
        ok = False
        for _ in range(60):
            bus.wait_frame(5)
            if rd(bus, "midi_fx_count", tries=1) == "1": ok = True; break
        check(ok, "Hatchet PLAYER loads as the slot's MIDI effect")
        # Wire Choke stops the strings after every hit (D-D-...), so the rhythm is
        # visible as polyphony going 3, 0, 3, 0 — a pattern that lets chords ring
        # into the next hit never shows 0.
        put(bus, "midi_fx1:mode", "Pattern"); put(bus, "midi_fx1:pattern", "Wire Choke"); bus.wait_frame(10)
        check(rd(bus, "midi_fx1:pattern") == "2A" and rd(bus, "midi_fx1:groove") == "2A Choked 8ths", "an old pattern name chooses its style's pattern (2A, Groove 2A Choked 8ths)")
        check(rd(bus, "midi_fx1:style") == "5", "... and its style, Angular, in the player")
        for n in (52, 56, 59): note(bus, n, True)
        seen = set()
        for _ in range(40):                       # ~1.2 s of the pattern running
            bus.wait_frame(10)
            p = rd(bus, "synth:polyphony", tries=1)
            if p is not None: seen.add(p)
        check("3" in seen and "0" in seen, "the player strikes and lets go in rhythm (polyphony seen: %s)" % sorted(seen))
        for n in (52, 56, 59): note(bus, n, False)
        bus.wait_frame(40)
        check(rd(bus, "synth:polyphony") == "0", "letting go of the chord stops the player and Hatchet")

        # ---- Shape: what you play, as the style plays it ----
        put(bus, "midi_fx1:mode", "Shape"); put(bus, "midi_fx1:style", "Punk"); bus.wait_frame(10)
        note(bus, 40, True, 120); bus.wait_frame(20)
        check(rd(bus, "synth:polyphony") == "3", "Shape, Punk: one low E sounds as a three-string power chord")
        note(bus, 40, False); bus.wait_frame(30)
        check(rd(bus, "synth:polyphony") == "0", "... and letting go of it lets go of all three")
        put(bus, "midi_fx1:style", "Ethereal"); bus.wait_frame(10)
        check(rd(bus, "synth:ring") == "100.000", "the style's feel reaches Hatchet as an override: its saved Ring is untouched")
        print("      player key from the host: %s, tempo %s" % (rd(bus, "midi_fx1:key_now"), rd(bus, "midi_fx1:tempo_now")))
        check(rd(bus, "midi_fx1:key_now") not in (None, ""), "the player reads a key (Move's, or Off when the host gives none)")
        put(bus, "midi_fx1:pattern", "1B")
        check(rd(bus, "midi_fx1:pattern") == "1B" and rd(bus, "midi_fx1:groove") not in (None, ""), "Pattern is a code (1B); Groove names it (%s)" % rd(bus, "midi_fx1:groove"))

        # ---- Hatchet AMP after it, and a built-in preset that sets all three ----
        put(bus, "fx1:module", "hatchet-amp")
        for _ in range(60):
            bus.wait_frame(5)
            if rd(bus, "fx1:voice", tries=1) not in (None, ""): break
        check(rd(bus, "fx1:voice") == "Crunch", "Hatchet AMP loads after them (voice %s)" % rd(bus, "fx1:voice"))
        n = rd(bus, "midi_fx1:preset_count")
        check(n is not None and int(n) >= 30, "PLAYER serves its built-in presets (%s)" % n)
        put(bus, "midi_fx1:preset", "Thrash Machine"); bus.wait_frame(20)
        check(rd(bus, "midi_fx1:preset_name") == "Thrash Machine" and rd(bus, "synth:pickup") == "5", "a preset loads: PLAYER on it, Hatchet's pickup set (HB Bridge)")
        note(bus, 40, True, 110); bus.wait_frame(20); note(bus, 40, False); bus.wait_frame(20)
        check(rd(bus, "fx1:voice") == "Heavy" and rd(bus, "fx1:gain") == "60", "... and the first note takes its amp to Hatchet AMP (voice %s, gain %s)" % (rd(bus, "fx1:voice"), rd(bus, "fx1:gain")))

        # ---- Style Sound: a style sets guitar + amp like its first preset (Goth Drive) ----
        # Guitar from PLAYER's tick (reaches the synth at once); amp with the next
        # note through process_midi (on stock, tick output never reaches audio FX).
        put(bus, "midi_fx1:style_snd", "On"); put(bus, "midi_fx1:style", "Goth"); bus.wait_frame(20)
        check(rd(bus, "synth:pickup") == "3", "Style Sound: Goth sets Hatchet's pickup at once (%s, was 5)" % rd(bus, "synth:pickup"))
        check(rd(bus, "fx1:voice") == "Heavy", "... and holds the amp until a note (voice %s)" % rd(bus, "fx1:voice"))
        note(bus, 40, True, 110); bus.wait_frame(20); note(bus, 40, False); bus.wait_frame(20)
        check(rd(bus, "fx1:voice") == "Chime" and rd(bus, "fx1:gain") == "40" and rd(bus, "fx1:room") == "40",
              "... then the note takes Goth's amp to Hatchet AMP (voice %s, gain %s, room %s)" % (rd(bus, "fx1:voice"), rd(bus, "fx1:gain"), rd(bus, "fx1:room")))
        put(bus, "midi_fx1:style_snd", "Off"); put(bus, "midi_fx1:style", "Doom"); bus.wait_frame(20)
        note(bus, 40, True, 110); bus.wait_frame(20); note(bus, 40, False); bus.wait_frame(20)
        check(rd(bus, "synth:pickup") == "3" and rd(bus, "fx1:voice") == "Chime", "Style Sound Off: Doom changes neither guitar nor amp (pickup %s, voice %s)" % (rd(bus, "synth:pickup"), rd(bus, "fx1:voice")))
    finally:
        put(bus, "fx1:module", "")
        put(bus, "midi_fx1:module", "")
        put(bus, "synth:module", "")
        bus.wait_frame(30)
        check(rd(bus, "synth_module") in ("", None) and rd(bus, "midi_fx_count") in ("0", None) and rd(bus, "fx1:voice", tries=2) in ("", None), "slot 0 is empty again")

print("\n%d FAILED" % fails if fails else "\nall passed")
sys.exit(1 if fails else 0)
