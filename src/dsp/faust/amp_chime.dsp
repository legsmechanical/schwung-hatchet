// Chime: an AC30 top boost. Two 12AT7 stages driven bright, the AC30's stack.
import("voices.lib");
process = fi.high_shelf(4, 2000) : drive(3, 29, 0.7) : at1 : miller : at2
        : ts[tse = ts.ts.ac30;] : pushpull(ba.db2linear(-4))
        : makeup(3, 29, 0.7);
