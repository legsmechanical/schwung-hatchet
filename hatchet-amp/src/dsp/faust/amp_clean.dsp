// Clean: a Twin. Two 12AU7 stages (lots of headroom), the Twin's tone stack.
import("voices.lib");
process = drive(-4, 32, 0.9) : au1 : miller : au2 : *(2.0)
        : ts[tse = ts.ts.twin;] : pushpull(ba.db2linear(-2))
        : makeup(-4, 32, 0.9);
