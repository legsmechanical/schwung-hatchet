// Metal: a modern high-gain amp with a boost in front. A tight high-pass and
// a mid hump (an overdrive pedal's job), the feedback cascade plus one more
// 12AX7, the Engl's stack.
import("voices.lib");
process = fi.highpass(2, 120) : fi.peak_eq_cq(6, 750, 0.7) : drive(14, 44, 0.3)
        : axcascade : miller : ax3 : ts[tse = ts.ts.engl;] : pushpull(ba.db2linear(-12))
        : depth(8)
        : makeup(14, 44, 0.3);
