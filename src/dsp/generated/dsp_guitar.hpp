/* ------------------------------------------------------------
author: "Punk Labs LLC"
copyright: "2024 Punk Labs LLC"
name: "CHONK guitar string prototype"
version: "1.0"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Guitar -dtl 65536 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Guitar_H__
#define  __DSP_Guitar_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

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
#define FAUSTCLASS DSP_Guitar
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

class DSP_GuitarSIG0 {
	
  private:
	
	int iVec27[2];
	int iRec54[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsDSP_GuitarSIG0() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG0() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			iVec27[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			iRec54[l74] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec27[0] = 1;
			iRec54[0] = (faust_wrap_add(iVec27[1], iRec54[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec54[0]));
			iVec27[1] = iVec27[0];
			iRec54[1] = iRec54[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

class DSP_GuitarSIG1 {
	
  private:
	
	int iRec69[2];
	int fSampleRate;
	float fConst74;
	float fConst75;
	int iConst76;
	int iRec70[2];
	float fRec68[2];
	float fRec71[2];
	float fRec67[2];
	
  public:
	
	int getNumInputsDSP_GuitarSIG1() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG1() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst74 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst75 = fConst74 / std::min<float>(std::min<float>(4.8e+04f, fConst74), fConst74);
		iConst76 = static_cast<int>(fConst75);
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			iRec69[l88] = 0;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			iRec70[l89] = 0;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec68[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fRec71[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec67[l92] = 0.0f;
		}
	}
	
	void fillDSP_GuitarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iRec69[0] = faust_wrap_add(1, iRec69[1]);
			iRec70[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec70[1]));
			fRec68[0] = (((iRec69[1] % iConst76) == 0) ? 4.656613e-10f * static_cast<float>(iRec70[0]) : fRec68[1]);
			float fTemp120 = ((fRec68[0] != fRec68[1]) ? fConst75 : -1.0f + fRec71[1]);
			fRec71[0] = fTemp120;
			fRec67[0] = ((fTemp120 > 0.0f) ? fRec67[1] + (fRec68[0] - fRec67[1]) / fTemp120 : fRec68[0]);
			table[i2] = fRec67[0];
			iRec69[1] = iRec69[0];
			iRec70[1] = iRec70[0];
			fRec68[1] = fRec68[0];
			fRec71[1] = fRec71[0];
			fRec67[1] = fRec67[0];
		}
	}

};

static DSP_GuitarSIG1* newDSP_GuitarSIG1() { return (DSP_GuitarSIG1*)new DSP_GuitarSIG1(); }
static void deleteDSP_GuitarSIG1(DSP_GuitarSIG1* dsp) { delete dsp; }

static float DSP_Guitar_faustpower2_f(float value) {
	return value * value;
}
static float DSP_Guitar_faustpower3_f(float value) {
	return value * value * value;
}
static float ftbl0DSP_GuitarSIG0[65536];
static float ftbl1DSP_GuitarSIG1[8192];

class DSP_Guitar : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fEntry0;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	FAUSTFLOAT fEntry1;
	float fConst27;
	FAUSTFLOAT fEntry2;
	float fVec1[2];
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fEntry4;
	float fConst28;
	FAUSTFLOAT fButton0;
	float fVec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT fHslider3;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fButton1;
	float fConst31;
	float fRec27[2];
	FAUSTFLOAT fButton2;
	float fRec28[2];
	float fConst32;
	FAUSTFLOAT fHslider4;
	float fRec29[2];
	float fRec26[2];
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT fEntry8;
	FAUSTFLOAT fEntry9;
	float fVec3[2];
	float fVec4[2];
	float fRec30[2];
	float fVec5[2];
	float fRec25[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fEntry10;
	float fRec24[2];
	int IOTA0;
	float fConst33;
	float fRec6[2];
	float fConst34;
	float fRec31[2];
	float fConst35;
	float fConst36;
	float fConst37;
	int iRec33[2];
	float fVec6[2];
	float fConst38;
	float fRec32[2];
	FAUSTFLOAT fEntry11;
	FAUSTFLOAT fHslider6;
	float fRec35[2];
	FAUSTFLOAT fButton3;
	float fRec36[2];
	FAUSTFLOAT fEntry12;
	float fConst39;
	float fRec37[2];
	float fRec34[2];
	FAUSTFLOAT fEntry13;
	FAUSTFLOAT fEntry14;
	float fConst40;
	float fConst41;
	float fConst42;
	int iVec7[2];
	int iVec8[2];
	int iRec38[2];
	float fConst43;
	FAUSTFLOAT fHslider7;
	float fRec39[2];
	float fRec7[2];
	float fRec8[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fButton4;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fEntry15;
	FAUSTFLOAT fEntry16;
	FAUSTFLOAT fButton5;
	float fVec9[2];
	float fRec41[2];
	float fConst44;
	float fVec10[2];
	float fConst45;
	float fRec42[2];
	float fRec40[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fVec11[2];
	float fRec43[2];
	float fVec12[2];
	float fConst49;
	float fRec9[2];
	float fVec13[2];
	float fRec10[2];
	float fVec14[2];
	float fRec11[2];
	float fVec15[2];
	float fRec12[2];
	float fVec16[2];
	float fRec13[2];
	float fRec14[4096];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[4096];
	float fVec17[2];
	float fConst50;
	float fRec19[2];
	int iVec18[2];
	int iRec20[2];
	float fRec21[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fVec19[2];
	int iVec20[2];
	int iRec44[2];
	float fConst54;
	float fRec45[2];
	FAUSTFLOAT fEntry17;
	float fConst55;
	float fConst56;
	float fConst57;
	int iVec21[2];
	int iRec47[2];
	float fConst58;
	float fVec22[2];
	float fRec46[2];
	int iVec23[2];
	int iRec49[2];
	float fConst59;
	float fVec24[2];
	float fRec48[2];
	int iRec50[2];
	float fConst60;
	float fConst61;
	float fConst62;
	float fConst63;
	float fConst64;
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec51[3];
	int iVec25[2];
	int iRec52[2];
	float fConst68;
	FAUSTFLOAT fEntry18;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fEntry19;
	float fVec26[2];
	float fRec53[2];
	float fConst69;
	float fRec55[2];
	float fConst70;
	float fRec56[2];
	float fConst71;
	float fRec57[2];
	float fConst72;
	float fRec58[2];
	int iVec28[2];
	int iRec59[2];
	float fRec61[2];
	int iRec62[2];
	float fConst73;
	float fVec29[2];
	float fRec63[2];
	float fVec30[3];
	float fRec60[2];
	float fRec64[2];
	FAUSTFLOAT fEntry20;
	FAUSTFLOAT fEntry21;
	int iRec72[2];
	int iRec75[2];
	float fConst77;
	int iConst78;
	float fRec74[2];
	float fRec76[2];
	float fRec73[2];
	float fConst79;
	float fRec77[2];
	float fVec31[2];
	float fRec78[2];
	float fVec32[2];
	float fRec66[2];
	float fRec65[2];
	float fConst80;
	float fConst81;
	float fConst82;
	float fConst83;
	float fConst84;
	float fConst85;
	float fConst86;
	float fConst87;
	float fConst88;
	float fConst89;
	float fConst90;
	float fRec79[3];
	float fConst91;
	float fConst92;
	float fRec81[2];
	int iVec33[2];
	int iRec80[2];
	float fConst93;
	float fRec22[4096];
	float fVec34[4096];
	float fRec23[2];
	FAUSTFLOAT fHslider13;
	float fRec82[2];
	float fVec35[1024];
	float fVec36[2];
	float fConst94;
	float fRec5[2];
	float fConst95;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec37[2];
	float fRec1[2];
	float fConst96;
	float fRec0[2];
	
 public:
	DSP_Guitar() {
	}
	
	DSP_Guitar(const DSP_Guitar&) = default;
	
	virtual ~DSP_Guitar() = default;
	
	DSP_Guitar& operator=(const DSP_Guitar&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("author", "Punk Labs LLC");
		m->declare("basics.lib/downSample:author", "Romain Michon");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/sAndH:author", "Romain Michon");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Guitar -dtl 65536 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("copyright", "2024 Punk Labs LLC");
		m->declare("delays.lib/fdelay4:author", "Julius O. Smith III");
		m->declare("delays.lib/fdelayltv:author", "Julius O. Smith III");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "1.3.0");
		m->declare("filename", "guitar.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/dcblockerat:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblockerat:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblockerat:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/resonlp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonlp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonlp:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/spectral_tilt:author", "Julius O. Smith III");
		m->declare("filters.lib/spectral_tilt:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/spectral_tilt:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1sb:license", "LicenseRef-STK-4.3");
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
		m->declare("interpolators.lib/interpolate_linear:author", "Stéphane Letz");
		m->declare("interpolators.lib/interpolate_linear:licence", "MIT");
		m->declare("interpolators.lib/name", "Faust Interpolator Library");
		m->declare("interpolators.lib/remap:author", "David Braun");
		m->declare("interpolators.lib/version", "1.6.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "CHONK guitar string prototype");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "1.6.0");
		m->declare("onetrick.lib/copyright", "Copyright (c) 2023 Punk Labs LLC");
		m->declare("onetrick.lib/license", "GPLv3 (or later)");
		m->declare("onetrick.lib/name", "OneTrick DSP Library");
		m->declare("oscillators.lib/hs_oscsin:author", "Mike Olsen");
		m->declare("oscillators.lib/hs_phasor:author", "Mike Olsen, revised by Stéphane Letz");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.8.0");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "1.2.0");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("version", "1.0");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
		DSP_GuitarSIG0* sig0 = newDSP_GuitarSIG0();
		sig0->instanceInitDSP_GuitarSIG0(sample_rate);
		sig0->fillDSP_GuitarSIG0(65536, ftbl0DSP_GuitarSIG0);
		DSP_GuitarSIG1* sig1 = newDSP_GuitarSIG1();
		sig1->instanceInitDSP_GuitarSIG1(sample_rate);
		sig1->fillDSP_GuitarSIG1(8192, ftbl1DSP_GuitarSIG1);
		deleteDSP_GuitarSIG0(sig0);
		deleteDSP_GuitarSIG1(sig1);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = 62.831852f / fConst0;
		fConst2 = 1.0f / (fConst1 + 1.0f);
		fConst3 = 1382.3008f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = std::tan(219.91148f / fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = 1.0f / (fConst6 + 1.0f);
		fConst8 = 1.0f - fConst6;
		fConst9 = std::tan(20420.352f / fConst0);
		fConst10 = std::tan(46985.598f / fConst0);
		fConst11 = fConst9 / (fConst5 * fConst10);
		fConst12 = 1.0f / std::tan(0.5f / fConst0);
		fConst13 = 6283.1855f / fConst0;
		fConst14 = std::tan(fConst13);
		fConst15 = 12566.371f * (fConst9 / fConst14);
		fConst16 = 1.0f / (fConst12 + fConst15);
		fConst17 = fConst15 - fConst12;
		fConst18 = std::tan(14457.107f / fConst0);
		fConst19 = fConst14 / fConst18;
		fConst20 = 12566.371f * (fConst10 / fConst14);
		fConst21 = fConst12 + fConst20;
		fConst22 = 1.0f / (fConst12 + 12566.371f);
		fConst23 = 12566.371f - fConst12;
		fConst24 = 12566.371f * (fConst18 / fConst14);
		fConst25 = fConst12 + fConst24;
		fConst26 = 0.0022727272f * fConst0;
		fConst27 = 0.0011363636f * fConst0;
		fConst28 = std::exp(-(333.33334f / fConst0));
		fConst29 = std::exp(-(2.5e+02f / fConst0));
		fConst30 = 1.0f - fConst29;
		fConst31 = std::exp(-(1e+03f / fConst0));
		fConst32 = 1.0f / fConst0;
		fConst33 = 0.013620974f * fConst0;
		fConst34 = std::exp(-(5e+01f / fConst0));
		fConst35 = 2764.6016f / fConst0;
		fConst36 = 1.0f / std::tan(28.274334f / fConst0);
		fConst37 = 1.0f / (fConst36 + 1.0f);
		fConst38 = 1.0f - fConst36;
		fConst39 = std::exp(-(1e+02f / fConst0));
		fConst40 = 0.001f * fConst0;
		fConst41 = std::max<float>(1.0f, fConst40);
		fConst42 = 1.0f / fConst41;
		fConst43 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst44 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst45 = 0.002f * fConst0;
		fConst46 = 0.0003f * fConst0;
		fConst47 = std::max<float>(1.0f, fConst46);
		fConst48 = 1.0f / fConst47;
		fConst49 = 12566.371f / fConst14;
		fConst50 = 1.0f - fConst39;
		fConst51 = 0.0002f * fConst0;
		fConst52 = std::max<float>(1.0f, fConst51);
		fConst53 = 1.0f / fConst52;
		fConst54 = 1.0f / std::max<float>(1.0f, 0.0012f * fConst0);
		fConst55 = 4146.9023f / fConst0;
		fConst56 = std::max<float>(1.0f, 0.0004f * fConst0);
		fConst57 = 1.0f / fConst56;
		fConst58 = 1.0f / std::max<float>(1.0f, 0.0025f * fConst0);
		fConst59 = 1.0f / std::max<float>(1.0f, fConst45);
		fConst60 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst61 = std::tan(6911.504f / fConst0);
		fConst62 = 1.0f / fConst61;
		fConst63 = (fConst62 + 1.4142135f) / fConst61 + 1.0f;
		fConst64 = 0.005f / fConst63;
		fConst65 = 1.0f / fConst63;
		fConst66 = (fConst62 + -1.4142135f) / fConst61 + 1.0f;
		fConst67 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fConst61));
		fConst68 = 1.0f / std::max<float>(1.0f, 0.004f * fConst0);
		fConst69 = 4.4e+02f / fConst0;
		fConst70 = 8.8e+02f / fConst0;
		fConst71 = 1.32e+03f / fConst0;
		fConst72 = 1.76e+03f / fConst0;
		fConst73 = 0.0045454544f * fConst0;
		fConst77 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst78 = static_cast<int>(fConst77);
		fConst79 = 5e+03f / fConst0;
		fConst80 = std::tan(13194.689f / fConst0);
		fConst81 = fConst0 * fConst80;
		fConst82 = DSP_Guitar_faustpower2_f(std::sqrt(4.0f * DSP_Guitar_faustpower2_f(fConst0) * std::tan(3455.752f / fConst0) * fConst80));
		fConst83 = 2.0f * fConst81 - 0.5f * (fConst82 / fConst81);
		fConst84 = DSP_Guitar_faustpower2_f(fConst32) * fConst82;
		fConst85 = 2.0f * (fConst83 / fConst0);
		fConst86 = fConst84 + fConst85 + 4.0f;
		fConst87 = 2.0f * (fConst83 / (fConst0 * fConst86));
		fConst88 = 1.0f / fConst86;
		fConst89 = 2.0f * fConst84 + -8.0f;
		fConst90 = fConst84 + (4.0f - fConst85);
		fConst91 = std::max<float>(1.0f, 0.006f * fConst0);
		fConst92 = 1.0f / fConst91;
		fConst93 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst94 = fConst24 - fConst12;
		fConst95 = fConst20 - fConst12;
		fConst96 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry2 = static_cast<FAUSTFLOAT>(36.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(6e+01f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(18.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(1.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry13 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry14 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider10 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry15 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry16 = static_cast<FAUSTFLOAT>(0.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry17 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry18 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider11 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider12 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry19 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry20 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry21 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider13 = static_cast<FAUSTFLOAT>(5e+01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec27[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec28[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec29[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec26[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec30[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec25[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec24[l12] = 0.0f;
		}
		IOTA0 = 0;
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec31[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			iRec33[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec32[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec35[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec36[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec37[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec34[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			iVec7[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			iVec8[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			iRec38[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec39[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec7[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec8[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fVec9[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec41[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fVec10[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec42[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec40[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fVec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec43[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec9[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec13[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec10[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fVec14[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec11[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fVec15[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec12[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fVec16[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec13[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 4096; l45 = faust_wrap_add(l45, 1)) {
			fRec14[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec15[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec16[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec17[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 4096; l49 = faust_wrap_add(l49, 1)) {
			fRec18[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fVec17[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec19[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			iVec18[l52] = 0;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			iRec20[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec21[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fVec19[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			iVec20[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iRec44[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec45[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			iVec21[l59] = 0;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			iRec47[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fVec22[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec46[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			iVec23[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			iRec49[l64] = 0;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fVec24[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec48[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			iRec50[l67] = 0;
		}
		for (int l68 = 0; l68 < 3; l68 = faust_wrap_add(l68, 1)) {
			fRec51[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			iVec25[l69] = 0;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			iRec52[l70] = 0;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fVec26[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec53[l72] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec55[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec56[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fRec57[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec58[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			iVec28[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			iRec59[l80] = 0;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec61[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			iRec62[l82] = 0;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fVec29[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec63[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 3; l85 = faust_wrap_add(l85, 1)) {
			fVec30[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			fRec60[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec64[l87] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			iRec72[l93] = 0;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			iRec75[l94] = 0;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fRec74[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec76[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec73[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec77[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = faust_wrap_add(l99, 1)) {
			fVec31[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = faust_wrap_add(l100, 1)) {
			fRec78[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = faust_wrap_add(l101, 1)) {
			fVec32[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = faust_wrap_add(l102, 1)) {
			fRec66[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = faust_wrap_add(l103, 1)) {
			fRec65[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 3; l104 = faust_wrap_add(l104, 1)) {
			fRec79[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = faust_wrap_add(l105, 1)) {
			fRec81[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = faust_wrap_add(l106, 1)) {
			iVec33[l106] = 0;
		}
		for (int l107 = 0; l107 < 2; l107 = faust_wrap_add(l107, 1)) {
			iRec80[l107] = 0;
		}
		for (int l108 = 0; l108 < 4096; l108 = faust_wrap_add(l108, 1)) {
			fRec22[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 4096; l109 = faust_wrap_add(l109, 1)) {
			fVec34[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = faust_wrap_add(l110, 1)) {
			fRec23[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = faust_wrap_add(l111, 1)) {
			fRec82[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 1024; l112 = faust_wrap_add(l112, 1)) {
			fVec35[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = faust_wrap_add(l113, 1)) {
			fVec36[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = faust_wrap_add(l114, 1)) {
			fRec5[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = faust_wrap_add(l115, 1)) {
			fRec4[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = faust_wrap_add(l116, 1)) {
			fRec3[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 3; l117 = faust_wrap_add(l117, 1)) {
			fRec2[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = faust_wrap_add(l118, 1)) {
			fVec37[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = faust_wrap_add(l119, 1)) {
			fRec1[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = faust_wrap_add(l120, 1)) {
			fRec0[l120] = 0.0f;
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
	
	virtual DSP_Guitar* clone() {
		return new DSP_Guitar(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("CHONK guitar string prototype");
		ui_interface->addNumEntry("Aftertouch", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Frets", &fButton3);
		ui_interface->addButton("Articulation_Glide", &fButton2);
		ui_interface->addButton("Articulation_Legato", &fButton1);
		ui_interface->addNumEntry("Articulation_Mute", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("Articulation_Ring", &fButton4);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Dead", &fEntry16, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider3, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider8, "unit", "%");
		ui_interface->addHorizontalSlider("Noise", &fHslider8, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider5, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider5, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Rnd_0", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_1", &fEntry18, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_2", &fEntry21, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_3", &fEntry20, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_4", &fEntry13, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_5", &fEntry19, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_6", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_7", &fEntry17, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("String_Open", &fEntry1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton0);
		ui_interface->declare(&fHslider10, "220", "");
		ui_interface->declare(&fHslider10, "export", "Sustain");
		ui_interface->declare(&fHslider10, "group", "Bass");
		ui_interface->declare(&fHslider10, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider10, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "230", "");
		ui_interface->declare(&fHslider2, "export", "String Brightness");
		ui_interface->declare(&fHslider2, "group", "Bass");
		ui_interface->declare(&fHslider2, "unit", "%");
		ui_interface->addHorizontalSlider("Brightness", &fHslider2, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider12, "240", "");
		ui_interface->declare(&fHslider12, "export", "Strike Hardness");
		ui_interface->declare(&fHslider12, "group", "Bass");
		ui_interface->declare(&fHslider12, "unit", "%");
		ui_interface->addHorizontalSlider("StrikeHardness", &fHslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider13, "250", "");
		ui_interface->declare(&fHslider13, "export", "Thump");
		ui_interface->declare(&fHslider13, "group", "Bass");
		ui_interface->declare(&fHslider13, "unit", "%");
		ui_interface->addHorizontalSlider("Bass_Thump", &fHslider13, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "260", "");
		ui_interface->declare(&fHslider0, "export", "Tone Knob");
		ui_interface->declare(&fHslider0, "group", "Bass");
		ui_interface->declare(&fHslider0, "unit", "%");
		ui_interface->addHorizontalSlider("Tone_Knob", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider9, "270", "");
		ui_interface->declare(&fHslider9, "export", "Ring");
		ui_interface->declare(&fHslider9, "group", "Bass");
		ui_interface->declare(&fHslider9, "unit", "%");
		ui_interface->addHorizontalSlider("Ring", &fHslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "280", "");
		ui_interface->declare(&fHslider4, "export", "Glide Time");
		ui_interface->declare(&fHslider4, "group", "Bass");
		ui_interface->declare(&fHslider4, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider4, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider11, "290", "");
		ui_interface->declare(&fHslider11, "export", "Pick Depth");
		ui_interface->declare(&fHslider11, "group", "Bass");
		ui_interface->declare(&fHslider11, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Depth", &fHslider11, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider7, "310", "");
		ui_interface->declare(&fHslider7, "export", "Fine Tune");
		ui_interface->declare(&fHslider7, "group", "MIDI");
		ui_interface->declare(&fHslider7, "unit", "c");
		ui_interface->addHorizontalSlider("Fine_Tune", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "320", "");
		ui_interface->declare(&fHslider6, "export", "Aftertouch Range");
		ui_interface->declare(&fHslider6, "group", "MIDI");
		ui_interface->declare(&fHslider6, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_Afterouch_range", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "330", "");
		ui_interface->declare(&fHslider1, "export", "PitchWheel Range");
		ui_interface->declare(&fHslider1, "group", "MIDI");
		ui_interface->declare(&fHslider1, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_PitchWheel_range", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gain", &fEntry14, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("gate", &fButton5);
		ui_interface->addNumEntry("key", &fEntry2, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(128.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 1.0f / std::tan(fConst3 * std::pow(2.0f, 0.083333336f * (0.44213977f * static_cast<float>(fHslider0) + 8.038217f)));
		float fSlow1 = 1.0f / (fSlow0 + 1.0f);
		float fSlow2 = 1.0f - fSlow0;
		float fSlow3 = static_cast<float>(fEntry0);
		int iSlow4 = fSlow3 >= 6.0f;
		int iSlow5 = fSlow3 >= 3.0f;
		int iSlow6 = fSlow3 >= 2.0f;
		int iSlow7 = fSlow3 >= 1.0f;
		int iSlow8 = fSlow3 >= 5.0f;
		int iSlow9 = fSlow3 >= 4.0f;
		int iSlow10 = fSlow3 >= 9.0f;
		int iSlow11 = fSlow3 >= 8.0f;
		int iSlow12 = fSlow3 >= 7.0f;
		int iSlow13 = fSlow3 >= 1e+01f;
		float fSlow14 = 1.0f / ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 1.8f : 1.6f) : ((iSlow11) ? 1.8f : ((iSlow12) ? 1.5f : 1.4f))) : ((iSlow5) ? ((iSlow8) ? 1.5f : ((iSlow9) ? 2.2f : 1.6f)) : ((iSlow6) ? 2.2f : ((iSlow7) ? 1.6f : 2.2f))));
		float fSlow15 = std::tan(fConst4 * static_cast<float>(((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 2600 : 3400) : ((iSlow11) ? 2700 : ((iSlow12) ? 2200 : 3000))) : ((iSlow5) ? ((iSlow8) ? 2300 : ((iSlow9) ? 3200 : 4500)) : ((iSlow6) ? 3300 : ((iSlow7) ? 4500 : 3300))))));
		float fSlow16 = 1.0f / fSlow15;
		float fSlow17 = 1.0f / ((fSlow14 + fSlow16) / fSlow15 + 1.0f);
		float fSlow18 = ((iSlow12) ? 0.75f : 0.375f);
		float fSlow19 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 1.25f : 0.625f) : ((iSlow11) ? 1.25f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 1.0f : 0.5f)) : ((iSlow6) ? 1.0f : ((iSlow7) ? 0.5f : 1.0f))));
		float fSlow20 = static_cast<float>(fEntry1);
		float fSlow21 = std::pow(2.0f, 0.083333336f * (fSlow20 + -69.0f));
		float fSlow22 = static_cast<float>(fEntry2);
		float fSlow23 = static_cast<float>(fEntry3) * static_cast<float>(fHslider1);
		float fSlow24 = std::min<float>(88.0f, std::max<float>(38.0f, fSlow22 + fSlow23));
		float fSlow25 = std::pow(2.0f, 0.083333336f * (fSlow24 + -69.0f));
		float fSlow26 = fConst27 / fSlow25;
		float fSlow27 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.236f : 0.062f) : ((iSlow11) ? 0.062f : ((iSlow12) ? 0.221f : 0.046f))) : ((iSlow5) ? ((iSlow8) ? 0.046f : ((iSlow9) ? 0.25f : 0.151f)) : ((iSlow6) ? 0.151f : 0.063f - 0.02f * (std::min<float>(1.0f, std::max<float>(0.0f, 0.041666668f * (fSlow20 + -4e+01f))) + -0.5f)))) / fSlow21), fSlow26);
		float fSlow28 = std::floor(fSlow27);
		float fSlow29 = fSlow28 + (1.0f - fSlow27);
		float fSlow30 = static_cast<float>(fEntry4);
		float fSlow31 = 1.0f - 2.0f * fSlow30;
		float fSlow32 = static_cast<float>(fButton0);
		float fSlow33 = fSlow26 + -4.5f;
		float fSlow34 = std::min<float>(1.0f, std::pow(0.13636364f / fSlow25, 1.25f));
		float fSlow35 = 5.0f * fSlow34;
		int iSlow36 = (fSlow22 - fSlow20) > 0.5f;
		float fSlow37 = static_cast<float>(iSlow36);
		int iSlow38 = fSlow20 < 53.0f;
		float fSlow39 = static_cast<float>(fEntry5);
		float fSlow40 = static_cast<float>(fHslider3);
		float fSlow41 = std::min<float>(1.0f, std::max<float>(0.0f, fSlow39 * (0.003f * static_cast<float>(fEntry6) * fSlow40 + 1.0f)));
		float fSlow42 = 0.02f * fSlow37 + (0.1f - 0.0006f * static_cast<float>(fHslider2)) * ((iSlow38) ? 1.3f : 0.75f) + 0.15f * fSlow41;
		float fSlow43 = static_cast<float>(fButton1);
		float fSlow44 = static_cast<float>(fButton2);
		int iSlow45 = std::max<float>(fSlow43, fSlow44) > 0.5f;
		float fSlow46 = 0.001f * static_cast<float>(fHslider4);
		float fSlow47 = ((iSlow45) ? fConst32 / std::max<float>(0.0002f, fSlow46) : 128.0f);
		float fSlow48 = static_cast<float>(fEntry7) - static_cast<float>(fEntry8);
		float fSlow49 = 48.0f * fSlow48 * static_cast<float>(((48.0f * fSlow48) != 0.0f) > 0);
		float fSlow50 = static_cast<float>(fEntry9);
		float fSlow51 = std::max<float>(1.5f, fConst27 * ((0.0023f * static_cast<float>(fHslider5) + 0.07f) * (0.003f * fSlow40 * static_cast<float>(fEntry10) + 1.0f) / fSlow21));
		float fSlow52 = ((fSlow20 < 43.0f) ? 8e-05f : ((fSlow20 < 48.0f) ? 7e-05f : ((iSlow38) ? 6e-05f : ((fSlow20 < 57.0f) ? 0.00015f : ((fSlow20 < 62.0f) ? 8e-05f : 5e-05f))))) * DSP_Guitar_faustpower2_f(fSlow25) * DSP_Guitar_faustpower3_f(fConst26 / fSlow25);
		float fSlow53 = DSP_Guitar_faustpower2_f(fSlow21);
		float fSlow54 = std::pow(1.0f / (0.012665148f * (fSlow52 / fSlow53) + 1.0f), 0.33333334f);
		float fSlow55 = 1.0f - fSlow54;
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9f, 1.0f - (fSlow54 + (fSlow55 * (2.0f - fSlow54) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow54) / fSlow53)) / (2.0f * fSlow55 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow54) / fSlow53) + 1.0f))));
		float fSlow57 = 1.0f - fSlow56;
		float fSlow58 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow56 - (fSlow56 * (fSlow56 + 1.0f) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow57) / fSlow53)) / (2.0f * fSlow56 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow57) / fSlow53) + 1.0f)));
		float fSlow59 = 1.0f - fSlow58;
		float fSlow60 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow58 - (fSlow58 * (fSlow58 + 1.0f) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow59) / fSlow53)) / (2.0f * fSlow58 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow59) / fSlow53) + 1.0f)));
		float fSlow61 = 1.0f - fSlow60;
		float fSlow62 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow60 - (fSlow60 * (fSlow60 + 1.0f) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow61) / fSlow53)) / (2.0f * fSlow60 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow61) / fSlow53) + 1.0f)));
		float fSlow63 = 1.0f - fSlow62;
		float fSlow64 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow62 - (fSlow62 * (fSlow62 + 1.0f) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow63) / fSlow53)) / (2.0f * fSlow62 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow63) / fSlow53) + 1.0f)));
		float fSlow65 = 1.0f - fSlow64;
		float fSlow66 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow64 - (fSlow64 * (fSlow64 + 1.0f) - 0.012665148f * (fSlow52 * DSP_Guitar_faustpower3_f(fSlow65) / fSlow53)) / (2.0f * fSlow64 + 0.037995443f * (fSlow52 * DSP_Guitar_faustpower2_f(fSlow65) / fSlow53) + 1.0f)));
		float fSlow67 = static_cast<float>(fSlow46 >= 0.002f);
		float fSlow68 = 0.32f * (0.01f * fSlow40 + 0.5f) * fSlow67;
		int iSlow69 = fSlow46 < 0.002f;
		int iSlow70 = faust_wrap_mul(iSlow45, faust_wrap_sub(1, iSlow69));
		float fSlow71 = ((iSlow70) ? 0.002f : 0.00015f);
		int iSlow72 = std::fabs(fSlow71) < 1.1920929e-07f;
		float fSlow73 = ((iSlow72) ? 0.0f : std::exp(-(fConst32 / ((iSlow72) ? 1.0f : fSlow71))));
		float fSlow74 = static_cast<float>(fEntry11) * static_cast<float>(fHslider6);
		float fSlow75 = static_cast<float>(fButton3);
		float fSlow76 = fSlow23 + static_cast<float>(fEntry12);
		float fSlow77 = 0.0003f * static_cast<float>(fEntry13);
		float fSlow78 = static_cast<float>(fEntry14);
		float fSlow79 = 0.002f * DSP_Guitar_faustpower2_f(fSlow78);
		int iSlow80 = (fSlow22 >= 38.0f) * (fSlow22 <= 88.0f);
		float fSlow81 = 0.01f * static_cast<float>(fHslider7);
		float fSlow82 = static_cast<float>(fHslider8);
		float fSlow83 = 0.012f * fSlow82 * static_cast<float>(iSlow38) * std::max<float>(0.0f, fSlow78 + -0.7f);
		float fSlow84 = 0.0005590909f * (fSlow40 / fSlow25);
		float fSlow85 = 0.01f * static_cast<float>(fHslider10);
		float fSlow86 = std::pow(1e+01f, -(5.6818182e-05f * (((fSlow85 + static_cast<float>(fEntry15) * (-1.0f - fSlow85)) * (((iSlow38) ? 1.15f : 0.9f) * (0.04f * (fSlow24 + -38.0f) + 6.0f) * (0.3f * fSlow37 + 1.0f) + -6e+01f) + 6e+01f) / fSlow25)));
		float fSlow87 = DSP_Guitar_faustpower2_f(fSlow41);
		float fSlow88 = 1.5e+03f * static_cast<float>(fEntry16);
		float fSlow89 = std::pow(1e+01f, -(5.6818182e-05f * ((9e+02f * fSlow87 + fSlow88) / fSlow25)));
		float fSlow90 = std::exp(-(std::exp(std::max<float>(0.01f * static_cast<float>(fHslider9), static_cast<float>(fButton4)) * (std::log(std::max<float>(1e-06f, -(std::log(fSlow86 * fSlow89)))) + 0.36651292f) + -0.36651292f)));
		float fSlow91 = static_cast<float>(fButton5);
		float fSlow92 = static_cast<float>(fSlow39 > 0.0f) * (std::pow(1e+01f, -(5.6818182e-05f * ((fSlow88 + 225.0f * fSlow87) / fSlow25))) - fSlow89);
		int iSlow93 = fSlow91 > 0.5f;
		float fSlow94 = static_cast<float>(iSlow93) * fSlow86;
		float fSlow95 = 0.005f * fSlow40;
		float fSlow96 = 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.004f, 0.0011363636f / fSlow25));
		float fSlow97 = 1.2f * fSlow67;
		int iSlow98 = faust_wrap_mul(iSlow69, iSlow93);
		float fSlow99 = 0.8f * fSlow78;
		float fSlow100 = fSlow99 + 0.3f;
		float fSlow101 = 0.012f * fSlow82 + 0.4f;
		float fSlow102 = 0.006f * fSlow101;
		float fSlow103 = fSlow78 + 1.0f;
		float fSlow104 = fSlow40 * static_cast<float>(fEntry17);
		float fSlow105 = 0.05f * fSlow103 * (0.003f * fSlow104 + 1.0f);
		float fSlow106 = fSlow99 + 0.2f;
		float fSlow107 = 0.3f * fSlow106 + 0.1f;
		float fSlow108 = 1.0f / std::tan(fConst55 * fSlow25);
		float fSlow109 = 1.0f / (fSlow108 + 1.0f);
		float fSlow110 = 1.0f - fSlow108;
		float fSlow111 = 0.0004f * fSlow82;
		float fSlow112 = 1.0f / std::tan(fConst35 * fSlow25);
		float fSlow113 = 1.0f / (fSlow112 + 1.0f);
		float fSlow114 = 1.0f - fSlow112;
		int iSlow115 = faust_wrap_mul(iSlow36, fSlow91 < 0.5f);
		float fSlow116 = fConst64 * (0.01f * fSlow82 + 0.5f) * (0.004f * fSlow104 + 1.0f);
		float fSlow117 = std::pow(1e+01f, -(0.0075f * std::min<float>(2e+01f, std::max<float>(0.0f, fSlow24 + -6e+01f))));
		float fSlow118 = fSlow31 * fSlow117;
		float fSlow119 = static_cast<float>(fHslider11) * fSlow30;
		float fSlow120 = fSlow106 * std::pow(1e+01f, 0.001f * fSlow40 * static_cast<float>(fEntry18)) * (1.0f - 0.0018f * fSlow119);
		float fSlow121 = static_cast<float>(fHslider12) * std::pow(fSlow78, 1.5f);
		float fSlow122 = (0.9f - 0.0065f * fSlow121) * (0.004f * fSlow40 * static_cast<float>(fEntry19) + 1.0f);
		float fSlow123 = 0.9f * (std::pow(0.18727273f / fSlow25, 0.85f) / fSlow122);
		float fSlow124 = 1.0f / std::tan(fConst3 * fSlow25);
		float fSlow125 = 1.0f / (fSlow124 + 1.0f);
		float fSlow126 = 1.0f - fSlow124;
		float fSlow127 = std::max<float>(1.0f, fConst46 * fSlow122);
		float fSlow128 = 1.0f / fSlow127;
		float fSlow129 = 1.0f / std::max<float>(1.0f, fConst40 * fSlow122);
		float fSlow130 = 1.0f / std::tan(fConst4 * (1.0f - 0.6f * fSlow39) * (26.0f * fSlow119 + 6e+03f) * (0.0035f * fSlow40 * static_cast<float>(fEntry20) + 1.0f));
		float fSlow131 = 1.0f / (fSlow130 + 1.0f);
		float fSlow132 = 1.0f - fSlow130;
		float fSlow133 = 1.0f / std::tan(fConst4 * (3.0f * fSlow119 + 5e+02f));
		float fSlow134 = 1.0f / (fSlow133 + 1.0f);
		float fSlow135 = 1.0f - fSlow133;
		float fSlow136 = 0.004f * fSlow121 * std::pow(1e+01f, 0.002f * fSlow40 * static_cast<float>(fEntry21));
		float fSlow137 = 5e-05f * DSP_Guitar_faustpower2_f(fSlow40) * std::min<float>(1.0f, 0.75f / fSlow25);
		float fSlow138 = std::sqrt(1.0f - fSlow137);
		int iSlow139 = faust_wrap_mul(61, static_cast<int>(fSlow20));
		float fSlow140 = std::sqrt(fSlow137);
		float fSlow141 = 1.0f / std::max<float>(1.0f, fConst40 * (0.06f * fSlow121 + 2.0f) * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow119));
		float fSlow142 = 0.012f * ((iSlow38) ? 1.0f : 0.35f) * fSlow67 * fSlow101;
		float fSlow143 = 0.0004f * (0.005f * fSlow104 + 1.0f);
		float fSlow144 = 0.5f * fSlow120 * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fSlow78));
		float fSlow145 = 0.03f * static_cast<float>(fHslider13);
		float fSlow146 = 1.5f - fSlow145;
		int iSlow147 = static_cast<int>(fSlow27);
		int iSlow148 = std::min<int>(513, std::max<int>(0, iSlow147));
		float fSlow149 = fSlow27 - fSlow28;
		int iSlow150 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow147, 1)));
		float fSlow151 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow152 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow21), fSlow26);
		float fSlow153 = std::floor(fSlow152);
		float fSlow154 = fSlow153 + (1.0f - fSlow152);
		int iSlow155 = static_cast<int>(fSlow152);
		int iSlow156 = std::min<int>(513, std::max<int>(0, iSlow155));
		float fSlow157 = fSlow152 - fSlow153;
		int iSlow158 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow155, 1)));
		float fSlow159 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow160 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow161 = std::floor(fSlow160);
		float fSlow162 = fSlow161 + (1.0f - fSlow160);
		int iSlow163 = static_cast<int>(fSlow160);
		int iSlow164 = std::min<int>(513, std::max<int>(0, iSlow163));
		float fSlow165 = fSlow160 - fSlow161;
		int iSlow166 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow163, 1)));
		float fSlow167 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow168 = std::floor(fSlow167);
		float fSlow169 = fSlow168 + (1.0f - fSlow167);
		int iSlow170 = static_cast<int>(fSlow167);
		int iSlow171 = std::min<int>(513, std::max<int>(0, iSlow170));
		float fSlow172 = fSlow167 - fSlow168;
		int iSlow173 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow170, 1)));
		float fSlow174 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow175 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec1[0] = fSlow22;
			fVec2[0] = fSlow32;
			float fTemp1 = static_cast<float>(fSlow32 <= fVec2[1]);
			float fTemp2 = 1.0f - fConst31 * fTemp1;
			fRec27[0] = fSlow43 * fTemp2 + fConst31 * fTemp1 * fRec27[1];
			fRec28[0] = fSlow44 * fTemp2 + fConst31 * fTemp1 * fRec28[1];
			float fTemp3 = 0.012f * std::max<float>(fRec27[0], fRec28[0]);
			int iTemp4 = std::fabs(fTemp3) < 1.1920929e-07f;
			float fTemp5 = fTemp1 * ((iTemp4) ? 0.0f : std::exp(-(fConst32 / ((iTemp4) ? 1.0f : fTemp3))));
			fRec29[0] = fRec29[1] + std::max<float>(-fSlow47, std::min<float>(fSlow47, fSlow22 - fRec29[1]));
			fRec26[0] = (1.0f - fTemp5) * fRec29[0] + fTemp5 * fRec26[1];
			fVec3[0] = fSlow50;
			float fTemp6 = ((fSlow50 > fVec3[1]) ? fSlow50 : 0.0f);
			fVec4[0] = fTemp6;
			int iTemp7 = fTemp6 > fVec4[1];
			fRec30[0] = fSlow49 + fRec30[1] * static_cast<float>(iTemp7 == 0);
			float fTemp8 = fConst32 * fRec30[0];
			float fTemp9 = fRec26[0] + fTemp8;
			fVec5[0] = fTemp9;
			fRec25[0] = fConst30 * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp9 - fVec5[1])) + fConst29 * fRec25[1];
			float fTemp10 = std::min<float>(1.0f, 0.025f * fRec25[0]);
			float fTemp11 = fSlow42 + 0.06f * fTemp10;
			float fTemp12 = fSlow35 * fTemp11;
			fRec24[0] = (1.0f - fConst28 * fTemp1) * std::min<float>(0.5f * (fSlow33 - fTemp12), fSlow51) + fConst28 * fTemp1 * fRec24[1];
			float fTemp13 = -1.499995f + fRec24[0];
			float fTemp14 = std::floor(fTemp13);
			float fTemp15 = -4.0f - fTemp14 + fRec24[0];
			float fTemp16 = -3.0f - fTemp14 + fRec24[0];
			float fTemp17 = -2.0f - fTemp14 + fRec24[0];
			int iTemp18 = static_cast<int>(fTemp13);
			int iTemp19 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, iTemp18)))));
			float fTemp20 = -1.0f - fTemp14 + fRec24[0];
			float fTemp21 = fRec24[0] - fTemp14;
			int iTemp22 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp18))))));
			float fTemp23 = fTemp21 * fTemp20;
			int iTemp24 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp18))))));
			float fTemp25 = fTemp23 * fTemp17;
			int iTemp26 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp18))))));
			float fTemp27 = fTemp25 * fTemp16;
			int iTemp28 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp18))))));
			fRec6[0] = fTemp15 * (fTemp16 * (fTemp17 * (0.041666668f * fRec22[(faust_wrap_sub(IOTA0, iTemp19)) & 4095] * fTemp20 - 0.16666667f * fTemp21 * fRec22[(faust_wrap_sub(IOTA0, iTemp22)) & 4095]) + 0.25f * fTemp23 * fRec22[(faust_wrap_sub(IOTA0, iTemp24)) & 4095]) - 0.16666667f * fTemp25 * fRec22[(faust_wrap_sub(IOTA0, iTemp26)) & 4095]) + 0.041666668f * fTemp27 * fRec22[(faust_wrap_sub(IOTA0, iTemp28)) & 4095];
			fRec31[0] = fSlow66 * (1.0f - fConst34 * fTemp1) + fConst34 * fTemp1 * fRec31[1];
			iRec33[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec33[1]));
			float fTemp29 = static_cast<float>(iRec33[0]);
			fVec6[0] = fTemp29;
			fRec32[0] = fConst37 * (4.656613e-10f * (fTemp29 + fVec6[1]) - fConst38 * fRec32[1]);
			fRec35[0] = fSlow74 * fTemp2 + fConst31 * fTemp1 * fRec35[1];
			float fTemp30 = fTemp8 + ((iSlow69) ? fSlow22 : fRec26[0]);
			fRec36[0] = fSlow75 * fTemp2 + fConst31 * fTemp1 * fRec36[1];
			float fTemp31 = std::floor(fTemp30);
			float fTemp32 = fTemp30 - fTemp31;
			float fTemp33 = 1.0f - fConst39 * fTemp1;
			fRec37[0] = fSlow76 * fTemp33 + fConst39 * fTemp1 * fRec37[1];
			fRec34[0] = (1.0f - fSlow73 * fTemp1) * std::min<float>(88.0f, std::max<float>(38.0f, fRec35[0] + fTemp30 + fRec36[0] * (fTemp31 + ((fTemp32 < 0.4125f) ? 0.0f : ((fTemp32 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp31 + fTemp30) : 1.0f)) - fTemp30) + fRec37[0])) + fSlow73 * fTemp1 * fRec34[1];
			int iTemp34 = ((iSlow80) ? iTemp7 : 0);
			iVec7[0] = iTemp34;
			int iTemp35 = iTemp34 > iVec7[1];
			iVec8[0] = iTemp35;
			iRec38[0] = faust_wrap_add(iTemp35, faust_wrap_mul(faust_wrap_add(iRec38[1], iRec38[1] > 0), iTemp34 <= iVec7[1]));
			float fTemp36 = static_cast<float>(iRec38[0]);
			fRec39[0] = fSlow81 * fTemp33 + fConst39 * fTemp1 * fRec39[1];
			float fTemp37 = std::pow(2.0f, 0.083333336f * (-69.0f + fSlow68 * fRec32[0] * std::min<float>(1.0f, 0.05f * fRec25[0]) + fRec34[0] + fSlow40 * (fSlow77 + fSlow79 * std::max<float>(0.0f, std::min<float>(fConst42 * fTemp36, 1.0f + fConst43 * (fConst41 - fTemp36)))))) * std::pow(2.0f, 0.083333336f * fRec39[0]);
			float fTemp38 = fTemp12 + fRec24[0] + 2.0f * ((1.0f - DSP_Guitar_faustpower2_f(fRec31[0])) / (1.0f + fRec31[0] * (fRec31[0] - 2.0f * std::cos(fConst35 * fTemp37))));
			float fTemp39 = fConst27 / fTemp37;
			float fTemp40 = -5.999995f - fTemp38 + fTemp39;
			float fTemp41 = fTemp38 + std::floor(fTemp40);
			float fTemp42 = -8.5f - fTemp41 + fTemp39;
			float fTemp43 = -7.5f - fTemp41 + fTemp39;
			float fTemp44 = -6.5f - fTemp41 + fTemp39;
			int iTemp45 = static_cast<int>(fTemp40);
			int iTemp46 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, iTemp45)))));
			float fTemp47 = -5.5f - fTemp41 + fTemp39;
			float fTemp48 = -4.5f - fTemp41 + fTemp39;
			int iTemp49 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp45))))));
			float fTemp50 = fTemp48 * fTemp47;
			int iTemp51 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp45))))));
			float fTemp52 = fTemp50 * fTemp44;
			int iTemp53 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp45))))));
			float fTemp54 = fTemp52 * fTemp43;
			int iTemp55 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst33, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp45))))));
			fRec7[0] = fTemp42 * (fTemp43 * (fTemp44 * (0.041666668f * fRec14[(faust_wrap_sub(IOTA0, iTemp46)) & 4095] * fTemp47 - 0.16666667f * fTemp48 * fRec14[(faust_wrap_sub(IOTA0, iTemp49)) & 4095]) + 0.25f * fTemp50 * fRec14[(faust_wrap_sub(IOTA0, iTemp51)) & 4095]) - 0.16666667f * fTemp52 * fRec14[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.041666668f * fTemp54 * fRec14[(faust_wrap_sub(IOTA0, iTemp55)) & 4095];
			fRec8[0] = fRec6[1];
			float fTemp56 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec8[1] - fSlow83 * (fRec8[1] - std::max<float>(-0.35f, std::min<float>(0.35f, fRec8[1])))));
			fVec9[0] = fSlow91;
			fRec41[0] = fSlow91 * fTemp2 + fConst31 * fTemp1 * fRec41[1];
			float fTemp57 = fSlow89 + fSlow92 * std::max<float>(0.0f, std::min<float>(fTemp36, 1.0f + fConst44 * (1.0f - fTemp36)));
			float fTemp58 = fRec41[0] * (fSlow86 * fTemp57 - fSlow90);
			float fTemp59 = fSlow90 + fTemp58;
			fVec10[0] = fTemp59;
			float fTemp60 = ((fTemp59 != fVec10[1]) ? fConst45 : -1.0f + fRec42[1]);
			fRec42[0] = fTemp60;
			fRec40[0] = ((fTemp60 > 0.0f) ? fRec40[1] + (fSlow90 - fRec40[1] + fTemp58) / fTemp60 : fTemp59);
			float fTemp61 = std::max<float>(fRec40[0], fSlow94 * fTemp57);
			float fTemp62 = 1.0f - fSlow95 * std::max<float>(0.0f, std::min<float>(fConst48 * fTemp36, 1.0f + fSlow96 * (fConst47 - fTemp36)));
			float fTemp63 = fRec37[0] + fRec35[0];
			fVec11[0] = fTemp63;
			fRec43[0] = fConst30 * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp63 - fVec11[1])) + fConst29 * fRec43[1];
			float fTemp64 = 1.0f - 0.00013079545f * (std::min<float>(4e+02f, fSlow97 * fRec25[0] + 0.3f * fRec43[0]) / fTemp37);
			float fTemp65 = fTemp56 * (1.0f - fSlow84 * DSP_Guitar_faustpower2_f(fTemp56)) * fTemp61 * fTemp62 * fTemp64;
			fVec12[0] = fTemp65;
			float fTemp66 = std::min<float>(0.0f, std::max<float>(-1.0f, -(fSlow34 * fTemp11)));
			float fTemp67 = std::tan(fConst13 * std::pow(3.25f, -fTemp66));
			float fTemp68 = fConst49 * fTemp67;
			float fTemp69 = fConst12 + fTemp68;
			float fTemp70 = fTemp68 - fConst12;
			fRec9[0] = -(fConst22 * (fTemp65 * fTemp69 + fVec12[1] * fTemp70 + fConst23 * fRec9[1]));
			float fTemp71 = fTemp61 * fTemp62 * fTemp64;
			float fTemp72 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec23[1]));
			float fTemp73 = 1.0f - fSlow84 * DSP_Guitar_faustpower2_f(fTemp72);
			fVec13[0] = fTemp71 * fTemp72 * fTemp73;
			fRec10[0] = -(fConst22 * (fTemp71 * fTemp69 * fTemp72 * fTemp73 + fTemp70 * fVec13[1] + fConst23 * fRec10[1]));
			float fTemp74 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fTemp66));
			float fTemp75 = fConst49 * fTemp74;
			float fTemp76 = fConst12 + fTemp75;
			fVec14[0] = fRec10[0] / fTemp67;
			float fTemp77 = fTemp75 - fConst12;
			fRec11[0] = -(fConst16 * (fConst17 * fRec11[1] - fConst14 * (fRec10[0] * fTemp76 / fTemp67 + fVec14[1] * fTemp77)));
			fVec15[0] = fRec9[0] / fTemp67;
			fRec12[0] = -(fConst16 * (fConst17 * fRec12[1] - fConst14 * (fTemp76 * fRec9[0] / fTemp67 + fTemp77 * fVec15[1])));
			fVec16[0] = fRec12[0] / fTemp74;
			fRec13[0] = fRec31[0] * fRec13[1] - fConst9 * (fRec31[0] * fRec12[0] / fTemp74 - fVec16[1]);
			fRec14[IOTA0 & 4095] = fConst9 * (fRec11[0] / fTemp74);
			fRec15[0] = fRec13[1] + fRec31[0] * (fRec15[1] - fRec13[0]);
			fRec16[0] = fRec15[1] + fRec31[0] * (fRec16[1] - fRec15[0]);
			fRec17[0] = fRec16[1] + fRec31[0] * (fRec17[1] - fRec16[0]);
			fRec18[IOTA0 & 4095] = fRec17[0];
			fVec17[0] = fTemp15 * (fTemp16 * (fTemp17 * (0.041666668f * fTemp20 * fRec18[(faust_wrap_sub(IOTA0, iTemp19)) & 4095] - 0.16666667f * fTemp21 * fRec18[(faust_wrap_sub(IOTA0, iTemp22)) & 4095]) + 0.25f * fTemp23 * fRec18[(faust_wrap_sub(IOTA0, iTemp24)) & 4095]) - 0.16666667f * fTemp25 * fRec18[(faust_wrap_sub(IOTA0, iTemp26)) & 4095]) + 0.041666668f * fTemp27 * fRec18[(faust_wrap_sub(IOTA0, iTemp28)) & 4095];
			float fTemp78 = fRec7[1] + fVec17[1];
			float fTemp79 = std::fabs(fTemp78);
			fRec19[0] = std::max<float>(fTemp79, fConst39 * fRec19[1] + fConst50 * fTemp79);
			int iTemp80 = fSlow22 != fVec1[1];
			int iTemp81 = fRec27[0] > 0.5f;
			int iTemp82 = faust_wrap_sub(1, iTemp34);
			int iTemp83 = faust_wrap_mul(iSlow98, faust_wrap_mul(faust_wrap_mul(iTemp80, iTemp81), iTemp82));
			iVec18[0] = iTemp83;
			int iTemp84 = faust_wrap_add(-1, faust_wrap_mul(2, fTemp78 >= 0.0f));
			iRec20[0] = ((iTemp83) ? iTemp84 : iRec20[1]);
			float fTemp85 = 3.0f * fRec19[0];
			fRec21[0] = ((iTemp34) ? std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow100 - fTemp85))) : fRec21[1]);
			float fTemp86 = std::floor(0.5f + fRec29[0]);
			fVec19[0] = fTemp86;
			int iTemp87 = faust_wrap_mul(iSlow70, fTemp86 != fVec19[1]);
			iVec20[0] = iTemp87;
			iRec44[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec44[1], iRec44[1] > 0), iTemp87 <= iVec20[1]), iTemp87 > iVec20[1]);
			float fTemp88 = static_cast<float>(iRec44[0]);
			float fTemp89 = 4.656613e-10f * fTemp29;
			fRec45[0] = ((iTemp87) ? fTemp89 : fRec45[1]);
			float fTemp90 = std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow107 - fTemp85)));
			int iTemp91 = faust_wrap_mul(iSlow98, faust_wrap_mul(faust_wrap_mul(faust_wrap_mul(iTemp80, fSlow22 < fVec1[1]), iTemp81), iTemp82));
			iVec21[0] = iTemp91;
			iRec47[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec47[1], iRec47[1] > 0), iTemp91 <= iVec21[1]), iTemp91 > iVec21[1]);
			float fTemp92 = static_cast<float>(iRec47[0]);
			float fTemp93 = std::max<float>(0.0f, std::min<float>(fConst57 * fTemp92, 1.0f + fConst58 * (fConst56 - fTemp92)));
			fVec22[0] = fTemp93;
			fRec46[0] = -(fSlow109 * (fSlow110 * fRec46[1] - (fTemp93 + fVec22[1])));
			int iTemp94 = faust_wrap_mul(iSlow115, fVec9[1] >= 0.5f);
			iVec23[0] = iTemp94;
			iRec49[0] = (iTemp94 > iVec23[1]) + faust_wrap_mul(faust_wrap_add(iRec49[1], iRec49[1] > 0), iTemp94 <= iVec23[1]);
			float fTemp95 = static_cast<float>(iRec49[0]);
			float fTemp96 = std::max<float>(0.0f, std::min<float>(fConst48 * fTemp95, 1.0f + fConst59 * (fConst47 - fTemp95)));
			fVec24[0] = fTemp96;
			fRec48[0] = -(fSlow113 * (fSlow114 * fRec48[1] - (fTemp96 + fVec24[1])));
			float fTemp97 = static_cast<float>(iTemp84) * (fSlow102 * std::max<float>(0.0f, std::min<float>(fConst53 * fTemp88, 1.0f + fConst54 * (fConst52 - fTemp88))) * (1.0f + 0.6f * fRec45[0]) + fSlow105 * fTemp90 * fRec46[0] + fSlow111 * fRec48[0]);
			iRec50[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec50[1], iRec50[1] > 0), iTemp83 <= iVec18[1]), iTemp83 > iVec18[1]);
			float fTemp98 = static_cast<float>(iRec50[0]);
			fRec51[0] = fTemp89 - fConst65 * (fConst66 * fRec51[2] + fConst67 * fRec51[1]);
			int iTemp99 = faust_wrap_mul(iSlow98, faust_wrap_mul(faust_wrap_mul(faust_wrap_mul(iTemp80, fSlow22 > fVec1[1]), iTemp81), iTemp82));
			iVec25[0] = iTemp99;
			iRec52[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec52[1], iRec52[1] > 0), iTemp99 <= iVec25[1]), iTemp99 > iVec25[1]);
			float fTemp100 = static_cast<float>(iRec52[0]);
			float fTemp101 = fSlow103 * (0.02f * std::max<float>(0.0f, std::min<float>(fConst48 * fTemp98, 1.0f + fConst60 * (fConst47 - fTemp98))) * static_cast<float>(iRec20[0]) * fTemp90 + fSlow116 * (fRec51[2] + fRec51[0] + 2.0f * fRec51[1]) * std::max<float>(0.0f, std::min<float>(fConst53 * fTemp100, 1.0f + fConst68 * (fConst52 - fTemp100))));
			float fTemp102 = std::max<float>(0.0f, std::min<float>(fSlow128 * fTemp36, 1.0f + fSlow129 * (fSlow127 - fTemp36)));
			fVec26[0] = fTemp102;
			fRec53[0] = -(fSlow125 * (fSlow126 * fRec53[1] - (fTemp102 + fVec26[1])));
			int iTemp103 = (faust_wrap_sub(1, iVec0[1])) | iTemp35;
			float fTemp104 = ((iTemp103) ? 0.0f : fRec55[1] + fConst69 * fTemp37);
			fRec55[0] = fTemp104 - std::floor(fTemp104);
			float fTemp105 = ((iTemp103) ? 0.0f : fRec56[1] + fConst70 * fTemp37);
			fRec56[0] = fTemp105 - std::floor(fTemp105);
			float fTemp106 = ((iTemp103) ? 0.0f : fRec57[1] + fConst71 * fTemp37);
			fRec57[0] = fTemp106 - std::floor(fTemp106);
			float fTemp107 = ((iTemp103) ? 0.0f : fRec58[1] + fConst72 * fTemp37);
			fRec58[0] = fTemp107 - std::floor(fTemp107);
			int iTemp108 = iTemp35 > iVec8[1];
			iVec28[0] = iTemp108;
			iRec59[0] = faust_wrap_add(iTemp108, faust_wrap_mul(faust_wrap_add(iRec59[1], iRec59[1] > 0), iTemp35 <= iVec8[1]));
			float fTemp109 = static_cast<float>(iRec59[0]);
			float fTemp110 = std::max<float>(0.0f, std::min<float>(fTemp109, 1.0f + fConst53 * (1.0f - fTemp109)));
			float fTemp111 = std::max<float>(std::min<float>(0.0005681818f / fTemp37, 0.002f), 0.00015f);
			float fTemp112 = fConst0 * fTemp111;
			fRec61[0] = ((iTemp108 > 0) ? fTemp112 : std::max<float>(0.0f, -1.0f + fRec61[1]));
			iRec62[0] = (iTemp108 > iVec28[1]) + faust_wrap_mul(faust_wrap_add(iRec62[1], iRec62[1] > 0), iTemp108 <= iVec28[1]);
			float fTemp113 = static_cast<float>(iRec62[0]);
			float fTemp114 = std::max<float>(1.0f, fTemp112);
			float fTemp115 = std::max<float>(0.0f, std::min<float>(fTemp113 / fTemp114, 1.0f + (fTemp114 - fTemp113) / std::max<float>(1.0f, fConst73 / fTemp37)));
			fVec29[0] = fTemp115;
			fRec63[0] = ((iTemp108) ? fVec29[1] : fRec63[1]);
			float fTemp116 = (((fConst32 * (fRec61[0] / fTemp111)) > 0.0f) ? fTemp115 + fConst32 * (fRec61[0] * (fRec63[0] - fTemp115) / fTemp111) : fTemp115);
			fVec30[0] = fTemp116;
			fRec60[0] = ((iTemp35) ? 0.33333334f * fVec30[1] : fRec60[1]);
			fRec64[0] = ((iTemp35) ? 0.33333334f * (fVec30[1] - fVec30[2]) : fRec64[1]);
			float fTemp117 = 1.0f - fTemp110;
			float fTemp118 = fTemp110 * (fRec60[0] + fConst51 * fRec64[0] * fTemp117);
			float fTemp119 = fSlow123 * fRec53[0] + 0.10948905f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec55[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec56[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec57[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec58[0])]) * (fTemp118 + fTemp117 * (0.33333334f * fTemp116 - fTemp118));
			iRec72[0] = std::min<int>(4095, faust_wrap_add(1, faust_wrap_mul(iTemp82, iRec72[1])));
			iRec75[0] = faust_wrap_add(1, iRec75[1]);
			fRec74[0] = (((iRec75[1] % iConst78) == 0) ? fTemp89 : fRec74[1]);
			float fTemp121 = ((fRec74[0] != fRec74[1]) ? fConst77 : -1.0f + fRec76[1]);
			fRec76[0] = fTemp121;
			fRec73[0] = ((fTemp121 > 0.0f) ? fRec73[1] + (fRec74[0] - fRec73[1]) / fTemp121 : fRec74[0]);
			fRec77[0] = ((iTemp35 > 0) ? fConst51 : std::max<float>(0.0f, -1.0f + fRec77[1]));
			float fTemp122 = std::max<float>(0.0f, std::min<float>(fConst53 * fTemp109, 1.0f + fSlow141 * (fConst52 - fTemp109)));
			fVec31[0] = fTemp122;
			fRec78[0] = ((iTemp35) ? fVec31[1] : fRec78[1]);
			float fTemp123 = fSlow136 * (fSlow138 * ftbl1DSP_GuitarSIG1[(faust_wrap_add(iSlow139, iRec72[0])) & 8191] + fSlow140 * fRec73[0]) * (((fConst79 * fRec77[0]) > 0.0f) ? fTemp122 + fConst79 * fRec77[0] * (fRec78[0] - fTemp122) : fTemp122);
			fVec32[0] = fTemp123;
			fRec66[0] = -(fSlow134 * (fSlow135 * fRec66[1] - fSlow133 * (fTemp123 - fVec32[1])));
			fRec65[0] = -(fSlow131 * (fSlow132 * fRec65[1] - (fRec66[1] + fRec66[0])));
			float fTemp124 = 1.0f - fRec27[0];
			float fTemp125 = fSlow120 * fTemp119 + fRec65[0] * fTemp124;
			float fTemp126 = fSlow118 * fRec21[0] * fTemp125;
			fRec79[0] = fTemp89 - fConst88 * (fConst89 * fRec79[1] + fConst90 * fRec79[2]);
			int iTemp127 = (iTemp34 > 0) * (iVec7[1] <= 0);
			fRec81[0] = ((iTemp127) ? fSlow22 : fRec81[1]);
			int iTemp128 = faust_wrap_mul(iSlow38, faust_wrap_mul(iTemp127, std::fabs(fSlow22 - fRec81[1]) >= 2.0f));
			iVec33[0] = iTemp128;
			iRec80[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec80[1], iRec80[1] > 0), iTemp128 <= iVec33[1]), iTemp128 > iVec33[1]);
			float fTemp129 = static_cast<float>(iRec80[0]);
			float fTemp130 = fConst87 * (fRec79[0] - fRec79[2]) * (fSlow142 * fTemp10 + fSlow82 * (8e-05f * std::min<float>(1.0f, 0.06666667f * fRec43[0]) + fSlow143 * std::max<float>(0.0f, std::min<float>(fConst92 * fTemp129, 1.0f + fConst93 * (fConst91 - fTemp129))) + 8e-05f * std::max<float>(0.0f, std::min<float>(fConst42 * fTemp95, 1.0f + fConst44 * (fConst41 - fTemp95)))));
			fRec22[IOTA0 & 4095] = fTemp0 + fTemp97 + fTemp101 + fRec7[1] + fTemp126 + fTemp130;
			float fTemp131 = fTemp0 + fTemp130 + fTemp97 + fTemp101 + fVec17[1] + fTemp126;
			fVec34[IOTA0 & 4095] = fTemp131;
			fRec23[0] = fTemp42 * (fTemp43 * (fTemp44 * (0.041666668f * fTemp47 * fVec34[(faust_wrap_sub(IOTA0, iTemp46)) & 4095] - 0.16666667f * fTemp48 * fVec34[(faust_wrap_sub(IOTA0, iTemp49)) & 4095]) + 0.25f * fTemp50 * fVec34[(faust_wrap_sub(IOTA0, iTemp51)) & 4095]) - 0.16666667f * fTemp52 * fVec34[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.041666668f * fTemp54 * fVec34[(faust_wrap_sub(IOTA0, iTemp55)) & 4095];
			fRec82[0] = fSlow39 * fTemp2 + fConst31 * fTemp1 * fRec82[1];
			float fTemp132 = fSlow31 * fRec21[0] * (fSlow117 * fTemp125 + fSlow144 * fTemp119 * fTemp124 * (fSlow145 + fSlow146 * fRec82[0])) + fTemp130 + fTemp97 + fRec7[1] + fTemp101;
			float fTemp133 = fTemp0 + fTemp132;
			fVec35[IOTA0 & 1023] = fTemp133;
			float fTemp134 = fSlow19 * (fTemp0 - (fSlow29 * fVec35[(faust_wrap_sub(IOTA0, iSlow148)) & 1023] + fSlow149 * fVec35[(faust_wrap_sub(IOTA0, iSlow150)) & 1023]) + fTemp132) + fSlow151 * (fTemp0 - (fSlow154 * fVec35[(faust_wrap_sub(IOTA0, iSlow156)) & 1023] + fSlow157 * fVec35[(faust_wrap_sub(IOTA0, iSlow158)) & 1023]) + fTemp132) + fSlow159 * (fTemp0 - (fSlow162 * fVec35[(faust_wrap_sub(IOTA0, iSlow164)) & 1023] + fSlow165 * fVec35[(faust_wrap_sub(IOTA0, iSlow166)) & 1023]) + fTemp132 + fTemp0 - (fSlow169 * fVec35[(faust_wrap_sub(IOTA0, iSlow171)) & 1023] + fSlow172 * fVec35[(faust_wrap_sub(IOTA0, iSlow173)) & 1023]) + fTemp132);
			fVec36[0] = fTemp134;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp134 + fConst94 * fVec36[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst95 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow174 * fRec2[2] + fSlow175 * fRec2[1]);
			float fTemp135 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec37[0] = fTemp135;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp135 + fVec37[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst96 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			output1[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec26[1] = fRec26[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec30[1] = fRec30[0];
			fVec5[1] = fVec5[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec6[1] = fRec6[0];
			fRec31[1] = fRec31[0];
			iRec33[1] = iRec33[0];
			fVec6[1] = fVec6[0];
			fRec32[1] = fRec32[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec34[1] = fRec34[0];
			iVec7[1] = iVec7[0];
			iVec8[1] = iVec8[0];
			iRec38[1] = iRec38[0];
			fRec39[1] = fRec39[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fVec9[1] = fVec9[0];
			fRec41[1] = fRec41[0];
			fVec10[1] = fVec10[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fVec11[1] = fVec11[0];
			fRec43[1] = fRec43[0];
			fVec12[1] = fVec12[0];
			fRec9[1] = fRec9[0];
			fVec13[1] = fVec13[0];
			fRec10[1] = fRec10[0];
			fVec14[1] = fVec14[0];
			fRec11[1] = fRec11[0];
			fVec15[1] = fVec15[0];
			fRec12[1] = fRec12[0];
			fVec16[1] = fVec16[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fVec17[1] = fVec17[0];
			fRec19[1] = fRec19[0];
			iVec18[1] = iVec18[0];
			iRec20[1] = iRec20[0];
			fRec21[1] = fRec21[0];
			fVec19[1] = fVec19[0];
			iVec20[1] = iVec20[0];
			iRec44[1] = iRec44[0];
			fRec45[1] = fRec45[0];
			iVec21[1] = iVec21[0];
			iRec47[1] = iRec47[0];
			fVec22[1] = fVec22[0];
			fRec46[1] = fRec46[0];
			iVec23[1] = iVec23[0];
			iRec49[1] = iRec49[0];
			fVec24[1] = fVec24[0];
			fRec48[1] = fRec48[0];
			iRec50[1] = iRec50[0];
			fRec51[2] = fRec51[1];
			fRec51[1] = fRec51[0];
			iVec25[1] = iVec25[0];
			iRec52[1] = iRec52[0];
			fVec26[1] = fVec26[0];
			fRec53[1] = fRec53[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			iVec28[1] = iVec28[0];
			iRec59[1] = iRec59[0];
			fRec61[1] = fRec61[0];
			iRec62[1] = iRec62[0];
			fVec29[1] = fVec29[0];
			fRec63[1] = fRec63[0];
			fVec30[2] = fVec30[1];
			fVec30[1] = fVec30[0];
			fRec60[1] = fRec60[0];
			fRec64[1] = fRec64[0];
			iRec72[1] = iRec72[0];
			iRec75[1] = iRec75[0];
			fRec74[1] = fRec74[0];
			fRec76[1] = fRec76[0];
			fRec73[1] = fRec73[0];
			fRec77[1] = fRec77[0];
			fVec31[1] = fVec31[0];
			fRec78[1] = fRec78[0];
			fVec32[1] = fVec32[0];
			fRec66[1] = fRec66[0];
			fRec65[1] = fRec65[0];
			fRec79[2] = fRec79[1];
			fRec79[1] = fRec79[0];
			fRec81[1] = fRec81[0];
			iVec33[1] = iVec33[0];
			iRec80[1] = iRec80[0];
			fRec23[1] = fRec23[0];
			fRec82[1] = fRec82[0];
			fVec36[1] = fVec36[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec37[1] = fVec37[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
