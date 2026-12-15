// Lead: a Soldano SLO. The 12AX7 feedback cascade, the SLO's stack.
import("voices.lib");
process = fi.highpass(1, 110) : drive(19, 47, 0.4) : axcascade
        : ts[tse = ts.ts.soldano;] : pushpull(ba.db2linear(-10))
        : depth(6)
        : makeup(19, 47, 0.4);
