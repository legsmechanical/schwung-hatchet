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
	
	int iVec20[2];
	int iRec45[2];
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
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iVec20[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			iRec45[l58] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec20[0] = 1;
			iRec45[0] = (faust_wrap_add(iVec20[1], iRec45[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec45[0]));
			iVec20[1] = iVec20[0];
			iRec45[1] = iRec45[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

class DSP_GuitarSIG1 {
	
  private:
	
	int iRec60[2];
	int fSampleRate;
	float fConst58;
	float fConst59;
	int iConst60;
	int iRec61[2];
	float fRec59[2];
	float fRec62[2];
	float fRec58[2];
	
  public:
	
	int getNumInputsDSP_GuitarSIG1() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG1() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst58 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst59 = fConst58 / std::min<float>(std::min<float>(4.8e+04f, fConst58), fConst58);
		iConst60 = static_cast<int>(fConst59);
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			iRec60[l72] = 0;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			iRec61[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec59[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec62[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec58[l76] = 0.0f;
		}
	}
	
	void fillDSP_GuitarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iRec60[0] = faust_wrap_add(1, iRec60[1]);
			iRec61[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec61[1]));
			fRec59[0] = (((iRec60[1] % iConst60) == 0) ? 4.656613e-10f * static_cast<float>(iRec61[0]) : fRec59[1]);
			float fTemp104 = ((fRec59[0] != fRec59[1]) ? fConst59 : -1.0f + fRec62[1]);
			fRec62[0] = fTemp104;
			fRec58[0] = ((fTemp104 > 0.0f) ? fRec58[1] + (fRec59[0] - fRec58[1]) / fTemp104 : fRec59[0]);
			table[i2] = fRec58[0];
			iRec60[1] = iRec60[0];
			iRec61[1] = iRec61[0];
			fRec59[1] = fRec59[0];
			fRec62[1] = fRec62[0];
			fRec58[1] = fRec58[0];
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fButton0;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT fButton1;
	float fConst28;
	FAUSTFLOAT fButton2;
	float fVec2[2];
	float fRec25[2];
	float fVec3[2];
	float fConst29;
	float fRec26[2];
	float fRec24[2];
	float fConst30;
	float fConst31;
	float fConst32;
	FAUSTFLOAT fEntry8;
	float fVec4[2];
	float fVec5[2];
	int iVec6[2];
	int iVec7[2];
	int iRec27[2];
	FAUSTFLOAT fHslider5;
	float fConst33;
	float fConst34;
	FAUSTFLOAT fButton3;
	float fRec30[2];
	FAUSTFLOAT fButton4;
	float fRec31[2];
	float fConst35;
	float fRec32[2];
	float fRec29[2];
	FAUSTFLOAT fEntry9;
	FAUSTFLOAT fEntry10;
	float fRec33[2];
	float fVec8[2];
	float fRec28[2];
	FAUSTFLOAT fEntry11;
	float fConst36;
	float fRec35[2];
	FAUSTFLOAT fEntry12;
	FAUSTFLOAT fHslider6;
	float fRec36[2];
	float fVec9[2];
	float fRec34[2];
	float fConst37;
	FAUSTFLOAT fButton5;
	float fRec38[2];
	float fRec37[2];
	FAUSTFLOAT fEntry13;
	FAUSTFLOAT fEntry14;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	FAUSTFLOAT fHslider7;
	float fRec39[2];
	float fVec10[2];
	float fConst42;
	FAUSTFLOAT fHslider8;
	float fRec6[2];
	float fConst43;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fEntry15;
	float fRec40[2];
	int IOTA0;
	float fConst44;
	float fRec7[2];
	float fConst45;
	float fRec41[2];
	float fConst46;
	float fRec8[2];
	float fVec11[2];
	float fRec9[2];
	float fRec10[2];
	float fVec12[2];
	float fRec11[2];
	float fVec13[2];
	float fRec12[2];
	float fVec14[2];
	float fRec13[2];
	float fRec14[4096];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[4096];
	float fVec15[2];
	float fConst47;
	float fRec19[2];
	int iVec16[2];
	int iRec20[2];
	float fRec21[2];
	float fConst48;
	float fConst49;
	float fConst50;
	float fVec17[2];
	int iVec18[2];
	int iRec42[2];
	float fConst51;
	int iRec43[2];
	float fConst52;
	FAUSTFLOAT fEntry16;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fEntry17;
	float fVec19[2];
	float fRec44[2];
	float fConst53;
	float fRec46[2];
	float fConst54;
	float fRec47[2];
	float fConst55;
	float fRec48[2];
	float fConst56;
	float fRec49[2];
	int iVec21[2];
	int iRec50[2];
	float fRec52[2];
	int iRec53[2];
	float fConst57;
	float fVec22[2];
	float fRec54[2];
	float fVec23[3];
	float fRec51[2];
	float fRec55[2];
	FAUSTFLOAT fEntry18;
	FAUSTFLOAT fEntry19;
	int iRec63[2];
	int iRec66[2];
	float fConst61;
	int iConst62;
	int iRec67[2];
	float fRec65[2];
	float fRec68[2];
	float fRec64[2];
	float fConst63;
	float fRec69[2];
	float fVec24[2];
	float fRec70[2];
	float fVec25[2];
	float fRec57[2];
	float fRec56[2];
	float fConst64;
	float fConst65;
	float fConst66;
	float fConst67;
	float fConst68;
	float fConst69;
	float fConst70;
	float fConst71;
	float fConst72;
	float fConst73;
	float fConst74;
	float fRec71[3];
	float fVec26[4096];
	float fRec22[2];
	float fRec23[4096];
	FAUSTFLOAT fHslider12;
	float fRec72[2];
	float fVec27[1024];
	float fVec28[2];
	float fConst75;
	float fRec5[2];
	float fConst76;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec29[2];
	float fRec1[2];
	float fConst77;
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
		fConst28 = std::exp(-(1e+03f / fConst0));
		fConst29 = 0.002f * fConst0;
		fConst30 = 0.0003f * fConst0;
		fConst31 = std::max<float>(1.0f, fConst30);
		fConst32 = 1.0f / fConst31;
		fConst33 = std::exp(-(2.5e+02f / fConst0));
		fConst34 = 1.0f - fConst33;
		fConst35 = 1.0f / fConst0;
		fConst36 = std::exp(-(1e+02f / fConst0));
		fConst37 = std::exp(-(5e+02f / fConst0));
		fConst38 = 0.001f * fConst0;
		fConst39 = std::max<float>(1.0f, fConst38);
		fConst40 = 1.0f / fConst39;
		fConst41 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst42 = 12566.371f / fConst14;
		fConst43 = std::exp(-(333.33334f / fConst0));
		fConst44 = 0.013620974f * fConst0;
		fConst45 = std::exp(-(5e+01f / fConst0));
		fConst46 = 2764.6016f / fConst0;
		fConst47 = 1.0f - fConst36;
		fConst48 = 0.0002f * fConst0;
		fConst49 = std::max<float>(1.0f, fConst48);
		fConst50 = 1.0f / fConst49;
		fConst51 = 1.0f / std::max<float>(1.0f, 0.0012f * fConst0);
		fConst52 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst53 = 4.4e+02f / fConst0;
		fConst54 = 8.8e+02f / fConst0;
		fConst55 = 1.32e+03f / fConst0;
		fConst56 = 1.76e+03f / fConst0;
		fConst57 = 0.0045454544f * fConst0;
		fConst61 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst62 = static_cast<int>(fConst61);
		fConst63 = 5e+03f / fConst0;
		fConst64 = std::tan(13194.689f / fConst0);
		fConst65 = fConst0 * fConst64;
		fConst66 = DSP_Guitar_faustpower2_f(std::sqrt(4.0f * DSP_Guitar_faustpower2_f(fConst0) * std::tan(4398.2295f / fConst0) * fConst64));
		fConst67 = 2.0f * fConst65 - 0.5f * (fConst66 / fConst65);
		fConst68 = DSP_Guitar_faustpower2_f(fConst35) * fConst66;
		fConst69 = 2.0f * (fConst67 / fConst0);
		fConst70 = fConst68 + fConst69 + 4.0f;
		fConst71 = 0.024f * (fConst67 / (fConst0 * fConst70));
		fConst72 = 1.0f / fConst70;
		fConst73 = 2.0f * fConst68 + -8.0f;
		fConst74 = fConst68 + (4.0f - fConst69);
		fConst75 = fConst24 - fConst12;
		fConst76 = fConst20 - fConst12;
		fConst77 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry2 = static_cast<FAUSTFLOAT>(36.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(6e+01f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(18.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(1.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry13 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry14 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider9 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry15 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry16 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider10 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry17 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry18 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry19 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider12 = static_cast<FAUSTFLOAT>(5e+01f);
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
			fRec25[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fVec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec26[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec24[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			iVec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			iVec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			iRec27[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec30[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec31[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec32[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec29[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec33[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec28[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec35[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec36[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fVec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec34[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec38[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec37[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec39[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fVec10[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec6[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec40[l28] = 0.0f;
		}
		IOTA0 = 0;
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec7[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec41[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec8[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fVec11[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec9[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec10[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec11[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec13[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec12[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fVec14[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec13[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 4096; l41 = faust_wrap_add(l41, 1)) {
			fRec14[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec15[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec16[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec17[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 4096; l45 = faust_wrap_add(l45, 1)) {
			fRec18[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fVec15[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec19[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			iVec16[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iRec20[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec21[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fVec17[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			iVec18[l52] = 0;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			iRec42[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			iRec43[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fVec19[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec44[l56] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec46[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec47[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec48[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec49[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			iVec21[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			iRec50[l64] = 0;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec52[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			iRec53[l66] = 0;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fVec22[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec54[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 3; l69 = faust_wrap_add(l69, 1)) {
			fVec23[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec51[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec55[l71] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			iRec63[l77] = 0;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			iRec66[l78] = 0;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			iRec67[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec65[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec68[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec64[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec69[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fVec24[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec70[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			fVec25[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec57[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec56[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 3; l89 = faust_wrap_add(l89, 1)) {
			fRec71[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 4096; l90 = faust_wrap_add(l90, 1)) {
			fVec26[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fRec22[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 4096; l92 = faust_wrap_add(l92, 1)) {
			fRec23[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fRec72[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 1024; l94 = faust_wrap_add(l94, 1)) {
			fVec27[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fVec28[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec5[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec4[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec3[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 3; l99 = faust_wrap_add(l99, 1)) {
			fRec2[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = faust_wrap_add(l100, 1)) {
			fVec29[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = faust_wrap_add(l101, 1)) {
			fRec1[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = faust_wrap_add(l102, 1)) {
			fRec0[l102] = 0.0f;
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
		ui_interface->addNumEntry("Aftertouch", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Frets", &fButton5);
		ui_interface->addButton("Articulation_Glide", &fButton4);
		ui_interface->addButton("Articulation_Legato", &fButton3);
		ui_interface->addNumEntry("Articulation_Mute", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("Articulation_Ring", &fButton0);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Dead", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider2, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider9, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider9, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Rnd_0", &fEntry15, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_1", &fEntry16, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_2", &fEntry19, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_3", &fEntry18, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_4", &fEntry13, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_5", &fEntry17, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("String_Open", &fEntry1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton2);
		ui_interface->declare(&fHslider4, "220", "");
		ui_interface->declare(&fHslider4, "export", "Sustain");
		ui_interface->declare(&fHslider4, "group", "Bass");
		ui_interface->declare(&fHslider4, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider4, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "230", "");
		ui_interface->declare(&fHslider8, "export", "String Brightness");
		ui_interface->declare(&fHslider8, "group", "Bass");
		ui_interface->declare(&fHslider8, "unit", "%");
		ui_interface->addHorizontalSlider("Brightness", &fHslider8, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider11, "240", "");
		ui_interface->declare(&fHslider11, "export", "Strike Hardness");
		ui_interface->declare(&fHslider11, "group", "Bass");
		ui_interface->declare(&fHslider11, "unit", "%");
		ui_interface->addHorizontalSlider("StrikeHardness", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider12, "250", "");
		ui_interface->declare(&fHslider12, "export", "Thump");
		ui_interface->declare(&fHslider12, "group", "Bass");
		ui_interface->declare(&fHslider12, "unit", "%");
		ui_interface->addHorizontalSlider("Bass_Thump", &fHslider12, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "260", "");
		ui_interface->declare(&fHslider0, "export", "Tone Knob");
		ui_interface->declare(&fHslider0, "group", "Bass");
		ui_interface->declare(&fHslider0, "unit", "%");
		ui_interface->addHorizontalSlider("Tone_Knob", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "270", "");
		ui_interface->declare(&fHslider3, "export", "Ring");
		ui_interface->declare(&fHslider3, "group", "Bass");
		ui_interface->declare(&fHslider3, "unit", "%");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "280", "");
		ui_interface->declare(&fHslider5, "export", "Glide Time");
		ui_interface->declare(&fHslider5, "group", "Bass");
		ui_interface->declare(&fHslider5, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider5, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "290", "");
		ui_interface->declare(&fHslider10, "export", "Pick Depth");
		ui_interface->declare(&fHslider10, "group", "Bass");
		ui_interface->declare(&fHslider10, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Depth", &fHslider10, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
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
		ui_interface->addButton("gate", &fButton1);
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
		float fSlow32 = static_cast<float>(fHslider2);
		float fSlow33 = 0.0005590909f * (fSlow32 / fSlow25);
		float fSlow34 = 0.01f * static_cast<float>(fHslider4);
		int iSlow35 = fSlow20 < 53.0f;
		float fSlow36 = static_cast<float>((fSlow22 - fSlow20) > 0.5f);
		float fSlow37 = std::pow(1e+01f, -(5.6818182e-05f * (((fSlow34 + static_cast<float>(fEntry5) * (-1.0f - fSlow34)) * (((iSlow35) ? 1.15f : 0.9f) * (0.04f * (fSlow24 + -38.0f) + 6.0f) * (0.3f * fSlow36 + 1.0f) + -6e+01f) + 6e+01f) / fSlow25)));
		float fSlow38 = static_cast<float>(fEntry6);
		float fSlow39 = std::pow(1e+01f, -(5.6818182e-05f * ((9e+02f * DSP_Guitar_faustpower2_f(fSlow38) + 1.5e+03f * static_cast<float>(fEntry7)) / fSlow25)));
		float fSlow40 = fSlow37 * fSlow39;
		float fSlow41 = std::exp(-(std::exp(std::max<float>(0.01f * static_cast<float>(fHslider3), static_cast<float>(fButton0)) * (std::log(std::max<float>(1e-06f, -(std::log(fSlow40)))) + 0.36651292f) + -0.36651292f)));
		float fSlow42 = fSlow40 - fSlow41;
		float fSlow43 = static_cast<float>(fButton1);
		float fSlow44 = static_cast<float>(fButton2);
		int iSlow45 = fSlow43 > 0.5f;
		float fSlow46 = static_cast<float>(iSlow45) * fSlow37 * fSlow39;
		float fSlow47 = 0.005f * fSlow32;
		int iSlow48 = (fSlow22 >= 38.0f) * (fSlow22 <= 88.0f);
		float fSlow49 = static_cast<float>(fEntry8);
		float fSlow50 = 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.004f, 0.0011363636f / fSlow25));
		float fSlow51 = 0.001f * static_cast<float>(fHslider5);
		float fSlow52 = static_cast<float>(fSlow51 >= 0.002f);
		float fSlow53 = 1.2f * fSlow52;
		float fSlow54 = static_cast<float>(fButton3);
		float fSlow55 = static_cast<float>(fButton4);
		int iSlow56 = std::max<float>(fSlow54, fSlow55) > 0.5f;
		float fSlow57 = ((iSlow56) ? fConst35 / std::max<float>(0.0002f, fSlow51) : 128.0f);
		float fSlow58 = static_cast<float>(fEntry9) - static_cast<float>(fEntry10);
		float fSlow59 = 48.0f * fSlow58 * static_cast<float>(((48.0f * fSlow58) != 0.0f) > 0);
		float fSlow60 = fSlow23 + static_cast<float>(fEntry11);
		float fSlow61 = static_cast<float>(fEntry12) * static_cast<float>(fHslider6);
		float fSlow62 = static_cast<float>(fButton5);
		float fSlow63 = 0.0003f * static_cast<float>(fEntry13);
		float fSlow64 = static_cast<float>(fEntry14);
		float fSlow65 = 0.002f * DSP_Guitar_faustpower2_f(fSlow64);
		float fSlow66 = 0.01f * static_cast<float>(fHslider7);
		float fSlow67 = std::min<float>(1.0f, std::pow(0.13636364f / fSlow25, 1.25f));
		float fSlow68 = (0.1f - 0.0006f * static_cast<float>(fHslider8)) * ((iSlow35) ? 1.3f : 0.75f) + 0.15f * fSlow38 + 0.02f * fSlow36;
		float fSlow69 = fSlow26 + -4.5f;
		float fSlow70 = 5.0f * fSlow67;
		float fSlow71 = std::max<float>(1.5f, fConst27 * ((0.0023f * static_cast<float>(fHslider9) + 0.07f) * (0.003f * fSlow32 * static_cast<float>(fEntry15) + 1.0f) / fSlow21));
		float fSlow72 = ((fSlow20 < 43.0f) ? 8e-05f : ((fSlow20 < 48.0f) ? 7e-05f : ((iSlow35) ? 6e-05f : ((fSlow20 < 57.0f) ? 0.00015f : ((fSlow20 < 62.0f) ? 8e-05f : 5e-05f))))) * DSP_Guitar_faustpower2_f(fSlow25) * DSP_Guitar_faustpower3_f(fConst26 / fSlow25);
		float fSlow73 = DSP_Guitar_faustpower2_f(fSlow21);
		float fSlow74 = std::pow(1.0f / (0.012665148f * (fSlow72 / fSlow73) + 1.0f), 0.33333334f);
		float fSlow75 = 1.0f - fSlow74;
		float fSlow76 = std::max<float>(0.0f, std::min<float>(0.9f, 1.0f - (fSlow74 + (fSlow75 * (2.0f - fSlow74) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow74) / fSlow73)) / (2.0f * fSlow75 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow74) / fSlow73) + 1.0f))));
		float fSlow77 = 1.0f - fSlow76;
		float fSlow78 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow76 - (fSlow76 * (fSlow76 + 1.0f) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow77) / fSlow73)) / (2.0f * fSlow76 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow77) / fSlow73) + 1.0f)));
		float fSlow79 = 1.0f - fSlow78;
		float fSlow80 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow78 - (fSlow78 * (fSlow78 + 1.0f) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow79) / fSlow73)) / (2.0f * fSlow78 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow79) / fSlow73) + 1.0f)));
		float fSlow81 = 1.0f - fSlow80;
		float fSlow82 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow80 - (fSlow80 * (fSlow80 + 1.0f) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow81) / fSlow73)) / (2.0f * fSlow80 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow81) / fSlow73) + 1.0f)));
		float fSlow83 = 1.0f - fSlow82;
		float fSlow84 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow82 - (fSlow82 * (fSlow82 + 1.0f) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow83) / fSlow73)) / (2.0f * fSlow82 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow83) / fSlow73) + 1.0f)));
		float fSlow85 = 1.0f - fSlow84;
		float fSlow86 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow84 - (fSlow84 * (fSlow84 + 1.0f) - 0.012665148f * (fSlow72 * DSP_Guitar_faustpower3_f(fSlow85) / fSlow73)) / (2.0f * fSlow84 + 0.037995443f * (fSlow72 * DSP_Guitar_faustpower2_f(fSlow85) / fSlow73) + 1.0f)));
		int iSlow87 = faust_wrap_mul(iSlow45, fSlow51 < 0.002f);
		float fSlow88 = 0.8f * fSlow64;
		float fSlow89 = fSlow88 + 0.3f;
		float fSlow90 = 0.02f * (fSlow64 + 1.0f);
		float fSlow91 = fSlow88 + 0.2f;
		float fSlow92 = 0.3f * fSlow91 + 0.1f;
		float fSlow93 = std::pow(1e+01f, -(0.0075f * std::min<float>(2e+01f, std::max<float>(0.0f, fSlow24 + -6e+01f))));
		float fSlow94 = fSlow31 * fSlow93;
		float fSlow95 = static_cast<float>(fHslider10) * fSlow30;
		float fSlow96 = fSlow91 * std::pow(1e+01f, 0.001f * fSlow32 * static_cast<float>(fEntry16)) * (1.0f - 0.0018f * fSlow95);
		float fSlow97 = static_cast<float>(fHslider11) * std::pow(fSlow64, 1.5f);
		float fSlow98 = (0.9f - 0.0065f * fSlow97) * (0.004f * fSlow32 * static_cast<float>(fEntry17) + 1.0f);
		float fSlow99 = 0.9f * (std::pow(0.18727273f / fSlow25, 0.85f) / fSlow98);
		float fSlow100 = 1.0f / std::tan(fConst3 * fSlow25);
		float fSlow101 = 1.0f / (fSlow100 + 1.0f);
		float fSlow102 = 1.0f - fSlow100;
		float fSlow103 = std::max<float>(1.0f, fConst30 * fSlow98);
		float fSlow104 = 1.0f / fSlow103;
		float fSlow105 = 1.0f / std::max<float>(1.0f, fConst38 * fSlow98);
		float fSlow106 = 1.0f / std::tan(fConst4 * (1.0f - 0.6f * fSlow38) * (26.0f * fSlow95 + 6e+03f) * (0.0035f * fSlow32 * static_cast<float>(fEntry18) + 1.0f));
		float fSlow107 = 1.0f / (fSlow106 + 1.0f);
		float fSlow108 = 1.0f - fSlow106;
		float fSlow109 = 1.0f / std::tan(fConst4 * (3.0f * fSlow95 + 5e+02f));
		float fSlow110 = 1.0f / (fSlow109 + 1.0f);
		float fSlow111 = 1.0f - fSlow109;
		float fSlow112 = 0.004f * fSlow97 * std::pow(1e+01f, 0.002f * fSlow32 * static_cast<float>(fEntry19));
		float fSlow113 = 5e-05f * DSP_Guitar_faustpower2_f(fSlow32) * std::min<float>(1.0f, 0.75f / fSlow25);
		float fSlow114 = std::sqrt(1.0f - fSlow113);
		int iSlow115 = faust_wrap_mul(61, static_cast<int>(fSlow20));
		float fSlow116 = std::sqrt(fSlow113);
		float fSlow117 = 1.0f / std::max<float>(1.0f, fConst38 * (0.06f * fSlow97 + 2.0f) * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow95));
		float fSlow118 = fConst71 * static_cast<float>(iSlow35) * fSlow52;
		float fSlow119 = 0.5f * fSlow96 * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fSlow64));
		float fSlow120 = 0.03f * static_cast<float>(fHslider12);
		float fSlow121 = 1.5f - fSlow120;
		int iSlow122 = static_cast<int>(fSlow27);
		int iSlow123 = std::min<int>(513, std::max<int>(0, iSlow122));
		float fSlow124 = fSlow27 - fSlow28;
		int iSlow125 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow122, 1)));
		float fSlow126 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow127 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow21), fSlow26);
		float fSlow128 = std::floor(fSlow127);
		float fSlow129 = fSlow128 + (1.0f - fSlow127);
		int iSlow130 = static_cast<int>(fSlow127);
		int iSlow131 = std::min<int>(513, std::max<int>(0, iSlow130));
		float fSlow132 = fSlow127 - fSlow128;
		int iSlow133 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow130, 1)));
		float fSlow134 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow135 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow136 = std::floor(fSlow135);
		float fSlow137 = fSlow136 + (1.0f - fSlow135);
		int iSlow138 = static_cast<int>(fSlow135);
		int iSlow139 = std::min<int>(513, std::max<int>(0, iSlow138));
		float fSlow140 = fSlow135 - fSlow136;
		int iSlow141 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow138, 1)));
		float fSlow142 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow143 = std::floor(fSlow142);
		float fSlow144 = fSlow143 + (1.0f - fSlow142);
		int iSlow145 = static_cast<int>(fSlow142);
		int iSlow146 = std::min<int>(513, std::max<int>(0, iSlow145));
		float fSlow147 = fSlow142 - fSlow143;
		int iSlow148 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow145, 1)));
		float fSlow149 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow150 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec1[0] = fSlow22;
			float fTemp1 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec22[1]));
			fVec2[0] = fSlow44;
			float fTemp2 = static_cast<float>(fSlow44 <= fVec2[1]);
			float fTemp3 = 1.0f - fConst28 * fTemp2;
			fRec25[0] = fSlow43 * fTemp3 + fConst28 * fTemp2 * fRec25[1];
			float fTemp4 = fSlow42 * fRec25[0];
			float fTemp5 = fSlow41 + fTemp4;
			fVec3[0] = fTemp5;
			float fTemp6 = ((fTemp5 != fVec3[1]) ? fConst29 : -1.0f + fRec26[1]);
			fRec26[0] = fTemp6;
			fRec24[0] = ((fTemp6 > 0.0f) ? fRec24[1] + (fSlow41 - fRec24[1] + fTemp4) / fTemp6 : fTemp5);
			float fTemp7 = std::max<float>(fRec24[0], fSlow46);
			fVec4[0] = fSlow49;
			float fTemp8 = ((fSlow49 > fVec4[1]) ? fSlow49 : 0.0f);
			fVec5[0] = fTemp8;
			int iTemp9 = fTemp8 > fVec5[1];
			int iTemp10 = ((iSlow48) ? iTemp9 : 0);
			iVec6[0] = iTemp10;
			int iTemp11 = iTemp10 > iVec6[1];
			iVec7[0] = iTemp11;
			iRec27[0] = faust_wrap_add(iTemp11, faust_wrap_mul(faust_wrap_add(iRec27[1], iRec27[1] > 0), iTemp10 <= iVec6[1]));
			float fTemp12 = static_cast<float>(iRec27[0]);
			float fTemp13 = 1.0f - fSlow47 * std::max<float>(0.0f, std::min<float>(fConst32 * fTemp12, 1.0f + fSlow50 * (fConst31 - fTemp12)));
			fRec30[0] = fSlow54 * fTemp3 + fConst28 * fTemp2 * fRec30[1];
			fRec31[0] = fSlow55 * fTemp3 + fConst28 * fTemp2 * fRec31[1];
			float fTemp14 = 0.012f * std::max<float>(fRec30[0], fRec31[0]);
			int iTemp15 = std::fabs(fTemp14) < 1.1920929e-07f;
			float fTemp16 = fTemp2 * ((iTemp15) ? 0.0f : std::exp(-(fConst35 / ((iTemp15) ? 1.0f : fTemp14))));
			fRec32[0] = fRec32[1] + std::max<float>(-fSlow57, std::min<float>(fSlow57, fSlow22 - fRec32[1]));
			fRec29[0] = (1.0f - fTemp16) * fRec32[0] + fTemp16 * fRec29[1];
			fRec33[0] = fSlow59 + fRec33[1] * static_cast<float>(iTemp9 == 0);
			float fTemp17 = fRec29[0] + fConst35 * fRec33[0];
			fVec8[0] = fTemp17;
			fRec28[0] = fConst34 * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp17 - fVec8[1])) + fConst33 * fRec28[1];
			float fTemp18 = 1.0f - fConst36 * fTemp2;
			fRec35[0] = fSlow60 * fTemp18 + fConst36 * fTemp2 * fRec35[1];
			fRec36[0] = fSlow61 * fTemp3 + fConst28 * fTemp2 * fRec36[1];
			float fTemp19 = fRec35[0] + fRec36[0];
			fVec9[0] = fTemp19;
			fRec34[0] = fConst34 * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp19 - fVec9[1])) + fConst33 * fRec34[1];
			fRec38[0] = fSlow62 * fTemp3 + fConst28 * fTemp2 * fRec38[1];
			float fTemp20 = std::floor(fTemp17);
			float fTemp21 = fTemp17 - fTemp20;
			fRec37[0] = (1.0f - fConst37 * fTemp2) * std::min<float>(88.0f, std::max<float>(38.0f, fRec38[0] * (fTemp20 + ((fTemp21 < 0.4125f) ? 0.0f : ((fTemp21 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp20 + fTemp17) : 1.0f)) - fTemp17) + fRec36[0] + fTemp17 + fRec35[0])) + fConst37 * fTemp2 * fRec37[1];
			fRec39[0] = fSlow66 * fTemp18 + fConst36 * fTemp2 * fRec39[1];
			float fTemp22 = std::pow(2.0f, 0.083333336f * (-69.0f + fRec37[0] + fSlow32 * (fSlow63 + fSlow65 * std::max<float>(0.0f, std::min<float>(fConst40 * fTemp12, 1.0f + fConst41 * (fConst39 - fTemp12)))))) * std::pow(2.0f, 0.083333336f * fRec39[0]);
			float fTemp23 = 1.0f - 0.00013079545f * (std::min<float>(4e+02f, fSlow53 * fRec28[0] + 0.3f * fRec34[0]) / fTemp22);
			float fTemp24 = fTemp1 * (1.0f - fSlow33 * DSP_Guitar_faustpower2_f(fTemp1)) * fTemp7 * fTemp13 * fTemp23;
			fVec10[0] = fTemp24;
			float fTemp25 = std::min<float>(1.0f, 0.025f * fRec28[0]);
			float fTemp26 = fSlow68 + 0.06f * fTemp25;
			float fTemp27 = std::min<float>(0.0f, std::max<float>(-1.0f, -(fSlow67 * fTemp26)));
			float fTemp28 = std::tan(fConst13 * std::pow(3.25f, -fTemp27));
			float fTemp29 = fConst42 * fTemp28;
			float fTemp30 = fConst12 + fTemp29;
			float fTemp31 = fTemp29 - fConst12;
			fRec6[0] = -(fConst22 * (fTemp24 * fTemp30 + fVec10[1] * fTemp31 + fConst23 * fRec6[1]));
			float fTemp32 = fSlow70 * fTemp26;
			fRec40[0] = (1.0f - fConst43 * fTemp2) * std::min<float>(0.5f * (fSlow69 - fTemp32), fSlow71) + fConst43 * fTemp2 * fRec40[1];
			float fTemp33 = -1.499995f + fRec40[0];
			float fTemp34 = std::floor(fTemp33);
			float fTemp35 = -4.0f - fTemp34 + fRec40[0];
			float fTemp36 = -3.0f - fTemp34 + fRec40[0];
			float fTemp37 = -2.0f - fTemp34 + fRec40[0];
			int iTemp38 = static_cast<int>(fTemp33);
			int iTemp39 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, iTemp38)))));
			float fTemp40 = -1.0f - fTemp34 + fRec40[0];
			float fTemp41 = fRec40[0] - fTemp34;
			int iTemp42 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp38))))));
			float fTemp43 = fTemp41 * fTemp40;
			int iTemp44 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp38))))));
			float fTemp45 = fTemp43 * fTemp37;
			int iTemp46 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp38))))));
			float fTemp47 = fTemp45 * fTemp36;
			int iTemp48 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp38))))));
			fRec7[0] = fTemp35 * (fTemp36 * (fTemp37 * (0.041666668f * fRec23[(faust_wrap_sub(IOTA0, iTemp39)) & 4095] * fTemp40 - 0.16666667f * fTemp41 * fRec23[(faust_wrap_sub(IOTA0, iTemp42)) & 4095]) + 0.25f * fTemp43 * fRec23[(faust_wrap_sub(IOTA0, iTemp44)) & 4095]) - 0.16666667f * fTemp45 * fRec23[(faust_wrap_sub(IOTA0, iTemp46)) & 4095]) + 0.041666668f * fTemp47 * fRec23[(faust_wrap_sub(IOTA0, iTemp48)) & 4095];
			fRec41[0] = fSlow86 * (1.0f - fConst45 * fTemp2) + fConst45 * fTemp2 * fRec41[1];
			float fTemp49 = fTemp32 + fRec40[0] + 2.0f * ((1.0f - DSP_Guitar_faustpower2_f(fRec41[0])) / (1.0f + fRec41[0] * (fRec41[0] - 2.0f * std::cos(fConst46 * fTemp22))));
			float fTemp50 = fConst27 / fTemp22;
			float fTemp51 = -5.999995f - fTemp49 + fTemp50;
			float fTemp52 = fTemp49 + std::floor(fTemp51);
			float fTemp53 = -8.5f - fTemp52 + fTemp50;
			float fTemp54 = -7.5f - fTemp52 + fTemp50;
			float fTemp55 = -6.5f - fTemp52 + fTemp50;
			int iTemp56 = static_cast<int>(fTemp51);
			int iTemp57 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, iTemp56)))));
			float fTemp58 = -5.5f - fTemp52 + fTemp50;
			float fTemp59 = -4.5f - fTemp52 + fTemp50;
			int iTemp60 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp56))))));
			float fTemp61 = fTemp59 * fTemp58;
			int iTemp62 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp56))))));
			float fTemp63 = fTemp61 * fTemp55;
			int iTemp64 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp56))))));
			float fTemp65 = fTemp63 * fTemp54;
			int iTemp66 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst44, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp56))))));
			fRec8[0] = fTemp53 * (fTemp54 * (fTemp55 * (0.041666668f * fRec14[(faust_wrap_sub(IOTA0, iTemp57)) & 4095] * fTemp58 - 0.16666667f * fTemp59 * fRec14[(faust_wrap_sub(IOTA0, iTemp60)) & 4095]) + 0.25f * fTemp61 * fRec14[(faust_wrap_sub(IOTA0, iTemp62)) & 4095]) - 0.16666667f * fTemp63 * fRec14[(faust_wrap_sub(IOTA0, iTemp64)) & 4095]) + 0.041666668f * fTemp65 * fRec14[(faust_wrap_sub(IOTA0, iTemp66)) & 4095];
			float fTemp67 = fTemp7 * fTemp13 * fTemp23;
			float fTemp68 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec10[1]));
			float fTemp69 = 1.0f - fSlow33 * DSP_Guitar_faustpower2_f(fTemp68);
			fVec11[0] = fTemp67 * fTemp68 * fTemp69;
			fRec9[0] = -(fConst22 * (fTemp67 * fTemp30 * fTemp68 * fTemp69 + fTemp31 * fVec11[1] + fConst23 * fRec9[1]));
			fRec10[0] = fRec7[1];
			float fTemp70 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fTemp27));
			float fTemp71 = fConst42 * fTemp70;
			float fTemp72 = fConst12 + fTemp71;
			fVec12[0] = fRec9[0] / fTemp28;
			float fTemp73 = fTemp71 - fConst12;
			fRec11[0] = -(fConst16 * (fConst17 * fRec11[1] - fConst14 * (fRec9[0] * fTemp72 / fTemp28 + fVec12[1] * fTemp73)));
			fVec13[0] = fRec6[0] / fTemp28;
			fRec12[0] = -(fConst16 * (fConst17 * fRec12[1] - fConst14 * (fTemp72 * fRec6[0] / fTemp28 + fTemp73 * fVec13[1])));
			fVec14[0] = fRec11[0] / fTemp70;
			fRec13[0] = fRec41[0] * fRec13[1] - fConst9 * (fRec41[0] * fRec11[0] / fTemp70 - fVec14[1]);
			fRec14[IOTA0 & 4095] = fConst9 * (fRec12[0] / fTemp70);
			fRec15[0] = fRec13[1] + fRec41[0] * (fRec15[1] - fRec13[0]);
			fRec16[0] = fRec15[1] + fRec41[0] * (fRec16[1] - fRec15[0]);
			fRec17[0] = fRec16[1] + fRec41[0] * (fRec17[1] - fRec16[0]);
			fRec18[IOTA0 & 4095] = fRec17[0];
			fVec15[0] = fTemp35 * (fTemp36 * (fTemp37 * (0.041666668f * fTemp40 * fRec18[(faust_wrap_sub(IOTA0, iTemp39)) & 4095] - 0.16666667f * fTemp41 * fRec18[(faust_wrap_sub(IOTA0, iTemp42)) & 4095]) + 0.25f * fTemp43 * fRec18[(faust_wrap_sub(IOTA0, iTemp44)) & 4095]) - 0.16666667f * fTemp45 * fRec18[(faust_wrap_sub(IOTA0, iTemp46)) & 4095]) + 0.041666668f * fTemp47 * fRec18[(faust_wrap_sub(IOTA0, iTemp48)) & 4095];
			float fTemp74 = fRec8[1] + fVec15[1];
			float fTemp75 = std::fabs(fTemp74);
			fRec19[0] = std::max<float>(fTemp75, fConst36 * fRec19[1] + fConst47 * fTemp75);
			int iTemp76 = faust_wrap_sub(1, iTemp10);
			int iTemp77 = faust_wrap_mul(iSlow87, faust_wrap_mul((fSlow22 != fVec1[1]) * (fRec30[0] > 0.5f), iTemp76));
			iVec16[0] = iTemp77;
			int iTemp78 = faust_wrap_add(-1, faust_wrap_mul(2, fTemp74 >= 0.0f));
			iRec20[0] = ((iTemp77) ? iTemp78 : iRec20[1]);
			float fTemp79 = 3.0f * fRec19[0];
			fRec21[0] = ((iTemp10) ? std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow89 - fTemp79))) : fRec21[1]);
			float fTemp80 = std::floor(0.5f + fRec32[0]);
			fVec17[0] = fTemp80;
			int iTemp81 = faust_wrap_mul(iSlow56, fTemp80 != fVec17[1]);
			iVec18[0] = iTemp81;
			iRec42[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec42[1], iRec42[1] > 0), iTemp81 <= iVec18[1]), iTemp81 > iVec18[1]);
			float fTemp82 = static_cast<float>(iRec42[0]);
			float fTemp83 = 0.006f * std::max<float>(0.0f, std::min<float>(fConst50 * fTemp82, 1.0f + fConst51 * (fConst49 - fTemp82))) * static_cast<float>(iTemp78);
			iRec43[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec43[1], iRec43[1] > 0), iTemp77 <= iVec16[1]), iTemp77 > iVec16[1]);
			float fTemp84 = static_cast<float>(iRec43[0]);
			float fTemp85 = fSlow90 * std::max<float>(0.0f, std::min<float>(fConst32 * fTemp84, 1.0f + fConst52 * (fConst31 - fTemp84))) * static_cast<float>(iRec20[0]) * std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow92 - fTemp79)));
			float fTemp86 = std::max<float>(0.0f, std::min<float>(fSlow104 * fTemp12, 1.0f + fSlow105 * (fSlow103 - fTemp12)));
			fVec19[0] = fTemp86;
			fRec44[0] = -(fSlow101 * (fSlow102 * fRec44[1] - (fTemp86 + fVec19[1])));
			int iTemp87 = (faust_wrap_sub(1, iVec0[1])) | iTemp11;
			float fTemp88 = ((iTemp87) ? 0.0f : fRec46[1] + fConst53 * fTemp22);
			fRec46[0] = fTemp88 - std::floor(fTemp88);
			float fTemp89 = ((iTemp87) ? 0.0f : fRec47[1] + fConst54 * fTemp22);
			fRec47[0] = fTemp89 - std::floor(fTemp89);
			float fTemp90 = ((iTemp87) ? 0.0f : fRec48[1] + fConst55 * fTemp22);
			fRec48[0] = fTemp90 - std::floor(fTemp90);
			float fTemp91 = ((iTemp87) ? 0.0f : fRec49[1] + fConst56 * fTemp22);
			fRec49[0] = fTemp91 - std::floor(fTemp91);
			int iTemp92 = iTemp11 > iVec7[1];
			iVec21[0] = iTemp92;
			iRec50[0] = faust_wrap_add(iTemp92, faust_wrap_mul(faust_wrap_add(iRec50[1], iRec50[1] > 0), iTemp11 <= iVec7[1]));
			float fTemp93 = static_cast<float>(iRec50[0]);
			float fTemp94 = std::max<float>(0.0f, std::min<float>(fTemp93, 1.0f + fConst50 * (1.0f - fTemp93)));
			float fTemp95 = std::max<float>(std::min<float>(0.0005681818f / fTemp22, 0.002f), 0.00015f);
			float fTemp96 = fConst0 * fTemp95;
			fRec52[0] = ((iTemp92 > 0) ? fTemp96 : std::max<float>(0.0f, -1.0f + fRec52[1]));
			iRec53[0] = (iTemp92 > iVec21[1]) + faust_wrap_mul(faust_wrap_add(iRec53[1], iRec53[1] > 0), iTemp92 <= iVec21[1]);
			float fTemp97 = static_cast<float>(iRec53[0]);
			float fTemp98 = std::max<float>(1.0f, fTemp96);
			float fTemp99 = std::max<float>(0.0f, std::min<float>(fTemp97 / fTemp98, 1.0f + (fTemp98 - fTemp97) / std::max<float>(1.0f, fConst57 / fTemp22)));
			fVec22[0] = fTemp99;
			fRec54[0] = ((iTemp92) ? fVec22[1] : fRec54[1]);
			float fTemp100 = (((fConst35 * (fRec52[0] / fTemp95)) > 0.0f) ? fTemp99 + fConst35 * (fRec52[0] * (fRec54[0] - fTemp99) / fTemp95) : fTemp99);
			fVec23[0] = fTemp100;
			fRec51[0] = ((iTemp11) ? 0.33333334f * fVec23[1] : fRec51[1]);
			fRec55[0] = ((iTemp11) ? 0.33333334f * (fVec23[1] - fVec23[2]) : fRec55[1]);
			float fTemp101 = 1.0f - fTemp94;
			float fTemp102 = fTemp94 * (fRec51[0] + fConst48 * fRec55[0] * fTemp101);
			float fTemp103 = fSlow99 * fRec44[0] + 0.10948905f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec46[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec47[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec48[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec49[0])]) * (fTemp102 + fTemp101 * (0.33333334f * fTemp100 - fTemp102));
			iRec63[0] = std::min<int>(4095, faust_wrap_add(1, faust_wrap_mul(iTemp76, iRec63[1])));
			iRec66[0] = faust_wrap_add(1, iRec66[1]);
			iRec67[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec67[1]));
			float fTemp105 = 4.656613e-10f * static_cast<float>(iRec67[0]);
			fRec65[0] = (((iRec66[1] % iConst62) == 0) ? fTemp105 : fRec65[1]);
			float fTemp106 = ((fRec65[0] != fRec65[1]) ? fConst61 : -1.0f + fRec68[1]);
			fRec68[0] = fTemp106;
			fRec64[0] = ((fTemp106 > 0.0f) ? fRec64[1] + (fRec65[0] - fRec64[1]) / fTemp106 : fRec65[0]);
			fRec69[0] = ((iTemp11 > 0) ? fConst48 : std::max<float>(0.0f, -1.0f + fRec69[1]));
			float fTemp107 = std::max<float>(0.0f, std::min<float>(fConst50 * fTemp93, 1.0f + fSlow117 * (fConst49 - fTemp93)));
			fVec24[0] = fTemp107;
			fRec70[0] = ((iTemp11) ? fVec24[1] : fRec70[1]);
			float fTemp108 = fSlow112 * (fSlow114 * ftbl1DSP_GuitarSIG1[(faust_wrap_add(iSlow115, iRec63[0])) & 8191] + fSlow116 * fRec64[0]) * (((fConst63 * fRec69[0]) > 0.0f) ? fTemp107 + fConst63 * fRec69[0] * (fRec70[0] - fTemp107) : fTemp107);
			fVec25[0] = fTemp108;
			fRec57[0] = -(fSlow110 * (fSlow111 * fRec57[1] - fSlow109 * (fTemp108 - fVec25[1])));
			fRec56[0] = -(fSlow107 * (fSlow108 * fRec56[1] - (fRec57[1] + fRec57[0])));
			float fTemp109 = 1.0f - fRec30[0];
			float fTemp110 = fSlow96 * fTemp103 + fRec56[0] * fTemp109;
			float fTemp111 = fSlow94 * fRec21[0] * fTemp110;
			fRec71[0] = fTemp105 - fConst72 * (fConst73 * fRec71[1] + fConst74 * fRec71[2]);
			float fTemp112 = fSlow118 * fTemp25 * (fRec71[0] - fRec71[2]);
			float fTemp113 = fTemp0 + fTemp83 + fTemp85 + fVec15[1] + fTemp111 + fTemp112;
			fVec26[IOTA0 & 4095] = fTemp113;
			fRec22[0] = fTemp53 * (fTemp54 * (fTemp55 * (0.041666668f * fTemp58 * fVec26[(faust_wrap_sub(IOTA0, iTemp57)) & 4095] - 0.16666667f * fTemp59 * fVec26[(faust_wrap_sub(IOTA0, iTemp60)) & 4095]) + 0.25f * fTemp61 * fVec26[(faust_wrap_sub(IOTA0, iTemp62)) & 4095]) - 0.16666667f * fTemp63 * fVec26[(faust_wrap_sub(IOTA0, iTemp64)) & 4095]) + 0.041666668f * fTemp65 * fVec26[(faust_wrap_sub(IOTA0, iTemp66)) & 4095];
			fRec23[IOTA0 & 4095] = fTemp0 + fTemp112 + fTemp83 + fTemp85 + fRec8[1] + fTemp111;
			fRec72[0] = fSlow38 * fTemp3 + fConst28 * fTemp2 * fRec72[1];
			float fTemp114 = fSlow31 * fRec21[0] * (fSlow93 * fTemp110 + fSlow119 * fTemp103 * fTemp109 * (fSlow120 + fSlow121 * fRec72[0])) + fTemp112 + fTemp83 + fRec8[1] + fTemp85;
			float fTemp115 = fTemp0 + fTemp114;
			fVec27[IOTA0 & 1023] = fTemp115;
			float fTemp116 = fSlow19 * (fTemp0 - (fSlow29 * fVec27[(faust_wrap_sub(IOTA0, iSlow123)) & 1023] + fSlow124 * fVec27[(faust_wrap_sub(IOTA0, iSlow125)) & 1023]) + fTemp114) + fSlow126 * (fTemp0 - (fSlow129 * fVec27[(faust_wrap_sub(IOTA0, iSlow131)) & 1023] + fSlow132 * fVec27[(faust_wrap_sub(IOTA0, iSlow133)) & 1023]) + fTemp114) + fSlow134 * (fTemp0 - (fSlow137 * fVec27[(faust_wrap_sub(IOTA0, iSlow139)) & 1023] + fSlow140 * fVec27[(faust_wrap_sub(IOTA0, iSlow141)) & 1023]) + fTemp114 + fTemp0 - (fSlow144 * fVec27[(faust_wrap_sub(IOTA0, iSlow146)) & 1023] + fSlow147 * fVec27[(faust_wrap_sub(IOTA0, iSlow148)) & 1023]) + fTemp114);
			fVec28[0] = fTemp116;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp116 + fConst75 * fVec28[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst76 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow149 * fRec2[2] + fSlow150 * fRec2[1]);
			float fTemp117 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec29[0] = fTemp117;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp117 + fVec29[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst77 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			output1[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec25[1] = fRec25[0];
			fVec3[1] = fVec3[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fVec4[1] = fVec4[0];
			fVec5[1] = fVec5[0];
			iVec6[1] = iVec6[0];
			iVec7[1] = iVec7[0];
			iRec27[1] = iRec27[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec29[1] = fRec29[0];
			fRec33[1] = fRec33[0];
			fVec8[1] = fVec8[0];
			fRec28[1] = fRec28[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fVec9[1] = fVec9[0];
			fRec34[1] = fRec34[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			fRec39[1] = fRec39[0];
			fVec10[1] = fVec10[0];
			fRec6[1] = fRec6[0];
			fRec40[1] = fRec40[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec7[1] = fRec7[0];
			fRec41[1] = fRec41[0];
			fRec8[1] = fRec8[0];
			fVec11[1] = fVec11[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec12[1] = fVec12[0];
			fRec11[1] = fRec11[0];
			fVec13[1] = fVec13[0];
			fRec12[1] = fRec12[0];
			fVec14[1] = fVec14[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fVec15[1] = fVec15[0];
			fRec19[1] = fRec19[0];
			iVec16[1] = iVec16[0];
			iRec20[1] = iRec20[0];
			fRec21[1] = fRec21[0];
			fVec17[1] = fVec17[0];
			iVec18[1] = iVec18[0];
			iRec42[1] = iRec42[0];
			iRec43[1] = iRec43[0];
			fVec19[1] = fVec19[0];
			fRec44[1] = fRec44[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			iVec21[1] = iVec21[0];
			iRec50[1] = iRec50[0];
			fRec52[1] = fRec52[0];
			iRec53[1] = iRec53[0];
			fVec22[1] = fVec22[0];
			fRec54[1] = fRec54[0];
			fVec23[2] = fVec23[1];
			fVec23[1] = fVec23[0];
			fRec51[1] = fRec51[0];
			fRec55[1] = fRec55[0];
			iRec63[1] = iRec63[0];
			iRec66[1] = iRec66[0];
			iRec67[1] = iRec67[0];
			fRec65[1] = fRec65[0];
			fRec68[1] = fRec68[0];
			fRec64[1] = fRec64[0];
			fRec69[1] = fRec69[0];
			fVec24[1] = fVec24[0];
			fRec70[1] = fRec70[0];
			fVec25[1] = fVec25[0];
			fRec57[1] = fRec57[0];
			fRec56[1] = fRec56[0];
			fRec71[2] = fRec71[1];
			fRec71[1] = fRec71[0];
			fRec22[1] = fRec22[0];
			fRec72[1] = fRec72[0];
			fVec28[1] = fVec28[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec29[1] = fVec29[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
