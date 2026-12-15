"""On-device check of the Hatchet suite under dAVEBOx (dbx-host), through
dAVEBOx's own note path. TAKES OVER dAVEBOx track 1 / chain slot 0: run it only
in a session you do not need.

    ssh ableton@move.local 'SCHWUNG_TEST_PORT=47781 nohup setsid \
        /data/UserData/dbx-host/bin/schwung-testd > /data/UserData/testd-dbx.log 2>&1 < /dev/null &'
    ssh -f -N -L 47781:127.0.0.1:47781 ableton@move.local
    SCHWUNG_TEST_PORT=47781 PYTHONPATH=<schwung>/tools/pytest-schwung/src python3 tests/device_check_davebox.py

Notes go in with dAVEBOx's tN_live_notes "eon/eoff" (external-origin notes,
always played through the track's MIDI FX into its slot). A test-bus pad
press does NOT play a note: a session starts in Session View, where pads launch
clips — and cable-2 injection never reaches a slot under dAVEBOx.
"""
import time
from schwung_bus.client import SchwungBus
fails = 0
def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    if not ok: fails += 1
with SchwungBus() as bus:
    def rd(k, ov=False, tries=6):
        for _ in range(tries):
            try: return bus.get_param(k, overtake=ov).strip()
            except Exception: bus.wait_frame(4)
        return None
    def note(n, on, v=110):
        put("t0_live_notes", ("eon %d %d" % (n, v)) if on else ("eoff %d" % n), True)
    def put(k, v, ov=False):
        for _ in range(5):
            try: bus.set_param(k, v, overtake=ov); return True
            except Exception: bus.wait_frame(4)
        return False
    put("t0_route", "schwung", True); put("active_track", "0", True); bus.wait_frame(10)
    put("fx1:module", ""); put("midi_fx1:module", ""); put("synth:module", ""); bus.wait_frame(30)
    print("dAVEBOx track 1 route:", rd("t0_route", True), "| active track:", rd("active_track", True), "| key/scale:", rd("key", True), rd("scale", True))
    put("synth:module", "hatchet"); put("midi_fx1:module", "hatchet-player"); put("fx1:module", "hatchet-amp")
    for _ in range(80):
        bus.wait_frame(5)
        if rd("synth_module", tries=1) == "hatchet" and rd("midi_fx_count", tries=1) == "1" and rd("fx1:voice", tries=1): break
    print("slot 0:", rd("synth_module"), "/", rd("midi_fx1:key_now"), "/ amp voice", rd("fx1:voice"))

    # Shape + Punk: one pad -> a power chord on Hatchet
    put("midi_fx1:mode", "Shape"); put("midi_fx1:style", "Punk"); bus.wait_frame(10)
    note(40, True, 120); bus.wait_frame(25)
    poly = rd("synth:polyphony")
    note(40, False); bus.wait_frame(30)
    check(poly in ("2", "3"), "dAVEBOx pad -> PLAYER Shape (Punk) -> Hatchet: a power chord (%s strings)" % poly)
    check(rd("synth:polyphony") == "0", "... released")

    # a PLAYER preset's amp settings ride the first note to Hatchet AMP
    state = '{"v":4,"sty":"Thrash","pat":"1A Downpicked 16ths","mode":1,"g_pickup":5,"a_voice":5,"a_gain":60,"a_mid":40}'
    put("midi_fx1:state", state); bus.wait_frame(20)
    before = rd("fx1:voice")
    pk = rd("synth:pickup")
    note(45, True); bus.wait_frame(25); note(45, False); bus.wait_frame(20)
    after, gain = rd("fx1:voice"), rd("fx1:gain")
    check(pk == "5", "the preset's guitar reaches Hatchet straight away (Pickup HB Bridge, read %s)" % pk)
    check(before != "Heavy" and after == "Heavy" and gain == "60", "the preset's amp reaches Hatchet AMP with the first note (voice %s -> %s, gain %s)" % (before, after, gain))

    # Pattern: hold a pad, it plays in rhythm
    put("midi_fx1:mode", "Pattern"); put("midi_fx1:pattern", "Angular: 2A Choked 8ths"); bus.wait_frame(10)
    note(52, True); note(56, True); note(59, True); seen = set()
    for _ in range(40):
        bus.wait_frame(10); p = rd("synth:polyphony", tries=1)
        if p is not None: seen.add(p)
    note(52, False); note(56, False); note(59, False); bus.wait_frame(40)
    check(any(x not in ("", "0", None) for x in seen) and "0" in seen, "Pattern on a held pad strikes and lets go in rhythm (polyphony seen %s)" % sorted(seen))
    check(rd("synth:polyphony") == "0", "letting go stops it")
print("\n%d FAILED" % fails if fails else "\nall passed")
