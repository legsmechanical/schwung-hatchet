"""Hatchet PLAYER's pattern library — the source of truth for src/dsp/patterns.h.

    python3 tools/patterns.py        (writes src/dsp/patterns.h)

Each style has grooves (numbered) and variations of each (lettered): A the
main figure, B busier, C sparser, D a break. Shown as "1A Gallop". Steps are
16ths, one or two bars, in Hatchet PLAYER's token language (src/dsp/player.cpp):

  D d   downstrum, accent / normal          U u   upstrum
  H h   downstrum on the high strings       K k   upstrum on the high strings
  M m   power-chord hit on the low strings: M open accent, m palm-muted chug
  x     dead-note strum (fret-hand muted)   b     the chord's lowest note alone
  1-6   pick one chord tone, lowest = 1 (arpeggios; tones ring on)
  T t   top-3-string "chank", down          Y y   ... up (funk 9th grips)
  ! @ # $   one chord tone (1-4), short and palm-muted (single-note lines)
  /     slide in: the top-3 grip a fret below; the next hit slides up into it
  -     stop everything (a choke / rest)    .     let it ring

Spaces are for reading and are removed. swing > 0 swings the off-16ths;
< 0 swings the off-eighths by -swing (66 = a triplet shuffle).
"""
import os, re

SH = -66   # a shuffle

# style -> [(groove name, [(letter, steps), ...], swing)]
LIB = {
 "Natural": [
  ("Downstrums",   [("A", "D... d... D... d..."), ("B", "D... d.u. D... d.u."), ("C", "D... .... D... ....")], 0),
  ("Down-Up 8ths", [("A", "D.u. d.u. D.u. d.u."), ("B", "D.u. d.ud .ud. d.u."), ("C", "D.u. d.u. D.u. D.-.")], 0),
  ("Bass-Strum",   [("A", "b... d.u. b... d.u."), ("B", "b... d.ud b.u. d.u."), ("C", "b... d... b... d...")], 0),
 ],
 "Punk": [
  ("8th Downstrokes", [("A", "D.d. D.d. D.d. D.d."), ("B", "D.d. D.d. D.d. DdDd"), ("C", "D... D.d. D... D.d."), ("D", "D.d. D.d. D.-. D-D-")], 0),
  ("Off-beat Stabs",  [("A", "..D- ..D- ..D- ..D-"), ("B", "D.D- ..D- D.D- ..D-"), ("C", "..D- .... ..D- ....")], 0),
  ("Muted 8ths",      [("A", "m.m. m.m. m.m. m.m."), ("B", "m.m. m.m. m.m. M.M."), ("C", "m.m. M.m. m.m. M...")], 0),
 ],
 "Hardcore": [
  ("16th Downpicking", [("A", "DdDd DdDd DdDd DdDd"), ("B", "DdDd DdDd DdDd D-D-"), ("C", "D-Dd D-Dd D-Dd D-Dd")], 0),
  ("Half-time Mosh",   [("A", "M... ..M. ..M. ...."), ("B", "M..m M..m M..m M.mm"), ("C", "M... .... M... -...")], 0),
  ("Stop-Start",       [("A", "DdDd DdDd ---- ----"), ("B", "DdDd ---- DdDd ----"), ("C", "D--- D--- D--- DdDd")], 0),
 ],
 "Pop-Punk": [
  ("16th Down-Up",    [("A", "Dudu Dudu Dudu Dudu"), ("B", "Dudu Dudu Dudu DuDu"), ("C", "Du.u Du.u Du.u Dudu")], 0),
  ("Palm-Muted Verse", [("A", "m.mm m.mm m.mm m.mm"), ("B", "m.m. m.mm m.m. M.M."), ("C", "mmmm mmmm mmmm M...")], 0),
  ("Open Chorus",     [("A", "D... d.u. .u.u d.u."), ("B", "D.dU D.dU D.dU D.dU"), ("C", "D... .... D... ....")], 0),
 ],
 "Angular": [
  ("Scratch & Stab", [("A", "H.x. -.H. x.H- x..."), ("B", "H.xx -.H. xxH- x.x."), ("C", "H... -... H... -...")], 0),
  ("Choked 8ths",    [("A", "D-D- D-D- D-D- D-D-"), ("B", "D-D- D-DD -D-D D-D-"), ("C", "D--- D--- D--- D-D-")], 0),
  ("High Stabs",     [("A", "H-.. ..H- .H-. ..H-"), ("B", "H-H- ..H- .H-H ..H-"), ("C", "H--- .... ..H- ....")], 0),
 ],
 "Atmospheric": [
  ("High Ostinato", [("A", "4.3. 2.3. 4.3. 2.3."), ("B", "4323 4323 4323 4323"), ("C", "4... 3... 2... 3...")], 0),
  ("Slow Strum",    [("A", "D... .... .... ...."), ("B", "D... .... d... ...."), ("C", "D... .... .... .u..")], 0),
  ("Root Pulse",    [("A", "1.1. 1.1. 1.1. 1.1."), ("B", "1.1. 1.1. 1.1. 4.3."), ("C", "1... 1... 1... 1...")], 0),
 ],
 "Motorik": [
  ("Motorik 8ths", [("A", "D.d. d.d. D.d. d.d."), ("B", "D.dd d.d. D.dd d.d."), ("C", "D.d. d.d. D.d. ----")], 0),
  ("High Pulse",   [("A", "h.h. h.h. h.h. h.h."), ("B", "hhhh h.h. hhhh h.h."), ("C", "h... h... h... h...")], 0),
  ("Drone Arp",    [("A", "1.2. 1.2. 1.2. 1.2."), ("B", "1213 1213 1213 1213"), ("C", "1... 2... 1... 3...")], 0),
 ],
 "New Wave": [
  ("Muted 8ths",      [("A", "m.m. m.m. m.m. m.m."), ("B", "m.m. m.m. m.m. M.m."), ("C", "m.mm m.mm m.mm m.mm")], 0),
  ("High Strums",     [("A", "H.h. .hH. h.h. .hH."), ("B", "H.hK .hHk H.hK .hH."), ("C", "H... ..H. .... H...")], 0),
  ("Open Down-Up",    [("A", "D.u. .u.u D.u. .u.u"), ("B", "D.dU .UdU D.dU .UdU"), ("C", "D... d... D... dUdU")], 0),
 ],
 "Skank": [
  ("Off-beat Skank", [("A", "..k- ..k- ..k- ..k-"), ("B", "..k- ..k- ..k- k-k-"), ("C", "..k- .... ..k- ....")], 0),
  ("Double Skank",   [("A", "..kk ..kk ..kk ..kk"), ("B", "..k- ..kk ..k- ..kk"), ("C", "..kk .... ..kk ....")], 0),
  ("Picked Arp",     [("A", "1.2. 3.2. 1.2. 3.2."), ("B", "1232 1232 1232 1232"), ("C", "1... 2... 3... 2...")], 0),
 ],
 "Nervous": [
  ("16th Scratch", [("A", "Hxkx Hxkx Hxkx Hxkx"), ("B", "Hxkx HxkH xkHx kxkx"), ("C", "H.k. H.k. H.k. H.k.")], 0),
  ("Choked Stabs", [("A", "H-.H -.H- .H-. H-.."), ("B", "H-H- -.H- H-H- -.H-"), ("C", "H--- ---- H--- ----")], 0),
  ("Twitch",       [("A", "x.H. x.Hx .xH. x.H."), ("B", "xxHx xxHx xxHx xxHx"), ("C", "x... H... x... H...")], 0),
 ],
 "Goth": [
  ("16th Drive",   [("A", "Dudu Dudu Dudu Dudu"), ("B", "Dudu Dudu DuDu DuDu"), ("C", "D.du D.du D.du D.du")], 0),
  ("Sparse Stabs", [("A", "D... .... D... D..."), ("B", "D... ..D. D... D.D."), ("C", "D... .... .... ....")], 0),
  ("Rolled Arp",   [("A", "1234 3214 1234 3214"), ("B", "1.3. 2.4. 1.3. 2.4."), ("C", "1... 3... 2... 4...")], 0),
 ],
 "Ethereal": [
  ("Arpeggio",   [("A", "1.2. 3.4. 3.2. 1.2."), ("B", "1234 3212 1234 3212"), ("C", "1... 2... 3... 4...")], 0),
  ("Wash",       [("A", "D... .... .... ...."), ("B", "D... .... .u.. ...."), ("C", "D... .... D... ....")], 0),
  ("High Bells", [("A", "4... 3... 4... 2..."), ("B", "4.4. 3.3. 4.4. 2.2."), ("C", "4... .... 3... ....")], 0),
 ],
 "Jangle": [
  ("Jangle Arpeggio", [("A", "1324 1324 1324 1324"), ("B", "1324 1324 1324 1uDu"), ("C", "1.2. 3.4. 1.2. 3.4.")], 0),
  ("Picked Arpeggio", [("A", "1.2. 3.4. 2.3. 4.3."), ("B", "1234 2343 1234 2343"), ("C", "1... 2.3. 4... 3...")], 0),
  ("Strummed Jangle", [("A", "D.u. .udu D.u. .udu"), ("B", "D.uu .udu D.uu .udu"), ("C", "D... .ud. D... .ud.")], 0),
 ],
 "Garage": [
  ("Dyad 8ths",      [("A", "m.m. m.M. m.m. m.M."), ("B", "m.mm m.M. m.mm m.M."), ("C", "M... m.m. M... m.m.")], 0),
  ("Fuzz Stabs",     [("A", "D.-. ..D- D.-. ..D-"), ("B", "D.-D ..D- D.-D ..DD"), ("C", "D... ..D- .... ....")], 0),
  ("Light 16ths",    [("A", "dudu dudu dudu dudu"), ("B", "dudu Dudu dudu Dudu"), ("C", "d.du d.du d.du d.du")], 0),
 ],
 "Loud-Quiet": [
  ("Quiet Verse", [("A", "m.m. m.m. m.m. m.m."), ("B", "m... m.m. m... m.m."), ("C", "1... 3... 1... 3...")], 0),
  ("Loud Chorus", [("A", "D.dU D.dU D.dU D.dU"), ("B", "D.dU D.dU DdDU DdDU"), ("C", "D... D... D... D...")], 0),
  ("Build",       [("A", "m.m. m.m. M.M. M.M."), ("B", "mmmm mmmm MMMM DDDD"), ("C", "D-D- D-D- DdDd DdDd")], 0),
 ],
 "Shoegaze": [
  ("Wall of Strums", [("A", "DuDu DuDu DuDu DuDu"), ("B", "Dudu Dudu Dudu Dudu"), ("C", "D... d... D... d...")], 0),
  ("Slow Swell",     [("A", "D... .... .... ...."), ("B", "D... .... .u.. ...."), ("C", "D... ...u .... ....")], 0),
  ("Ringing Arp",    [("A", "1.2. 3.2. 1.2. 3.2."), ("B", "1232 1232 1232 1232"), ("C", "1... 2... 3... 2...")], 0),
 ],
 "NWOBHM": [
  ("Gallop",         [("A", "M.mm M.mm M.mm M.mm"), ("B", "M.mm M.mm M.mm M.M."), ("C", "M.mm M... M.mm M..."), ("D", "M.mm M.mm ---- ----")], 0),
  ("Chug & Accents", [("A", "mmmm Mmmm mmmm M.M."), ("B", "mmmm Mmmm mmMm M.M."), ("C", "mmmm mmmm mmmm mmmm")], 0),
  ("Pedal Pump",     [("A", "m.m. m.m. M.m. m.m."), ("B", "m.m. M.m. m.m. M.M."), ("C", "M... M... M... M...")], 0),
 ],
 "Doom": [
  ("Slow Riff",   [("A", "M... .... M... M.M."), ("B", "M... ..M. M... M.M."), ("C", "M... .... .... ....")], 0),
  ("Dirge",       [("A", "M... .... .... M..."), ("B", "M... .... m.m. M..."), ("C", "M... ---- M... ----")], 0),
  ("Doom Shuffle", [("A", "M... M.M. M... M.M."), ("B", "M.M. M.M. M... M..."), ("C", "M... .... M.M. ....")], SH),
 ],
 "Speed Metal": [
  ("8th Downpicking", [("A", "M.M. M.M. M.M. M.M."), ("B", "M.M. M.M. M.M. MMMM"), ("C", "M.m. M.m. M.m. M.m.")], 0),
  ("Driving 16ths",   [("A", "MmMm MmMm MmMm MmMm"), ("B", "Mmmm Mmmm Mmmm Mmmm"), ("C", "MmMm MmMm M.M. M.M.")], 0),
  ("Stop Hits",       [("A", "M.M. M... M.M. M..."), ("B", "M-M- M--- M-M- M---"), ("C", "M... .... .... MMMM")], 0),
 ],
 "Thrash": [
  ("Downpicked 16ths", [("A", "mmmm mmmm mmmm mmmm"), ("B", "mmmm mmmm Mmmm Mmmm"), ("C", "mmmm Mmmm mmmm M.M.")], 0),
  ("Reverse Gallop",   [("A", "mmM. mmM. mmM. mmM."), ("B", "mmM. mmM. mmM. MMMM"), ("C", "mmM. .... mmM. ....")], 0),
  ("Breakdown",        [("A", "M... ..M. ..M. ...."), ("B", "M..m ..M. ..Mm mmmm"), ("C", "M... .... M... ....")], 0),
 ],
 "Stax": [
  ("Stabs on 2 & 4", [("A", ".... H-.. .... H-.."), ("B", ".... H-.. ..H. H-.."), ("C", ".... H-.. H-.. H-..")], 0),
  ("Picked Figure",  [("A", "1.2. 3.2. 1.3. 2.3."), ("B", "1232 1323 1232 1323"), ("C", "1... 2.3. 1... 3.2.")], 20),
  ("Off-beat Chops", [("A", "..H- ..H- ..H- ..H-"), ("B", "..H- .H-. ..H- .HH-"), ("C", "..H- .... ..H- ....")], 0),
 ],
 "Motown": [
  ("16th Stabs",     [("A", "x.H. x.H. x.H. x.H."), ("B", "xxH. xxH. xxH. x.HH"), ("C", "..H. ..H. ..H. ..H.")], 0),
  ("Backbeat Chops", [("A", ".... H-.. .... H-.."), ("B", "..H- H-.. ..H- H-.."), ("C", ".... H-.. .... ....")], 0),
  ("Light Scratch",  [("A", "xxxx xxxx xxxx xxxx"), ("B", "xxHx xxxx xxHx xxxx"), ("C", "x.x. x.x. x.x. x.x.")], 0),
 ],
 "Chicken Scratch": [
  ("Scratch",  [("A", "xxxH xxkH xxxH xxkx"), ("B", "xxxH xxkH xxHH xxkx"), ("C", "x.xH x.kH x.xH x.kx")], 0),
  ("JB 16ths", [("A", "H.kx H.kx H.kx H.kx"), ("B", "Hxkx HxkH xkHx kxkx"), ("C", "H... H.k. H... H.k.")], 0),
  ("One Chop", [("A", "H-.. .... H-.. ...."), ("B", "H-.. ..H- H-.. ...."), ("C", "H--- ---- ---- ----")], 0),
  ("9th Chank", [("A", "/T.. xxT. /T.. xxt."), ("B", "/Ttt xTxt /Ttt xTx."), ("C", "/T.. .... /T.. ....")], 0),
 ],
 "Funk": [
  ("Disco 16ths",   [("A", "HkHk HkHk HkHk HkHk"), ("B", "Hkxk HkHk xkHk Hkxk"), ("C", "H.Hk .kH. Hk.k H.Hk")], 0),
  ("Muted Funk",    [("A", "xHxk xHxk xHxk xHxk"), ("B", "xxHk xxHk xxHk xHHk"), ("C", "x.H. x.H. x.H. x.H.")], 0),
  ("Stabs & Space", [("A", "H-.. ..H- .... H-.."), ("B", "H-.H -.H- .H-. H-.."), ("C", "H--- .... ..H- ....")], 0),
  ("Single-Note Line", [("A", "!.!@ .#!. !.!@ .$#."), ("B", "!!@! .#!@ !!@! #$#@"), ("C", "!... !.@. !... #...")], 0),
 ],
 "Afrobeat": [
  ("Interlocking 16ths", [("A", "T.yT .yT. T.yT .yT."), ("B", "TtyT tyTt TtyT tyT."), ("C", "T..T ..T. T..T ..T.")], 0),
  ("Muted Ostinato",     [("A", "!.@# .@!. !.@# .@#$"), ("B", "!@#@ !@#@ !@#@ !@#$"), ("C", "!..@ ..#. !..@ ..#.")], 0),
  ("Chank & Space",      [("A", "..T- ..T- .T-. ..T-"), ("B", "..Tt ..T- .TtT ..T-"), ("C", "..T- .... ..T- ....")], 0),
 ],
 "Minneapolis": [
  ("Muted 16ths & Stabs", [("A", "xxxx T-xx xxxx T-x."), ("B", "xxTx T-xx xxTx T-xT"), ("C", "x.x. T-.. x.x. T-..")], 0),
  ("Slide Stabs",         [("A", "/T-. .... /T-. ..T-"), ("B", "/T-. ..T- /T-. /T-."), ("C", "/T-. .... .... ....")], 0),
  ("Up-Chank",            [("A", "..y- ..y- ..y- yTy-"), ("B", ".yy- ..y- .yy- ..yT"), ("C", "..y- .... ..y- ....")], 0),
 ],
 "Hard Rock": [
  ("Riff with Rests", [("A", "D..- D.D- ..D. ..D-"), ("B", "D..- D.D- ..D. D.D-"), ("C", "D... D.D- .... ....")], 0),
  ("Ring Out",        [("A", "D... .... D.D. ...."), ("B", "D... ..D. D.D. ...."), ("C", "D... .... .... ....")], 0),
  ("Shuffle",         [("A", "D.u. D.u. D.u. D.u."), ("B", "D.uD .uD. u.D. D.u."), ("C", "D... D.u. D... D.u.")], SH),
  ("Pedal Chug",      [("A", "m.m. m.m. M... M..."), ("B", "m.m. m.m. M.M. M.M."), ("C", "mmmm mmmm M... ....")], 0),
 ],
 "Arena": [
  ("Ring Out",    [("A", "M... .... .... .... M... .... M... ..M."), ("B", "M... .... M... .... M... .... M.M. M..."), ("C", "M... .... .... .... M... .... .... ....")], 0),
  ("Anthem 8ths", [("A", "D.u. D.u. D.u. D.u."), ("B", "D.dU D.dU D.dU D.dU"), ("C", "D... D... D... D.D.")], 0),
  ("Big Stops",   [("A", "D... .... D... ----"), ("B", "D.D. ---- D.D. ----"), ("C", "D... .... .... ....")], 0),
 ],
 "Glam": [
  ("Boogie Stomp", [("A", "D.u. D.u. D.u. D.u."), ("B", "D.dU D.dU D.dU D.dU"), ("C", "D... D... D... D.u.")], SH),
  ("Stomp Stabs",  [("A", "D-.. D-.. D-.. D-D-"), ("B", "D-.D -.D- D-.D -.D-"), ("C", "D--- ---- D--- ----")], 0),
  ("Glitter Chug", [("A", "m.m. M.m. m.m. M.m."), ("B", "m.mm M.mm m.mm M.mm"), ("C", "M... M... M... M...")], SH),
 ],
}

# The patterns before the library (2026-10-14), in their old order: old saved
# states index into this. name -> (style, new name).
LEGACY = [
 ("Punk 8ths", "Punk", "1A 8th Downstrokes"), ("Hardcore", "Hardcore", "1A 16th Downpicking"),
 ("Clash Stabs", "Punk", "2A Off-beat Stabs"), ("Buzzcocks 16ths", "Pop-Punk", "1A 16th Down-Up"),
 ("Gang of Four", "Angular", "1A Scratch & Stab"), ("Joy Div Ostinato", "Atmospheric", "1A High Ostinato"),
 ("Wire Choke", "Angular", "2A Choked 8ths"), ("Cars Chug", "New Wave", "1A Muted 8ths"),
 ("Police Skank", "Skank", "1A Off-beat Skank"), ("Heads Scratch", "Nervous", "1A 16th Scratch"),
 ("Sisters Drive", "Goth", "1A 16th Drive"), ("Cure Arpeggio", "Ethereal", "1A Arpeggio"),
 ("Bauhaus Stabs", "Goth", "2A Sparse Stabs"), ("Marr Jangle", "Jangle", "1A Jangle Arpeggio"),
 ("Strokes 8ths", "Garage", "1A Dyad 8ths"), ("REM Arpeggio", "Jangle", "2A Picked Arpeggio"),
 ("Pixies Verse", "Loud-Quiet", "1A Quiet Verse"), ("Pixies Chorus", "Loud-Quiet", "2A Loud Chorus"),
 ("Maiden Gallop", "NWOBHM", "1A Gallop"), ("Priest Chug", "NWOBHM", "2A Chug & Accents"),
 ("Sabbath Riff", "Doom", "1A Slow Riff"), ("Motorhead 8ths", "Speed Metal", "1A 8th Downpicking"),
 ("Dio Ring", "Arena", "1A Ring Out"), ("Stax 2 and 4", "Stax", "1A Stabs on 2 & 4"),
 ("Mayfield Figure", "Stax", "2A Picked Figure"), ("Motown 16ths", "Motown", "1A 16th Stabs"),
 ("Chicken Scratch", "Chicken Scratch", "1A Scratch"), ("ACDC Riff", "Hard Rock", "1A Riff with Rests"),
 ("Zeppelin Ring", "Hard Rock", "2A Ring Out"), ("Lizzy Shuffle", "Hard Rock", "3A Shuffle"),
 ("Downstrums", "Natural", "1A Downstrums"), ("Down-Up 8ths", "Natural", "2A Down-Up 8ths"),
 ("Folk Bass-Strum", "Natural", "3A Bass-Strum"),
]

def c(s): return '"' + s.replace('"', '\\"') + '"'
TOKENS = set("DdUuHhKkMmxb123456-.TtYy!@#$/")
HITS = set("TtYyHhKkDdUu")
out, names = [], set()
for style, grooves in LIB.items():
    for g, (gname, vars_, swing) in enumerate(grooves, 1):
        for letter, steps in vars_:
            st = steps.replace(" ", "")
            assert len(st) in (16, 32), (style, gname, letter, len(st))
            assert set(st) <= TOKENS, (style, gname, letter, set(st) - TOKENS)
            assert st.strip(".-"), (style, gname, letter)
            for i, ch in enumerate(st):      # a slide-in must land on a hit the next step
                if ch == "/": assert st[(i + 1) % len(st)] in HITS, (style, gname, letter, "slide lands on", st[(i + 1) % len(st)])
            name = "%d%s %s" % (g, letter, gname)
            assert (style, name) not in names; names.add((style, name))
            out.append((name, st, style, swing))
for old, style, new in LEGACY: assert (style, new) in names, (old, style, new)
counts = {}
for _, _, style, _ in out: counts[style] = counts.get(style, 0) + 1

here = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(here, "..", "src", "dsp", "patterns.h"), "w") as f:
    f.write("/* Generated by tools/patterns.py — edit the library there, not here. */\n")
    f.write("static const pattern_t kPatterns[] = {\n")
    for name, st, style, swing in out:
        f.write("    {%-26s %-36s %-20s %4d},\n" % (c(name) + ",", c(st) + ",", c(style) + ",", swing))
    f.write("};\n\n/* Before the library: old saved states index into this order. */\n")
    f.write("static const struct { const char *old, *style, *name; } kLegacyPatterns[] = {\n")
    for old, style, new in LEGACY:
        f.write("    {%s, %s, %s},\n" % (c(old), c(style), c(new)))
    f.write("};\n")
print("%d patterns, %d styles; most in one style: %d (%s)" % (len(out), len(counts), max(counts.values()), max(counts, key=counts.get)))
