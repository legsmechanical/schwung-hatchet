// Stand-in speaker cabinet: no cabinet IRs are bundled with the NAM repo.
import("stdfaust.lib");
process = fi.highpass(2, 85) : fi.peak_eq_cq(-3, 400, 1.0) : fi.peak_eq_cq(3, 2400, 1.2) : fi.lowpass(4, 5000);
