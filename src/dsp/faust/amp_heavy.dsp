// Heavy: a chug machine. A tight boost in front (an overdrive that cuts the
// lows and pushes 720 Hz, so the low strings stay tight however hard it is
// driven), the feedback cascade plus two more 12AX7s, the Mesa's stack with
// the mids scooped, the 6V6s pushed, and the speaker's thump at 95 Hz that a
// palm-muted chug lives in.
import("voices.lib");
process = fi.highpass(2, 160) : fi.peak_eq_cq(9, 720, 0.8) : drive(20, 48, 0.25)
        : axcascade : miller : ax3 : miller : ax2
        : ts[tse = ts.ts.mesa;] : pushpull(ba.db2linear(-6))
        : fi.peak_eq_cq(7, 95, 1.1) : fi.peak_eq_cq(-4, 500, 0.9)
        : depth(8)
        : makeup(20, 48, 0.25);
