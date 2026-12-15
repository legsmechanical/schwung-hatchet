/* ------------------------------------------------------------
name: "amp_metal"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_metal -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Amp_metal_H__
#define  __DSP_Amp_metal_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include "valve.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS DSP_Amp_metal
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static double DSP_Amp_metal_faustpower2_f(double value) {
	return value * value;
}
static double DSP_Amp_metal_faustpower3_f(double value) {
	return value * value * value;
}

class DSP_Amp_metal : public dsp {
	
 private:
	
	int fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	FAUSTFLOAT fCheckbox0;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	double fConst12;
	FAUSTFLOAT fVslider0;
	FAUSTFLOAT fVslider1;
	double fConst13;
	double fConst14;
	FAUSTFLOAT fVslider2;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fRec19[2];
	double fRec20[3];
	double fVec0[2];
	double fConst19;
	double fRec21[2];
	double fRec22[2];
	double fConst20;
	double fConst21;
	double fConst22;
	double fRec23[2];
	double fConst23;
	double fRec24[2];
	double fConst24;
	double fConst25;
	double fRec32[2];
	double fRec33[3];
	double fVec1[2];
	double fConst26;
	double fRec34[2];
	double fRec35[2];
	double fRec36[2];
	double fRec37[2];
	double fConst27;
	double fConst28;
	double fConst29;
	double fConst30;
	double fConst31;
	double fConst32;
	double fConst33;
	double fConst34;
	double fConst35;
	double fConst36;
	double fConst37;
	double fConst38;
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fConst43;
	double fRec45[3];
	double fConst44;
	double fConst45;
	double fRec44[3];
	double fConst46;
	double fConst47;
	double fConst48;
	double fConst49;
	FAUSTFLOAT fHslider0;
	double fConst50;
	double fRec46[2];
	double fVec2[2];
	double fRec43[2];
	double fRec42[3];
	double fVec3[2];
	double fConst51;
	double fRec40[2];
	double fRec41[2];
	double fRec39[2];
	double fRec47[2];
	double fRec38[3];
	double fRec31[2];
	double fRec30[2];
	double fRec29[3];
	double fVec4[2];
	double fRec27[2];
	double fRec28[2];
	double fRec26[2];
	double fRec48[2];
	double fRec25[3];
	double fRec18[2];
	double fRec17[3];
	double fVec5[2];
	double fRec15[2];
	double fRec16[2];
	double fRec14[2];
	double fRec49[2];
	double fVec6[2];
	double fRec13[2];
	double fRec12[2];
	double fRec11[3];
	double fVec7[2];
	double fRec9[2];
	double fRec10[2];
	double fRec8[2];
	double fRec50[2];
	double fRec7[4];
	double fVec8[2];
	double fRec6[2];
	double fRec5[3];
	double fVec9[2];
	double fRec3[2];
	double fRec4[2];
	double fRec2[2];
	double fRec51[2];
	double fVec10[2];
	double fRec53[2];
	double fRec54[2];
	double fRec52[2];
	double fRec55[2];
	double fVec11[2];
	double fRec1[2];
	double fConst52;
	double fConst53;
	double fConst54;
	double fRec0[3];
	double fConst55;
	double fRec56[2];
	double fRec58[2];
	double fRec57[3];
	
 public:
	DSP_Amp_metal() {
	}
	
	DSP_Amp_metal(const DSP_Amp_metal&) = default;
	
	virtual ~DSP_Amp_metal() = default;
	
	DSP_Amp_metal& operator=(const DSP_Amp_metal&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_metal -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "amp_metal.dsp");
		m->declare("filters.lib/dcblockerat:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblockerat:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblockerat:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/filterbank:author", "Julius O. Smith III");
		m->declare("filters.lib/filterbank:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/filterbank:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/low_shelf:author", "Julius O. Smith III");
		m->declare("filters.lib/low_shelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/low_shelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/lowshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowshelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/peak_eq_cq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq_cq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq_cq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "LicenseRef-STK-4.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "amp_metal");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("tonestack.dsp/id", "tonestack_imp");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
		fConst1 = std::tan(345.57519189487726 / fConst0);
		fConst2 = 1.0 / fConst1;
		fConst3 = 1.0 / ((fConst2 + 1.0000000000000004) / fConst1 + 1.0);
		fConst4 = 1.0 / (fConst2 + 1.0);
		fConst5 = 1.0 - fConst2;
		fConst6 = std::tan(97.38937226128358 / fConst0);
		fConst7 = 1.0 / fConst6;
		fConst8 = 1.0 / (fConst7 + 1.0);
		fConst9 = 0.025 / fConst6;
		fConst10 = 1.0 / std::tan(20517.741620594938 / fConst0);
		fConst11 = 1.0 / (fConst10 + 1.0);
		fConst12 = 2.0 * fConst0;
		fConst13 = DSP_Amp_metal_faustpower2_f(fConst12);
		fConst14 = DSP_Amp_metal_faustpower3_f(fConst12);
		fConst15 = 3.0 * fConst14;
		fConst16 = 1.0 / std::tan(609.4689747964198 / fConst0);
		fConst17 = 1.0 / (fConst16 + 1.0);
		fConst18 = 1.0 - fConst10;
		fConst19 = 1.0 - fConst16;
		fConst20 = 3.141592653589793 / fConst0;
		fConst21 = 1.0 / (fConst20 + 1.0);
		fConst22 = 1.0 - fConst20;
		fConst23 = 1.0 - fConst7;
		fConst24 = 1.0 / std::tan(414.6902302738527 / fConst0);
		fConst25 = 1.0 / (fConst24 + 1.0);
		fConst26 = 1.0 - fConst24;
		fConst27 = 1.0 / std::tan(270.1769682087222 / fConst0);
		fConst28 = 1.0 / (fConst27 + 1.0);
		fConst29 = std::tan(2356.194490192345 / fConst0);
		fConst30 = 1.0 / fConst29;
		fConst31 = fConst0 * std::sin(4712.38898038469 / fConst0);
		fConst32 = 3365.9921288462074 / fConst31;
		fConst33 = (fConst30 + fConst32) / fConst29 + 1.0;
		fConst34 = 0.9302847925323914 / fConst33;
		fConst35 = 2.0 * (1.0 - 1.0 / DSP_Amp_metal_faustpower2_f(fConst29));
		fConst36 = std::tan(376.99111843077515 / fConst0);
		fConst37 = DSP_Amp_metal_faustpower2_f(fConst36);
		fConst38 = 1.0 / fConst36;
		fConst39 = (fConst38 + 1.414213562373095) / fConst36 + 1.0;
		fConst40 = 1.0 / (fConst37 * fConst39);
		fConst41 = 1.0 / fConst39;
		fConst42 = (fConst38 + -1.414213562373095) / fConst36 + 1.0;
		fConst43 = 2.0 * (1.0 - 1.0 / fConst37);
		fConst44 = 1.0 / fConst33;
		fConst45 = (fConst30 - fConst32) / fConst29 + 1.0;
		fConst46 = 6716.037247168711 / fConst31;
		fConst47 = (fConst30 + fConst46) / fConst29 + 1.0;
		fConst48 = (fConst30 - fConst46) / fConst29 + 1.0;
		fConst49 = 0.441 / fConst0;
		fConst50 = 1.0 - 44.1 / fConst0;
		fConst51 = 1.0 - fConst27;
		fConst52 = (fConst2 + -1.0000000000000004) / fConst1 + 1.0;
		fConst53 = 1.0 / DSP_Amp_metal_faustpower2_f(fConst1);
		fConst54 = 2.0 * (1.0 - fConst53);
		fConst55 = 705.6 / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fCheckbox0 = static_cast<FAUSTFLOAT>(0.0);
		fVslider0 = static_cast<FAUSTFLOAT>(0.5);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5);
		fVslider2 = static_cast<FAUSTFLOAT>(0.5);
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec19[l0] = 0.0;
		}
		for (int l1 = 0; l1 < 3; l1 = faust_wrap_add(l1, 1)) {
			fRec20[l1] = 0.0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fVec0[l2] = 0.0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec21[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec22[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec23[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec24[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec32[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 3; l8 = faust_wrap_add(l8, 1)) {
			fRec33[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec1[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec34[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec35[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec36[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec37[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 3; l14 = faust_wrap_add(l14, 1)) {
			fRec45[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 3; l15 = faust_wrap_add(l15, 1)) {
			fRec44[l15] = 0.0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec46[l16] = 0.0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fVec2[l17] = 0.0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec43[l18] = 0.0;
		}
		for (int l19 = 0; l19 < 3; l19 = faust_wrap_add(l19, 1)) {
			fRec42[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fVec3[l20] = 0.0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec40[l21] = 0.0;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec41[l22] = 0.0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec39[l23] = 0.0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec47[l24] = 0.0;
		}
		for (int l25 = 0; l25 < 3; l25 = faust_wrap_add(l25, 1)) {
			fRec38[l25] = 0.0;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec31[l26] = 0.0;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec30[l27] = 0.0;
		}
		for (int l28 = 0; l28 < 3; l28 = faust_wrap_add(l28, 1)) {
			fRec29[l28] = 0.0;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fVec4[l29] = 0.0;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec27[l30] = 0.0;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec28[l31] = 0.0;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec26[l32] = 0.0;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec48[l33] = 0.0;
		}
		for (int l34 = 0; l34 < 3; l34 = faust_wrap_add(l34, 1)) {
			fRec25[l34] = 0.0;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec18[l35] = 0.0;
		}
		for (int l36 = 0; l36 < 3; l36 = faust_wrap_add(l36, 1)) {
			fRec17[l36] = 0.0;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec5[l37] = 0.0;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec15[l38] = 0.0;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec16[l39] = 0.0;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec14[l40] = 0.0;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec49[l41] = 0.0;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fVec6[l42] = 0.0;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec13[l43] = 0.0;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec12[l44] = 0.0;
		}
		for (int l45 = 0; l45 < 3; l45 = faust_wrap_add(l45, 1)) {
			fRec11[l45] = 0.0;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fVec7[l46] = 0.0;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec9[l47] = 0.0;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec10[l48] = 0.0;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec8[l49] = 0.0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec50[l50] = 0.0;
		}
		for (int l51 = 0; l51 < 4; l51 = faust_wrap_add(l51, 1)) {
			fRec7[l51] = 0.0;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fVec8[l52] = 0.0;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec6[l53] = 0.0;
		}
		for (int l54 = 0; l54 < 3; l54 = faust_wrap_add(l54, 1)) {
			fRec5[l54] = 0.0;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fVec9[l55] = 0.0;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec3[l56] = 0.0;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec4[l57] = 0.0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec2[l58] = 0.0;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec51[l59] = 0.0;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fVec10[l60] = 0.0;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec53[l61] = 0.0;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec54[l62] = 0.0;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec52[l63] = 0.0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec55[l64] = 0.0;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fVec11[l65] = 0.0;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec1[l66] = 0.0;
		}
		for (int l67 = 0; l67 < 3; l67 = faust_wrap_add(l67, 1)) {
			fRec0[l67] = 0.0;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec56[l68] = 0.0;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec58[l69] = 0.0;
		}
		for (int l70 = 0; l70 < 3; l70 = faust_wrap_add(l70, 1)) {
			fRec57[l70] = 0.0;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual DSP_Amp_metal* clone() {
		return new DSP_Amp_metal(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_metal");
		ui_interface->declare(&fCheckbox0, "alias", "");
		ui_interface->declare(&fCheckbox0, "tooltip", "Allow frequencies below 31Hz");
		ui_interface->addCheckButton(".amp.highgain", &fCheckbox0);
		ui_interface->declare(&fVslider1, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Bass", &fVslider1, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->declare(&fVslider0, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Middle", &fVslider0, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->declare(&fVslider2, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Treble", &fVslider2, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(5e+01), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+02), FAUSTFLOAT(0.1));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		int iSlow0 = static_cast<int>(static_cast<double>(fCheckbox0));
		double fSlow1 = static_cast<double>(fVslider0);
		double fSlow2 = 0.0009400000000000001 * fSlow1;
		double fSlow3 = static_cast<double>(fVslider1);
		double fSlow4 = std::exp(3.4 * (fSlow3 + -1.0));
		double fSlow5 = 0.04760000000000001 * fSlow4;
		double fSlow6 = fConst12 * (fSlow2 + fSlow5 + 0.010502000000000001);
		double fSlow7 = 8.948800000000001e-07 * fSlow1;
		double fSlow8 = fConst13 * (fSlow1 * (4.4744000000000004e-05 * fSlow4 + -3.38212e-06 - fSlow7) + 0.00023359 * fSlow4 + 6.0818e-06);
		double fSlow9 = fSlow6 + fSlow8;
		double fSlow10 = 9.277800000000001e-09 * fSlow4 - 1.8555600000000002e-10 * fSlow1;
		double fSlow11 = 3.3135000000000005e-08 * fSlow4;
		double fSlow12 = fConst14 * (fSlow1 * (fSlow10 + -4.771440000000001e-10) + fSlow11 + 6.627000000000001e-10);
		double fSlow13 = -1.0 - (fSlow9 + fSlow12);
		double fSlow14 = 0.23367697478018187 / fSlow13;
		double fSlow15 = static_cast<double>(fVslider2);
		double fSlow16 = fConst13 * (1.41e-06 * fSlow15 + fSlow1 * (1.0358800000000002e-06 - fSlow7) + fSlow4 * (4.4744000000000004e-05 * fSlow1 + 1.269e-05) + 2.538e-07);
		double fSlow17 = fSlow1 * (fSlow10 + 1.8555600000000002e-10) + fSlow15 * (fSlow11 + 6.627000000000001e-10 * (1.0 - fSlow1));
		double fSlow18 = fConst15 * fSlow17;
		double fSlow19 = fConst12 * (fSlow5 + fSlow2 + 0.00015 * fSlow15 + 0.000952);
		double fSlow20 = fSlow16 + fSlow18 - fSlow19;
		double fSlow21 = fConst49 * static_cast<double>(fHslider0);
		double fSlow22 = 1.0 / fSlow13;
		double fSlow23 = fSlow8 - (fSlow6 + 3.0 * (1.0 - fSlow12));
		double fSlow24 = fSlow9 - 3.0 * (fSlow12 + 1.0);
		double fSlow25 = fSlow6 + fSlow12 + (-1.0 - fSlow8);
		double fSlow26 = fSlow19 + fSlow16;
		double fSlow27 = fSlow26 - fSlow18;
		double fSlow28 = fConst14 * fSlow17;
		double fSlow29 = fSlow19 + fSlow28 - fSlow16;
		double fSlow30 = fSlow26 + fSlow28;
		double fSlow31 = 0.251188643150958 / fSlow13;
		double fSlow32 = fConst55 * (fSlow3 + -0.5);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec19[0] = 0.9302847925323914 * (fRec25[1] + fRec25[2]) - 0.8605695850647829 * fRec19[1];
			fRec20[0] = fRec19[0] - (1.8405051250752198 * fRec20[1] + 0.8612942439318627 * fRec20[2]);
			double fTemp0 = 1.8508996845035413 * fRec20[1] + 0.9254498422517706 * (fRec20[2] + fRec20[0]);
			double fTemp1 = fTemp0 / (1e+05 + Ranode(TUBE_TABLE_12AX7_250k, fRec22[1]));
			fVec0[0] = fTemp1;
			fRec21[0] = fConst17 * (8.2e+02 * (fTemp1 + fVec0[1]) - fConst19 * fRec21[1]);
			fRec22[0] = -147.47524390243905 + Ftube(TUBE_TABLE_12AX7_250k, -0.840703 + fTemp0 + fRec21[0]);
			double fTemp2 = fRec22[0] - fRec22[1];
			fRec23[0] = fConst21 * (fConst22 * fRec23[1] + 0.025 * fTemp2);
			fRec24[0] = fConst8 * (fConst9 * fTemp2 - fConst23 * fRec24[1]);
			fRec32[0] = 0.9302847925323914 * (fRec38[1] + fRec38[2]) - 0.8605695850647829 * fRec32[1];
			fRec33[0] = fRec32[0] - (1.8405051250752198 * fRec33[1] + 0.8612942439318627 * fRec33[2]);
			double fTemp3 = 1.8508996845035413 * fRec33[1] + 0.9254498422517706 * (fRec33[2] + fRec33[0]);
			double fTemp4 = fTemp3 / (1e+05 + Ranode(TUBE_TABLE_12AX7_250k, fRec35[1]));
			fVec1[0] = fTemp4;
			fRec34[0] = fConst25 * (1.5e+03 * (fTemp4 + fVec1[1]) - fConst26 * fRec34[1]);
			fRec35[0] = -169.71433333333334 + Ftube(TUBE_TABLE_12AX7_250k, -1.204285 + fTemp3 + fRec34[0]);
			double fTemp5 = fRec35[0] - fRec35[1];
			fRec36[0] = fConst8 * (fConst9 * fTemp5 - fConst23 * fRec36[1]);
			fRec37[0] = fConst21 * (fConst22 * fRec37[1] + 0.025 * fTemp5);
			fRec45[0] = static_cast<double>(input0[i0]) - fConst41 * (fConst42 * fRec45[2] + fConst43 * fRec45[1]);
			double fTemp6 = fConst35 * fRec44[1];
			fRec44[0] = fConst40 * (fRec45[2] + (fRec45[0] - 2.0 * fRec45[1])) - fConst44 * (fConst45 * fRec44[2] + fTemp6);
			fRec46[0] = fSlow21 + fConst50 * fRec46[1];
			double fTemp7 = 3e+01 * fRec46[0];
			double fTemp8 = (fTemp6 + fConst47 * fRec44[0] + fConst48 * fRec44[2]) * std::pow(1e+01, 0.05 * (14.0 + fTemp7));
			fVec2[0] = fTemp8;
			fRec43[0] = fConst34 * (fTemp8 + fVec2[1]) - 0.8605695850647829 * fRec43[1];
			fRec42[0] = fRec43[0] - (1.8405051250752198 * fRec42[1] + 0.8612942439318627 * fRec42[2]);
			double fTemp9 = 1.8508996845035413 * fRec42[1] + 0.9254498422517706 * (fRec42[2] + fRec42[0]);
			double fTemp10 = fTemp9 / (1e+05 + Ranode(TUBE_TABLE_12AX7_68k, fRec41[1]));
			fVec3[0] = fTemp10;
			fRec40[0] = fConst28 * (2.7e+03 * (fTemp10 + fVec3[1]) - fConst51 * fRec40[1]);
			fRec41[0] = -191.42014814814814 + Ftube(TUBE_TABLE_12AX7_68k, -1.581656 + fTemp9 + fRec40[0]);
			double fTemp11 = fRec41[0] - fRec41[1];
			fRec39[0] = fConst8 * (fConst9 * fTemp11 - fConst23 * fRec39[1]);
			fRec47[0] = fConst21 * (fConst22 * fRec47[1] + 0.025 * fTemp11);
			fRec38[0] = 0.6 * ((iSlow0) ? fRec37[0] : fRec36[0]) + ((iSlow0) ? fRec47[0] : fRec39[0]);
			fRec31[0] = -(fConst11 * (fConst18 * fRec31[1] - (fRec38[1] + fRec38[0])));
			fRec30[0] = 0.9302847925323914 * (fRec31[1] + fRec31[0]) - 0.8605695850647829 * fRec30[1];
			fRec29[0] = fRec30[0] - (1.8405051250752198 * fRec29[1] + 0.8612942439318627 * fRec29[2]);
			double fTemp12 = 1.8508996845035413 * fRec29[1] + 0.9254498422517706 * (fRec29[2] + fRec29[0]);
			double fTemp13 = fTemp12 / (1e+05 + Ranode(TUBE_TABLE_12AX7_250k, fRec28[1]));
			fVec4[0] = fTemp13;
			fRec27[0] = fConst25 * (1.5e+03 * (fTemp13 + fVec4[1]) - fConst26 * fRec27[1]);
			fRec28[0] = -169.71433333333334 + Ftube(TUBE_TABLE_12AX7_250k, -1.204285 + fTemp12 + fRec27[0]);
			double fTemp14 = fRec28[0] - fRec28[1];
			fRec26[0] = fConst8 * (fConst9 * fTemp14 - fConst23 * fRec26[1]);
			fRec48[0] = fConst21 * (fConst22 * fRec48[1] + 0.025 * fTemp14);
			fRec25[0] = 0.6 * ((iSlow0) ? fRec23[0] : fRec24[0]) + ((iSlow0) ? fRec48[0] : fRec26[0]);
			fRec18[0] = 0.9302847925323914 * (fRec25[1] + fRec25[0]) - 0.8605695850647829 * fRec18[1];
			fRec17[0] = fRec18[0] - (1.8405051250752198 * fRec17[1] + 0.8612942439318627 * fRec17[2]);
			double fTemp15 = 1.8508996845035413 * fRec17[1] + 0.9254498422517706 * (fRec17[2] + fRec17[0]);
			double fTemp16 = fTemp15 / (1e+05 + Ranode(TUBE_TABLE_12AX7_250k, fRec16[1]));
			fVec5[0] = fTemp16;
			fRec15[0] = fConst17 * (8.2e+02 * (fTemp16 + fVec5[1]) - fConst19 * fRec15[1]);
			fRec16[0] = -147.47524390243905 + Ftube(TUBE_TABLE_12AX7_250k, -0.840703 + fTemp15 + fRec15[0]);
			double fTemp17 = fRec16[0] - fRec16[1];
			fRec14[0] = fConst8 * (fConst9 * fTemp17 - fConst23 * fRec14[1]);
			fRec49[0] = fConst21 * (fConst22 * fRec49[1] + 0.025 * fTemp17);
			double fTemp18 = ((iSlow0) ? fRec49[0] : fRec14[0]);
			fVec6[0] = fTemp18;
			fRec13[0] = -(fConst11 * (fConst18 * fRec13[1] - (fTemp18 + fVec6[1])));
			fRec12[0] = 0.9302847925323914 * (fRec13[1] + fRec13[0]) - 0.8605695850647829 * fRec12[1];
			fRec11[0] = fRec12[0] - (1.8405051250752198 * fRec11[1] + 0.8612942439318627 * fRec11[2]);
			double fTemp19 = 1.8508996845035413 * fRec11[1] + 0.9254498422517706 * (fRec11[2] + fRec11[0]);
			double fTemp20 = fTemp19 / (1e+05 + Ranode(TUBE_TABLE_12AX7_250k, fRec10[1]));
			fVec7[0] = fTemp20;
			fRec9[0] = fConst17 * (8.2e+02 * (fTemp20 + fVec7[1]) - fConst19 * fRec9[1]);
			fRec10[0] = -147.47524390243905 + Ftube(TUBE_TABLE_12AX7_250k, -0.840703 + fTemp19 + fRec9[0]);
			double fTemp21 = fRec10[0] - fRec10[1];
			fRec8[0] = fConst8 * (fConst9 * fTemp21 - fConst23 * fRec8[1]);
			fRec50[0] = fConst21 * (fConst22 * fRec50[1] + 0.025 * fTemp21);
			fRec7[0] = ((iSlow0) ? fRec50[0] : fRec8[0]) - fSlow22 * (fSlow23 * fRec7[1] + fSlow24 * fRec7[2] + fSlow25 * fRec7[3]);
			double fTemp22 = fSlow20 * fRec7[1] + fSlow27 * fRec7[2] + fSlow29 * fRec7[3] - fSlow30 * fRec7[0];
			fVec8[0] = fSlow31 * fTemp22;
			fRec6[0] = fSlow14 * fTemp22 + 0.9302847925323914 * fVec8[1] - 0.8605695850647829 * fRec6[1];
			fRec5[0] = fRec6[0] - (1.8405051250752198 * fRec5[1] + 0.8612942439318627 * fRec5[2]);
			double fTemp23 = 1.8508996845035413 * fRec5[1] + 0.9254498422517706 * (fRec5[2] + fRec5[0]);
			double fTemp24 = fTemp23 / (1e+05 + Ranode(TUBE_TABLE_6V6_250k, fRec4[1]));
			fVec9[0] = fTemp24;
			fRec3[0] = fConst11 * (4.1e+02 * (fTemp24 + fVec9[1]) - fConst18 * fRec3[1]);
			fRec4[0] = -110.3119512195122 + Ftube(TUBE_TABLE_6V6_250k, -0.572721 + fTemp23 + fRec3[0]);
			double fTemp25 = fRec4[0] - fRec4[1];
			fRec2[0] = fConst8 * (fConst9 * fTemp25 - fConst23 * fRec2[1]);
			fRec51[0] = fConst21 * (fConst22 * fRec51[1] + 0.025 * fTemp25);
			double fTemp26 = fTemp23 / (1e+05 + Ranode(TUBE_TABLE_6V6_68k, fRec54[1]));
			fVec10[0] = fTemp26;
			fRec53[0] = fConst11 * (4.1e+02 * (fTemp26 + fVec10[1]) - fConst18 * fRec53[1]);
			fRec54[0] = -108.22585365853661 + Ftube(TUBE_TABLE_6V6_68k, -0.581274 + fTemp23 + fRec53[0]);
			double fTemp27 = fRec54[0] - fRec54[1];
			fRec52[0] = fConst8 * (fConst9 * fTemp27 - fConst23 * fRec52[1]);
			fRec55[0] = fConst21 * (fConst22 * fRec55[1] + 0.025 * fTemp27);
			double fTemp28 = std::min<double>(0.7, ((iSlow0) ? fRec51[0] : fRec2[0])) + std::max<double>(-0.75, ((iSlow0) ? fRec55[0] : fRec52[0]));
			fVec11[0] = fTemp28;
			fRec1[0] = -(fConst4 * (fConst5 * fRec1[1] - (fTemp28 + fVec11[1])));
			fRec0[0] = fRec1[0] - fConst3 * (fConst52 * fRec0[2] + fConst54 * fRec0[1]);
			fRec56[0] = fSlow32 + fConst50 * fRec56[1];
			fRec58[0] = -(fConst4 * (fConst5 * fRec58[1] - fConst2 * (fTemp28 - fVec11[1])));
			fRec57[0] = fRec58[0] - fConst3 * (fConst52 * fRec57[2] + fConst54 * fRec57[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fConst3 * ((fRec0[2] + fRec0[0] + 2.0 * fRec0[1]) * std::pow(1e+01, 0.05 * fRec56[0]) + fConst53 * (fRec57[2] + (fRec57[0] - 2.0 * fRec57[1]))) * std::pow(1e+01, -(0.015 * (-15.0 + fTemp7))));
			fRec19[1] = fRec19[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec32[1] = fRec32[0];
			fRec33[2] = fRec33[1];
			fRec33[1] = fRec33[0];
			fVec1[1] = fVec1[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec45[2] = fRec45[1];
			fRec45[1] = fRec45[0];
			fRec44[2] = fRec44[1];
			fRec44[1] = fRec44[0];
			fRec46[1] = fRec46[0];
			fVec2[1] = fVec2[0];
			fRec43[1] = fRec43[0];
			fRec42[2] = fRec42[1];
			fRec42[1] = fRec42[0];
			fVec3[1] = fVec3[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec39[1] = fRec39[0];
			fRec47[1] = fRec47[0];
			fRec38[2] = fRec38[1];
			fRec38[1] = fRec38[0];
			fRec31[1] = fRec31[0];
			fRec30[1] = fRec30[0];
			fRec29[2] = fRec29[1];
			fRec29[1] = fRec29[0];
			fVec4[1] = fVec4[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec48[1] = fRec48[0];
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fVec5[1] = fVec5[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec49[1] = fRec49[0];
			fVec6[1] = fVec6[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fVec7[1] = fVec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec50[1] = fRec50[0];
			for (int j0 = 3; j0 > 0; j0 = faust_wrap_sub(j0, 1)) {
				fRec7[j0] = fRec7[faust_wrap_sub(j0, 1)];
			}
			fVec8[1] = fVec8[0];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fVec9[1] = fVec9[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec51[1] = fRec51[0];
			fVec10[1] = fVec10[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec52[1] = fRec52[0];
			fRec55[1] = fRec55[0];
			fVec11[1] = fVec11[0];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec56[1] = fRec56[0];
			fRec58[1] = fRec58[0];
			fRec57[2] = fRec57[1];
			fRec57[1] = fRec57[0];
		}
	}

};

#endif
