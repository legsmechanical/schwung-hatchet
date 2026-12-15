// Crunch: a JCM800. Three 12AX7 stages, the JCM800's stack.
import("voices.lib");
process = fi.highpass(1, 90) : drive(-2, 28, 0.45) : ax1 : miller : ax2 : miller : ax3
        : ts[tse = ts.ts.jcm800;] : pushpull(ba.db2linear(-3))
        : depth(5)
        : makeup(-2, 28, 0.45);
