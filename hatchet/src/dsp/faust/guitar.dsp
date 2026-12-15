/*
   ┏━━━┓╱╱╱╱╱┏┓╱╱┏┓╱╱╱╱╱┏┓╱╱
   ┃┏━┓┃╱╱╱╱╱┃┃╱╱┃┃╱╱╱╱╱┃┃╱╱╱
   ┃┗━┛┣┓┏┳━━┫┃┏┓┃┃╱╱┏━━┫┗━┳━━┓
   ┃┏━━┫┃┃┃┏┓┃┗┛┃┃┃╱┏┫┏┓┃┏┓┃━━┫
   ┃┃╱╱┃┗┛┃┃┃┃┏┓┃┃┗━┛┃┏┓┃┗┛┣━━┃
   ┗┛╱╱┗━━┻┛┗┻┛┗┛┗━━━┻┛┗┻━━┻━━┛
    ━━━━━━━━━━━━━━━━━━━━━━━━━━

    Copyright (c) 2024 Punk Labs LLC

    This section is part of OneTrick CHONK

    OneTrick CHONK is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    OneTrick CHONK is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
    more details.

    You should have received a copy of the GNU General Public License along with
    OneTrick CHONK.  If not, see <http://www.gnu.org/licenses/>.
*/

declare name "CHONK guitar string prototype";
declare author "Punk Labs LLC";
declare copyright "2024 Punk Labs LLC";
declare version "1.0";

import("onetrick.lib");
import("params.lib");


// env = en.ar(20/1000, 150/1000, ot.input.trigger) * ot.input.velocity;
// osc = os.osc(ot.input.freq/2) * 0.5;
// bass = osc * env;

// ── GUITAR PROTOTYPE controls ──────────────────────────────────────────────
looseAmt  = hslider("Loose[unit:%]", 60, 0, 100, 1) / 100;
// Noise: the hands' incidental sounds, all on one knob — a finger lifting off a
// fretted string, the squeak of a hand moving between chords on the wound
// strings, a hammer-on's thud, the rub of a slide or a bend, a hard pick
// rattling the string against the frets. 50 is a player; 0 is a sequencer.
handsNoise = hslider("Noise[unit:%]", 50, 0, 100, 1) / 100;
pickPos01 = hslider("Pick_Position[unit:%]", 40, 0, 100, 0.01) / 100;
pickupCfg = nentry("Pickup_Config", 0, 0, 10, 1);
openKey   = nentry("String_Open", 40, 0, 127, 1);   // which string this voice IS

// Pickup configurations. Positions are fractions of the OPEN string length
// from the bridge (Strat 648 mm: bridge 41, middle 98, neck 162 mm; Les Paul
// 628 mm: humbucker coils 9 mm either side of 38 and 148 mm).
//   0 Strat bridge   1 bridge+middle   2 middle   3 middle+neck   4 neck
//   5 HB bridge      6 HB both         7 HB neck
//   8 P90 bridge     9 P90 both       10 P90 neck
NCFG = 11;
cfgSel(l) = par(i, NCFG, ba.take(i+1, l)) : ba.selectn(NCFG, pickupCfg);
stratSlant = (min(1, max(0, (openKey-40)/24)) - 0.5) * -0.02;   // bass side sits further out
SB = 0.063 + stratSlant; SM = 0.151; SN = 0.250;
tapPos1 = cfgSel((SB, SB, SM, SM, SN, 0.046, 0.046, 0.221, 0.062, 0.062, 0.236));
tapPos2 = cfgSel((0,  SM, 0,  SN, 0,  0.074, 0.074, 0.249, 0,     0.236, 0));
tapPos3 = cfgSel((0,  0,  0,  0,  0,  0,     0.221, 0,     0,     0,     0));
tapPos4 = cfgSel((0,  0,  0,  0,  0,  0,     0.249, 0,     0,     0,     0));
tapGain1 = cfgSel((1, 0.5, 1, 0.5, 1, 0.75, 0.375, 0.75, 1.25, 0.625, 1.25));
tapGain2 = cfgSel((0, 0.5, 0, 0.5, 0, 0.75, 0.375, 0.75, 0,    0.625, 0));
tapGain3 = cfgSel((0, 0,   0, 0,   0, 0,    0.375, 0,    0,    0,     0));
tapGain4 = tapGain3;
// The coil's electrical resonance: single coils high and peaky, parallel
// pairs higher still, humbuckers low and broad, P90s in between.
// LOADED values — a pickup's resonance as it is heard, through its pots, a
// cable and an amp input. Unloaded figures (5-8 kHz for a single coil) are
// what a pickup does on a bench, and sounded brittle here. Parallel pairs sit
// higher (half the inductance), humbuckers lowest (two coils in series).
pickupHz = cfgSel((3300, 4500, 3300, 4500, 3200, 2300, 3000, 2200, 2700, 3400, 2600));
pickupQ  = cfgSel((2.2,  1.6,  2.2,  1.6,  2.2,  1.5,  1.4,  1.5,  1.8,  1.6,  1.8));

// Friction: a finger moving along or across a string under pressure costs it
// energy. In dB per semitone travelled (dB/s per semitone/s), so a slide loses
// by DISTANCE, whatever its speed: about 8 dB over seven frets.
FRICTION = 1.2;       // sliding along the string (legato slides, slide pads)
BEND_FRICTION = 0.3;  // pushing across it (bends, vibrato): a held vibrato must not choke
SLIDE_TILT = 0.06;    // a sliding fingertip also takes the top off (at full speed)
SQUEAK = 0.012;       // a finger sliding on a WOUND string scrapes its windings
FRET_TICK = 0.006;
CLICK_GAIN = 0.4;
PICK_GAIN = 0.9;
HAMMER = 0.04;
HAMMER_LEVEL = 0.3;
HAMMER_THUD = 0.010;  // the fingertip hitting the fret: a dull knock under the new note
PULL = 0.10;          // a pull-off is a small pluck: the finger snags the string as it leaves
LIFT = 0.020;         // a finger lifting off a fretted string flicks it, then the string stops
LIFT_RUB = 0.004;     // ... and rubs it as it goes
SHIFT_SQUEAK = 0.020; // the hand moving to a new position drags along the wound strings
BEND_RUB = 0.004;     // a bend drags the string across the fret
SLIDE_WOBBLE = 0.08;  // semitones: a sliding finger's pressure is never quite even
BUZZ = 0.18;          // a hard pick on a wound string slaps it against the frets
BUZZ_AT = 0.35;
// A fretted note ends at a fret wire with a fingertip behind it; an open string
// at the bone nut. The fingertip takes a little energy and a little top.
FRET_LOSS = 0.30;    // the decay rate (dB/s) is this much faster when fretted
FRET_TILT = 0.02;    // and each reflection this much darker (before loopScale)
// String stiffness: a real string's upper harmonics run sharp, by
// f_n = n f0 sqrt(1 + B n^2). B per open string (plain G the stiffest, as on a
// real guitar); it grows with the square of how much shorter the fretted
// length is. STIFF scales it all (0 = an ideal, perfectly harmonic string).
STIFF = 1.0;
DISP_STAGES = 4;
bass(couple) = result, bridgeWave with {
    // A hammer-on or pull-off knocks the string; a SLIDE does not (it travels,
    // it does not strike), so the knock is for fast re-frets only — the wrapper
    // sends a hammer at 0.6 ms per fret and a slide at 18.
    hammerTrig = (key != key') * (articulationLegato > 0.5) * (ot.input.gate > 0.5) * (1 - trigger) * (glideTime < 0.002);
    hammerOnTrig = hammerTrig * (key > key');      // up: the finger comes down on the fret
    pullTrig = hammerTrig * (key < key');          // down: the finger leaves, snagging the string
    fOpen = ba.midikey2hz(openKey);
    // ── CONTROL-RATE PITCH ─────────────────────────────────────────────────
    // Where the note is HEADED, from sliders alone, so Faust evaluates it once
    // per block. Every damping and filter coefficient reads this. The delay
    // line — the pitch you hear — still follows the smoothed per-sample
    // stringFreq below. Upstream fed the smoothed signal to everything, which
    // put ten pow(), three exp() and three tan() in the sample loop.
    ctlNote = ot.input.key + ot.input.pitchWheel*midiPitchWheelRange : max(minNote) : min(maxNote);
    ctlFreq = ba.midikey2hz(ctlNote);
    ctlNote01 = ctlNote : it.remap(minNote, maxNote, 0, 1);
    muteRaw = nentry("Articulation_Mute", 0, 0, 1, 0.01);   // palm mute depth; unsmoothed: bounceEfficiency is ramped below
    // Fret-hand mute: the fingers touch the string without fretting it, so a
    // pick makes the percussive "chk" of a scratch strum or a ghost note. The
    // click is untouched; the pitch dies in tens of milliseconds.
    deadRaw = nentry("Dead", 0, 0, 1, 0.01);
    ringRaw = max(ringAmount, button("Articulation_Ring"));
    wound = openKey < 53;                       // E A D wound, G B e plain
    fretted = (ot.input.key - openKey) > 0.5;   // not the open string (bends don't count)

    // ── STIFFNESS ──────────────────────────────────────────────────────────
    // DISP_STAGES first-order all-passes at the bridge, coefficient -s: their
    // delay falls with frequency, so higher harmonics come round sooner and run
    // sharp. For a loop of D0 samples, B needs a delay curvature
    // K = B D0^3 / (2 pi^2) (the small-angle K = B D0^3 / 8pi^2, times 4: the
    // all-passes flatten early, and x4 was fitted to land within ~15% of B over
    // the first ten harmonics from low E open to high E at the 24th fret). The
    // stage coefficient solves s(1+s) = (K/stages)(1-s)^3, by Newton from a
    // close guess. Control rate: it follows where the note is headed.
    bOpen = ba.if(openKey < 43, 8e-5, ba.if(openKey < 48, 7e-5, ba.if(openKey < 53, 6e-5,
            ba.if(openKey < 57, 1.5e-4, ba.if(openKey < 62, 8e-5, 5e-5)))));
    stiffB = STIFF * bOpen * (ctlFreq/fOpen) * (ctlFreq/fOpen);
    dispX = stiffB * pow(ma.SR/ctlFreq, 3) / (2*ma.PI*ma.PI) / DISP_STAGES;
    newton(x, s) = max(0, min(0.9, s - (s*(1+s) - x*(1-s)*(1-s)*(1-s)) / (1 + 2*s + 3*x*(1-s)*(1-s))));
    dispS = (1 - pow(1/(1+dispX), 1/3)) : seq(i, 6, newton(dispX)) : ot.smoothing.smoothT60(0.02);
    // The all-passes' delay at the fundamental, taken back out of the loop so
    // the string stays in tune. Computed per sample from the coefficient as it
    // is NOW and the pitch as it is NOW, so a slide or a hammer-on, where the
    // coefficient is still moving, does not go out of tune on the way.
    dispA = 0 - dispS;
    dispTau(f) = DISP_STAGES * (1 - dispA*dispA) / (1 + 2*dispA*cos(2*ma.PI*f/ma.SR) + dispA*dispA);
    disperse = seq(i, DISP_STAGES, fi.tf1(dispA, 1, dispA));
    // Per-pick random values in -1..1, written by the HOST at each note-on.
    // They were six noise generators and six 8192-sample delay lines per
    // string, running every sample to be read once per note.
    rnd(i) = nentry("Rnd_%i", 0, -1, 1, 0.0001) * looseAmt;

    /*
        Low E: 41Hz
        High C on a 6 string 24th fret: 523
    */
    minNote = 38; // GUITAR: 40=Low E, 38=Drop D
    maxNote = 88; // GUITAR: high E string, 24th fret
    key = ot.input.key; // GUITAR: real MIDI pitch
    trigger = ba.if((key>=minNote)*(key<=maxNote), ot.input.trigger, 0);
    // sizeBridgeToNut=89/100;
    minFreq = ba.midikey2hz(minNote);
    maxFreq = ba.midikey2hz(maxNote);
    maxSegmentLength = pm.f2l(minFreq);
    stringSegment(samples) = pm.waveguide(pm.l2s(maxSegmentLength), samples);

    slideKey = ot.timer.whileHeldScaledCumulative(articulationSlide!=0, ot.input.trigger, articulationSlide);

    // TODO: We shouldn't change bounceEfficienty, we should mute where we pick!
    //bounceEfficiencyOpen = 0.995;
    stringNote01 = stringNote : it.remap(minNote, maxNote, 0, 1);
    stringFreq01 = stringFreq : it.remap(ba.midikey2hz(minNote), ba.midikey2hz(maxNote), 0, 1);
    // GUITAR: losses are specified PER SECOND and converted to per-bounce, so
    // they hold across five octaves. Upstream's per-bounce constants were tuned
    // for a bass's range; up here a note bounces 16x as often and died at once.
    dBps2eff(r) = pow(10, 0-(r/20)/(2*ctlFreq));
    openRate = it.interpolate_linear(ctlNote01, 6, 8) * ba.if(wound, 1.15, 0.9) * (1 + FRET_LOSS*fretted);
    bounceEfficiencyOpen = dBps2eff(it.interpolate_linear(sustain, 60, openRate));
    loopScale = min(1, pow(60/ctlFreq, 1.25));
    bounceEfficiencyMuted = 0.5;
    // Palm mute: up to 900 dB/s (a full chug is gone in ~70 ms). Square law, so
    // the knob's middle is a half-mute that still rings (40% = 144 dB/s).
    // Hatchet: the palm is never pressed the same twice (Loose), and it settles
    // into the strings AFTER the pick: the first ~30 ms of a chug ring at a
    // quarter of the damping, then the palm takes it. Both ends are worked
    // out per note (control rate); only the blend between them runs per sample.
    muteVar = muteRaw * (1 + 0.3*rnd(6)) : max(0) : min(1);
    muteTermFull = dBps2eff(muteVar*muteVar*900 + deadRaw*1500);
    muteTermBite = dBps2eff(muteVar*muteVar*900*0.25 + deadRaw*1500);
    muteBite = en.ar(0, 0.03, trigger) * (muteRaw > 0);
    articulationMuteTerm = it.interpolate_linear(muteBite, muteTermFull, muteTermBite);
    // ── SCHWUNG PORT ADDITION (not upstream) ──────────────────────────────
    // The released string damps to bounceEfficiencyRelease instead of straight
    // to bounceEfficiencyMuted.
    //
    // The knob is GEOMETRIC IN THE DECAY RATE, which is the same as linear in
    // the LOG OF THE RING TIME: every step multiplies the ring by the same
    // ratio, so it moves evenly from one end to the other.
    //
    // ⚠ This first interpolated the log of the two EFFICIENCIES, which is
    // linear in the RATE — and ring time is 1/rate, so the time came out a
    // hyperbola: 7x the minimum at 90% of the knob, then a 47x jump in the
    // last tenth. Both endpoints measured correctly either way, which is why
    // the tests were green; it simply played dead. Josh, on the device: "ring
    // seems to have very little effect until you get very near its max".
    //
    // The endpoints are still exact: ringTerm 0 gives bounceEfficiencyMuted,
    // upstream's release, and ringTerm 1 gives the OPEN efficiency, so a fully
    // rung note decays exactly as a held one does.
    ringRateMuted = max(1e-6, 0 - log(bounceEfficiencyMuted));
    ringRateOpen  = max(1e-6, 0 - log(bounceEfficiencyOpen*muteTermFull));
    bounceEfficiencyRelease = exp(0 - exp(it.interpolate_linear(ringRaw, log(ringRateMuted), log(ringRateOpen))));
    // ── The damping lifts INSTANTLY at a pick, and falls smoothly ────────────
    // Upstream smooths the gate and then ramps the result over 2 ms, in both
    // directions. Coming up, that leaves the string still damped from its
    // release while the pluck goes in — and the pluck lasts two PERIODS, which
    // is 24 ms on a bass E and 1.5 ms at the top of a guitar. The high frets
    // were being picked on a damped string: that was the weak top of the neck.
    // Rising is not a discontinuity in the signal (it is a gain inside the
    // loop), so it needs no ramp; falling keeps upstream's.
    effTarget(g) = it.interpolate_linear(g, bounceEfficiencyRelease, bounceEfficiencyOpen*articulationMuteTerm);
    effSmooth = effTarget(ot.input.gate : ot.smoothParamFast) : ba.line(2/1000*ma.SR);
    effHeld = effTarget(1) * (ot.input.gate > 0.5);
    // The pick touching a ringing string damps it briefly — for half a period
    // at most, so it never outlasts the pluck that follows.
    pickContact = 1 - 0.5*looseAmt*en.ar(0.0003, min(0.004, 0.5/ctlFreq), trigger);
    // per bounce at the pitch the string IS at (mid-slide it is not yet at
    // the target, and reflects less often); a hammer-on does not slide
    frictionLoss = 1 - min(400, slideSpeed*FRICTION*(glideTime >= 0.002) + bendSpeed*BEND_FRICTION) * (0.1151/2) / stringFreq;
    bounceEfficiency = max(effSmooth, effHeld) * pickContact * frictionLoss;

    stringThicknessDamping = stringNote : it.remap(minNote+6, maxNote-6, 0, 1) : max(0) : min(1) : it.interpolate_linear(_, 0.75, 1);
    stringCutoff = ot.interpolate_freq(stringBrightness, 8000, 12000) * stringThicknessDamping * (1-articulationMute*0.70);


    // stringFilter = fi.lowpass(1, stringCutoff);
    loopTilt = (it.interpolate_linear(stringBrightness, 0.1, 0.04) * ba.if(wound, 1.3, 0.75) + FRET_TILT*fretted
               + SLIDE_TILT*min(1, slideSpeed/40) + muteVar*0.15) * loopScale;
    // ^ a palm on the strings takes the top off first: the thud of a chug
    stringFilter = ot.filter.pinking(loopTilt);
    
    //stringFilter = seq(i, 2, pm.bridgeFilter(stringBrightness * 0.5, 0));
    //stringFilter = fi.svf.lp(stringCutoff*1.27201964951, 0.57735026919);
    // SCHWUNG PORT ADDITION: the corners move with the pick direction.
    transientFilter = fi.highpass(1, pickClickHP) : fi.lowpass(1, pickClickLP * (1 + 0.35*rnd(3)) * (1 - 0.6*muteRaw));
    bridgeFilter = stringFilter : disperse;
    nutFilter = stringFilter;
    toneFilter = fi.lowpass(1, toneKnob); // Passive bass: 1st order LPF

    shift = ot.input.pitchShiftSmooth(midiPitchWheelRange)+((ot.input.aftertouch*midiAftertouchRange) : ot.smoothParamFast);
    clampNote = max(minNote) : min(maxNote);
    // ── SCHWUNG PORT ADDITION (not upstream) ──────────────────────────────
    // Was: interpolate_linear(articulationLegato+(abs(slideKey)>0.1), ...) --
    // fretting was welded to Legato and to the slide pads, and gliding was
    // welded to Legato. Both are now switches of their own (params.lib).
    // articulationFrets defaults ON and glideTerm = max(legato, glide), so
    // every combination that existed before behaves as it did.
    quantizeFrets = _ <: it.interpolate_linear(articulationFrets, _, ot.quantizeFrets);
    // ── Hatchet: a slide MOVES ─────────────────────────────────────────────────
    // Upstream glided with an exponential smoother: fast away, crawling in —
    // the shape of a synth's portamento, not of a hand. A finger travels the
    // frets at an even speed (Glide_Time ms per fret) and settles at the end;
    // a hammer-on is the same thing, very fast.
    ratelimit(r) = step ~ _ with { step(y, x) = y + max(0 - r, min(r, x - y)); };
    // The switch is read RAW: the smoothed one takes a millisecond to cross 0.5,
    // and for those first samples the string jumped to the new fret at once —
    // every slide arrived in ~30 ms whatever its speed.
    glideNow = max(button("Articulation_Legato"), button("Articulation_Glide"));
    slideRate = ba.if(glideNow > 0.5, 1/(max(0.0002, glideTime)*ma.SR), 128);   // semitones per sample
    // A HAMMER-ON OR PULL-OFF DOES NOT TRAVEL. The finger lands on (or leaves)
    // the new fret and the string's length is the new one at once: no walk
    // through the frets in between, no settling. Only a slide moves along the
    // neck. Under 2 ms a fret — what the wrapper sends for a hammer — the pitch
    // jumps, and smoothWaveguide's 2 ms keeps the delay line from popping.
    // (It went through the rate-limiter and a 12 ms settle like a slide: a
    // 9 ms bend through the fret between. Josh: "the hammer-ons and pull offs
    // are bending pitch. that's not how they work.")
    hammerMode = glideTime < 0.002;
    stringSlide = _ <: ba.if(hammerMode, _, (ratelimit(slideRate) : ot.smoothing.smoothT60(glideTerm*0.004))) : +(slideKey) : quantizeFrets;
    // What the fretting hand is doing to the pitch — slides, bends, vibrato —
    // and how fast. Moving a finger along or across a string under pressure
    // costs it energy (friction), and a slide clicks over each fret wire.
    // Speed is read from the hand's SMOOTH travel, not from the fretted pitch:
    // that moves in steps (frets), so its rate was zero between frets and a
    // one-sample spike at each — and the friction almost never applied.
    handTravel = key : ratelimit(slideRate) : ot.smoothing.smoothT60(glideTerm*0.004);
    speedOf(x) = x - x' : abs : *(ma.SR) : min(400);                                  // semitones per second
    slideSpeed = speedOf(handTravel + slideKey) : si.smooth(ba.tau2pole(0.004));
    bendSpeed = speedOf(shift) : si.smooth(ba.tau2pole(0.004));
    fretTick = (floor(key : ratelimit(slideRate) : +(0.5)) != floor(key : ratelimit(slideRate) : +(0.5))') * (glideNow > 0.5) * (1 - hammerMode);
    // stringSlide = ba.line(articulationLegato * 80/1000*ma.SR) : quantizeFrets;
    tensionBend = en.ar(0.001, 0.25, trigger) * pickSpeed*pickSpeed * 0.20 * looseAmt;   // up to 20 cents
    // a sliding finger's pressure wavers, and so does the pitch it holds
    slideWobble = no.noise : fi.lowpass(1, 9) * 4 * SLIDE_WOBBLE * min(1, slideSpeed/20) * (glideTime >= 0.002) * (0.5 + looseAmt);
    // ⚠ ot.smoothWaveguide is "smoothT60(2 ms)", but onetrick's smoothT60 takes
    // a TIME CONSTANT (timeScale = 1), so it settled in ~9 ms: every pitch
    // change that should be instant — a hammer-on, a pull-off, a new note
    // picked on the same string — slid there. Only a slide keeps it; anything
    // else gets 0.15 ms, enough to keep the delay line from popping.
    pitchTau = ba.if((glideNow > 0.5) * (1 - hammerMode), 0.002, 0.00015);
    // onetrick's smoother, not si.smooth: it snaps to its target when a
    // sleeping string wakes, where a plain one-pole starts from wherever it was
    // left (measured: picks at Loose 0 varied by 7 dB up the neck).
    stringNote = key : stringSlide : +(shift) : clampNote : ot.smoothing.smoothT60(pitchTau) : +(tensionBend + 0.03*rnd(4) + slideWobble);
    stringFreq = ba.midikey2hz(stringNote) * fineTune; // Smooth prevents accidental pops/brightness
    stringLength = pm.f2l(stringFreq)/2;

    // Single pickup Fenders are at about 20% pos
    // P-Bass: High strings at 14%, Low at 18%
    // String length is 34in-35in or 86cm-89cm
    // GUITAR: 6% (bridge) .. 24% (neck) of the OPEN string; a fretted note is
    // shorter, so the same pickup sits proportionally further along it.
    halfPeriodS = pm.l2s(stringLength);
    openHalfS = ma.SR / (2*fOpen);
    pickFrac = it.interpolate_linear(pickPos01, 0.07, 0.30) * (1 + 0.30*rnd(0));
    pickupS = openHalfS*pickFrac : max(1.5) : min(0.5*(ma.SR/(2*ctlFreq) + sampleCorrection)) : ot.smoothing.smoothT60(0.003);   // wake-aware, like the pitch


    pickSpeed = ot.input.gain;   // the host writes velocity here at note-on; control-rate, unlike ot.input.velocity
    fingerTravel01 = pickSpeed;
    fingerTravel01Pow = 1-(1-fingerTravel01)*(1-fingerTravel01);
    //fingerTravel01 = pow(pickSpeed, 0.75);
    //fingerTravel01 = 1-(1-pickSpeed)*(1-pickSpeed);
    fingerTravel = it.interpolate_linear(fingerTravel01, 0.2, 1.0);// * it.interpolate_linear(stringNote01, 1, 0.4); //String moves less at higher frequencies

    //fingerEnergy = ot.ar(it.interpolate_linear(pickSpeed, 1.5, 0.2)/1000, 20/1000, trigger) * fingerTravel : ot.filterTriggerClicks(trigger) : /(4);
    // SCHWUNG PORT ADDITION: pickEnergy trims the upstroke, pickSign sets which
    // way the string is pushed. Only the PLUCK is trimmed -- fingerTravel is
    // also the energy budget strikePickup meters against, and trimming that
    // would quietly change how hard the string can be driven at all.
    strengthVar = ba.db2linear(2*rnd(1));
    // ── Hatchet: the pick is the exciter ──────────────────────────────────────
    // Upstream's exciter is a burst of the first FOUR harmonics (a bass
    // finger). Measured on the low E it left harmonics 6-12 down 15-40 dB,
    // where plucked-string theory has them within a few dB of the fundamental:
    // a hollow sustain with the pick click supplying a brittle top.
    // A plectrum lets go of a string pulled into a triangle. Here: a short
    // pulse (its width is the pick — harder and thinner is shorter, and Loose
    // varies the angle), through a one-pole lowpass at the note's fundamental,
    // which is the triangle's 1/n harmonic series. The junction then cuts the
    // pick-position comb and the pickups their own, as on a real guitar.
    // Upstream's burst stays at a quarter, for the round core of the note.
    pulseW = it.interpolate_linear(strikeHardnessAdjusted, 0.9, 0.25)/1000 * (1 + 0.4*rnd(5));
    pickRelease = en.ar(pulseW*0.3, pulseW, trigger) : fi.lowpass(1, ctlFreq)
                / (pulseW*1000) * PICK_GAIN * pow(82.4/ctlFreq, 0.85);   // the same pick, the same level up the neck
    fingerEnergy = (pickRelease + ot.stringPluck(stringFreq, 1/3, trigger) * 0.25) * fingerTravel*pickEnergy * strengthVar * pickSign;

    // TODO: Come up with a nicer exciter...
    // fingerEnergy = ot.ar(it.interpolate_linear(pickSpeed, 0.15, 0.02)/stringFreq, 1/stringFreq*4, trigger) * os.osc(stringFreq) * 0.25;


    clickVolume = pow(pickSpeed, 1.5);
    strikeHardnessAdjusted = strikeHardness * clickVolume;
    transientEnv = ot.ar(0.2/1000, it.interpolate_linear(strikeHardnessAdjusted, 2, 8)/1000*pickClickDecay, trigger) * strikeHardnessAdjusted * ba.db2linear(4*rnd(2));
    // ── The click is REPEATABLE, and Loose decides how much of it is not ─────
    // Upstream's click is a free-running noise source. Injected into the
    // string it adds to the pluck or cancels it at random, so the same note at
    // the same velocity varied with the instant it was picked: 2 dB on the low
    // E, 5-8 dB mid-neck, 16 dB at the top fret — with Loose at 0.
    // The burst is now read from a table restarted at every pick (offset per
    // string, so a strummed chord is not six copies of one click), and Loose
    // blends the free-running source back in.
    clickIdx = (+(1) : min(4095)) ~ *(1 - trigger);
    clickFixed = rdtable(8192, ot.noise, (clickIdx + int(openKey)*61) & 8191);
    // ... less of it up the neck, where the click is most of what excites the string
    clickWild = looseAmt*looseAmt*0.5 * min(1, 330/ctlFreq);
    clickNoise = clickFixed*sqrt(1 - clickWild) + ot.noise*sqrt(clickWild);
    // Hatchet: the pick's release now carries the string's brightness, so the
    // noise click is only the scrape on top of it.
    transientEnergy = clickNoise * transientEnv * CLICK_GAIN : transientFilter : *(pickSign);
    // Finger squeak: a fingertip sliding along a wound string rubs over its
    // windings, a band of noise that rises with how fast it moves. Plain
    // strings are smooth. It goes into the string at the pick point like the
    // pick's own scrape, so the pickups colour it as they colour the string.
    // (Hatchet: plain strings rub too, more quietly; and all of it is Noise's.)
    // One noise source, one band, for every rub the hand makes: a slide, a
    // bend, a hand moving between chords, a finger leaving a string.
    rubBand = no.noise : fi.bandpass(1, 1100, 4200);
    trigEdge = (trigger > 0) * (trigger' <= 0);
    keyAtPick = key : ba.sAndH(trigEdge);
    shiftTrig = trigEdge * wound * (abs(key - keyAtPick') >= 2);   // re-picked somewhere else: the hand moved
    gateFall = (ot.input.gate < 0.5) * (ot.input.gate' >= 0.5) * fretted;
    rubAmt = SQUEAK * ba.if(wound, 1, 0.35) * min(1, slideSpeed/40) * (glideTime >= 0.002) * (0.4 + 1.2*handsNoise)
           + BEND_RUB * min(1, bendSpeed/15) * handsNoise * 2
           + SHIFT_SQUEAK * en.ar(0.006, 0.07, shiftTrig) * handsNoise * 2 * (1 + 0.5*rnd(7))
           + LIFT_RUB * en.ar(0.001, 0.03, gateFall) * handsNoise * 2;
    squeakEnergy = rubBand * rubAmt;

    bounce(efficiency, signal) = result with {
        // TODO: Nonlinear efficiency?
        k = 0.3 * looseAmt * (82/ctlFreq);
        xc = signal : max(-1) : min(1);
        result = (xc - k*xc*xc*xc) * efficiency;
    };
    // Fret buzz: a hard pick on a wound string swings it into the frets, which
    // clip its swing — a rattle on the attack that goes as the note settles.
    // Decided per pick (control rate); costs a min/max per sample.
    buzzAmt = BUZZ * handsNoise * 2 * wound * max(0, pickSpeed - 0.7) / 0.3;
    buzz(x) = x - buzzAmt*(x - max(0 - BUZZ_AT, min(BUZZ_AT, x)));

    bridge = pm.lTermination(_
        : buzz
        : bounce(-bounceEfficiency)
        : bridgeFilter
        , pm.basicBlock);
    
    nut = pm.rTermination(pm.basicBlock, _
        : bounce(-bounceEfficiency)
        : nutFilter
        );
    

    //pickup(amount, x, y, s) = x, y, s+(x+y)*amount;
    pickup = pm.out;
    // excite = fingerEnergy + transientEnergy;
    // strike(pos01, excite) = (+(excite), +(excite:delay), _) with {
    //     fromPos = 0 / 100;
    //     toPos = 40 / 100;
    //     maxDelayS = pm.l2s(max(fromPos, toPos));
    //     delay = de.fdelay(maxDelayS, pm.l2s(it.interpolate_linear(pos01, fromPos, toPos)));
    // };
    //strike = pm.in; // Keep it simple
    strikePickup(thump, click, left, right, output) = (result_left, result_right, result_output) with {
        result_left = left + finalExcite + couple + squeakEnergy;
        result_right = right + finalExcite + couple + squeakEnergy;
        currentEnergy = (left+right):an.amp_follower(10/1000) :*(3);
        // Decided AT the pick and held for the note. Upstream reads it live,
        // so the pick's own click and the first reflections of its own pluck
        // count as "energy already in the string" and throttle the rest of the
        // excitation — badly on a short string, where they return within the
        // follower's window. That, not the string, was the weak top frets.
        energyRequired01 = fingerTravel-currentEnergy : it.remap(-0.1, 0.1, 0, 1) : max(0) : min(1) : ba.sAndH(trigger);
        appliedThump = thump * energyRequired01;
        appliedClick = click * energyRequired01*(1-articulationLegato);
        // A hammer-on or pull-off knocks the string: a re-fret under Legato with
        // the note held puts a little energy back instead of only re-pitching.
        // The knock goes in with the sign the string already has here, so it
        // adds to the motion instead of cancelling it at random.
        hammerSign = ((left+right) >= 0)*2 - 1 : ba.sAndH(hammerTrig);
        hammerPulse = en.ar(0.0003, 0.0015, hammerTrig) * HAMMER * it.interpolate_linear(pickSpeed, 0.5, 1) * hammerSign * hammerNeed;
        // self-limiting, like the pluck: it tops the string up toward a level, never past it
        hammerNeed = HAMMER_LEVEL*fingerTravel - currentEnergy : it.remap(-0.1, 0.1, 0, 1) : max(0) : min(1);
        // With the damping fixed, the same pick now puts MORE into a short string
        // than a long one (measured: +7 dB around the 12th-17th fret of the high
        // E against the low E). A real neck is close to even; this trims it.
        neckTrim = ba.db2linear(0 - 0.15*min(20, max(0, ctlNote - 60)));
        // each fret wire a slide crosses clicks at its own strength
        tickPulse = en.ar(0.0002, 0.0012, fretTick) * FRET_TICK * (0.4 + 1.2*handsNoise)
                  * (1 + 0.6*(no.noise : ba.sAndH(fretTick))) * (((left+right) >= 0)*2 - 1);
        stringSign = ((left+right) >= 0)*2 - 1;
        // a hammer-on: the fingertip hits the fret as well as the string
        hammerThud = (no.noise : fi.lowpass(2, 2200)) * en.ar(0.0002, 0.004, hammerOnTrig)
                   * HAMMER_THUD * (0.5 + handsNoise) * (1 + 0.4*rnd(7)) * it.interpolate_linear(pickSpeed, 0.5, 1);
        // a pull-off: the finger snags the string as it leaves — a small pluck
        pullPulse = en.ar(0.0004, 0.0025, pullTrig) : fi.lowpass(1, ctlFreq*3)
                  * PULL * (1 + 0.3*rnd(7)) * it.interpolate_linear(pickSpeed, 0.5, 1) * stringSign : *(hammerNeed);
        // a finger lifting off a fretted string flicks it as it goes
        liftPulse = en.ar(0.0003, 0.002, gateFall) : fi.lowpass(1, ctlFreq*2) * LIFT * handsNoise * 2 * stringSign;
        finalExcite = (appliedThump+appliedClick)*neckTrim+hammerPulse+tickPulse+hammerThud+pullPulse+liftPulse;
        extraThump = it.interpolate_linear(articulationMute, mixThump, 1.5) * fingerTravel01Pow;
        // a pickup cannot be past the fretting finger: cap the tap at the middle of the sounding length
        tap(pos, gain) = _ <: (_, de.fdelay(512, min(pos*ma.SR/fOpen, 0.5*ma.SR/ctlFreq))) : - : *(gain);
        pickups = _ <: tap(tapPos1, tapGain1), tap(tapPos2, tapGain2), tap(tapPos3, tapGain3), tap(tapPos4, tapGain4) :> _;
        result_output = (result_left + appliedThump*extraThump*(1-articulationLegato)*0.5) : pickups;
    };

    // If we need to limit the energy, we should do it in strike to reduce latency
    // limitString(left, right, out) = left+correction, right+correction, out with {
    //     total_energy = left+right;
    //     clamped_energy = total_energy : max(-1) : min(1);
    //     correction = (clamped_energy - total_energy) / 2;
    // };
    
    // This is an estimate from observation...
    butterworth1PoleLowpassCorrection(cutoff) = ((ma.log2(cutoff)-12)*0.333-0.75);
    // sampleCorrection = -4.5 + butterworth1PoleLowpassCorrection(stringCutoff)*2;
    pinkingCorrection(brightness) = brightness*0.3;
    sampleCorrection = -4.50 - 5*loopTilt; // GUITAR: same fit, in terms of the scaled tilt

    output = result with {
        chain = pm.chain(
            bridge
            : stringSegment(pickupS)
            : strikePickup(fingerEnergy, transientEnergy) // Controllable
            : stringSegment(halfPeriodS - pickupS + sampleCorrection - dispTau(stringFreq)/2)
            : nut
        );
        result = pm.endChain(chain);
    };

    //spectral_tilt = fi.spectral_tilt(0, 20, 5000, -1/2);

    bassFix = fi.highpass(1, 70) : fi.resonlp(pickupHz, pickupQ, 1);

    result = output : ot.filterString : bassFix : toneFilter : ot.dcblocker;
    bridgeWave = result;
};


process = bass;
