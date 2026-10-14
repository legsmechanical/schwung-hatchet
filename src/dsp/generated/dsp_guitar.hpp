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
	
	int iVec19[2];
	int iRec43[2];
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
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			iVec19[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			iRec43[l55] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec19[0] = 1;
			iRec43[0] = (faust_wrap_add(iVec19[1], iRec43[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec43[0]));
			iVec19[1] = iVec19[0];
			iRec43[1] = iRec43[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

class DSP_GuitarSIG1 {
	
  private:
	
	int iRec58[2];
	int fSampleRate;
	float fConst56;
	float fConst57;
	int iConst58;
	int iRec59[2];
	float fRec57[2];
	float fRec60[2];
	float fRec56[2];
	
  public:
	
	int getNumInputsDSP_GuitarSIG1() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG1() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst56 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst57 = fConst56 / std::min<float>(std::min<float>(4.8e+04f, fConst56), fConst56);
		iConst58 = static_cast<int>(fConst57);
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			iRec58[l69] = 0;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			iRec59[l70] = 0;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec57[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec60[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec56[l73] = 0.0f;
		}
	}
	
	void fillDSP_GuitarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iRec58[0] = faust_wrap_add(1, iRec58[1]);
			iRec59[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec59[1]));
			fRec57[0] = (((iRec58[1] % iConst58) == 0) ? 4.656613e-10f * static_cast<float>(iRec59[0]) : fRec57[1]);
			float fTemp92 = ((fRec57[0] != fRec57[1]) ? fConst57 : -1.0f + fRec60[1]);
			fRec60[0] = fTemp92;
			fRec56[0] = ((fTemp92 > 0.0f) ? fRec56[1] + (fRec57[0] - fRec56[1]) / fTemp92 : fRec57[0]);
			table[i2] = fRec56[0];
			iRec58[1] = iRec58[0];
			iRec59[1] = iRec59[0];
			fRec57[1] = fRec57[0];
			fRec60[1] = fRec60[0];
			fRec56[1] = fRec56[0];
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
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry6;
	float fConst28;
	FAUSTFLOAT fButton0;
	float fVec2[2];
	float fRec24[2];
	float fConst29;
	float fRec25[2];
	float fConst30;
	float fConst31;
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT fHslider5;
	float fConst32;
	float fRec27[2];
	FAUSTFLOAT fButton1;
	float fRec29[2];
	FAUSTFLOAT fButton2;
	float fRec30[2];
	float fConst33;
	FAUSTFLOAT fHslider6;
	float fRec31[2];
	float fRec28[2];
	FAUSTFLOAT fEntry8;
	FAUSTFLOAT fEntry9;
	FAUSTFLOAT fEntry10;
	float fVec3[2];
	float fVec4[2];
	float fRec32[2];
	FAUSTFLOAT fButton3;
	float fRec33[2];
	FAUSTFLOAT fEntry11;
	float fConst34;
	float fRec34[2];
	float fVec5[2];
	float fRec26[2];
	FAUSTFLOAT fEntry12;
	FAUSTFLOAT fEntry13;
	float fConst35;
	float fConst36;
	float fConst37;
	int iVec6[2];
	int iVec7[2];
	int iRec35[2];
	float fConst38;
	FAUSTFLOAT fHslider7;
	float fRec36[2];
	int IOTA0;
	float fConst39;
	float fRec6[2];
	float fConst40;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fButton4;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fEntry14;
	FAUSTFLOAT fEntry15;
	FAUSTFLOAT fButton5;
	float fRec38[2];
	float fVec8[2];
	float fConst41;
	float fRec39[2];
	float fRec37[2];
	float fConst42;
	float fConst43;
	float fConst44;
	float fVec9[2];
	float fRec7[2];
	float fRec8[2];
	float fVec10[2];
	float fRec9[2];
	float fRec10[2];
	float fVec11[2];
	float fRec11[2];
	float fRec12[4096];
	float fVec12[2];
	float fRec13[2];
	float fVec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[4096];
	int iVec14[2];
	float fVec15[2];
	int iRec19[2];
	float fConst45;
	float fRec20[2];
	float fRec21[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fVec16[2];
	int iVec17[2];
	int iRec40[2];
	float fConst49;
	int iRec41[2];
	float fConst50;
	FAUSTFLOAT fEntry16;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fEntry17;
	float fVec18[2];
	float fRec42[2];
	float fConst51;
	float fRec44[2];
	float fConst52;
	float fRec45[2];
	float fConst53;
	float fRec46[2];
	float fConst54;
	float fRec47[2];
	int iVec20[2];
	int iRec48[2];
	float fRec50[2];
	int iRec51[2];
	float fConst55;
	float fVec21[2];
	float fRec52[2];
	float fVec22[3];
	float fRec49[2];
	float fRec53[2];
	FAUSTFLOAT fEntry18;
	FAUSTFLOAT fEntry19;
	int iRec61[2];
	int iRec64[2];
	float fConst59;
	int iConst60;
	int iRec65[2];
	float fRec63[2];
	float fRec66[2];
	float fRec62[2];
	float fConst61;
	float fRec67[2];
	float fVec23[2];
	float fRec68[2];
	float fVec24[2];
	float fRec55[2];
	float fRec54[2];
	float fVec25[4096];
	float fRec22[2];
	float fRec23[4096];
	FAUSTFLOAT fHslider12;
	float fRec69[2];
	float fVec26[1024];
	float fVec27[2];
	float fConst62;
	float fRec5[2];
	float fConst63;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec28[2];
	float fRec1[2];
	float fConst64;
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
		fConst29 = std::exp(-(5e+01f / fConst0));
		fConst30 = 2764.6016f / fConst0;
		fConst31 = std::exp(-(5e+02f / fConst0));
		fConst32 = std::exp(-(1e+03f / fConst0));
		fConst33 = 1.0f / fConst0;
		fConst34 = std::exp(-(1e+02f / fConst0));
		fConst35 = 0.001f * fConst0;
		fConst36 = std::max<float>(1.0f, fConst35);
		fConst37 = 1.0f / fConst36;
		fConst38 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst39 = 0.013620974f * fConst0;
		fConst40 = 12566.371f / fConst14;
		fConst41 = 0.002f * fConst0;
		fConst42 = 0.0003f * fConst0;
		fConst43 = std::max<float>(1.0f, fConst42);
		fConst44 = 1.0f / fConst43;
		fConst45 = 1.0f - fConst34;
		fConst46 = 0.0002f * fConst0;
		fConst47 = std::max<float>(1.0f, fConst46);
		fConst48 = 1.0f / fConst47;
		fConst49 = 1.0f / std::max<float>(1.0f, 0.0012f * fConst0);
		fConst50 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst51 = 4.4e+02f / fConst0;
		fConst52 = 8.8e+02f / fConst0;
		fConst53 = 1.32e+03f / fConst0;
		fConst54 = 1.76e+03f / fConst0;
		fConst55 = 0.0045454544f * fConst0;
		fConst59 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst60 = static_cast<int>(fConst59);
		fConst61 = 5e+03f / fConst0;
		fConst62 = fConst24 - fConst12;
		fConst63 = fConst20 - fConst12;
		fConst64 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry2 = static_cast<FAUSTFLOAT>(36.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(4e+01f);
		fHslider4 = static_cast<FAUSTFLOAT>(6e+01f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(1.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(18.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry13 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider9 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry14 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry15 = static_cast<FAUSTFLOAT>(0.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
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
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec25[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec27[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec29[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec30[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec28[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec32[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec33[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec34[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fVec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec26[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			iVec6[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			iVec7[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			iRec35[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec36[l20] = 0.0f;
		}
		IOTA0 = 0;
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec38[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec39[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec37[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fVec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec7[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec8[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec9[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec10[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fVec11[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 4096; l34 = faust_wrap_add(l34, 1)) {
			fRec12[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec13[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec13[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec14[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec15[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec16[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec17[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = faust_wrap_add(l42, 1)) {
			fRec18[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			iVec14[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fVec15[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			iRec19[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec20[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec21[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fVec16[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iVec17[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			iRec40[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			iRec41[l51] = 0;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fVec18[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec42[l53] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec44[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec45[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec46[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec47[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			iVec20[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			iRec48[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec50[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			iRec51[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fVec21[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec52[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 3; l66 = faust_wrap_add(l66, 1)) {
			fVec22[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec49[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec53[l68] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			iRec61[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			iRec64[l75] = 0;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			iRec65[l76] = 0;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fRec63[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec66[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec62[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec67[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fVec23[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec68[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fVec24[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec55[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec54[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 4096; l86 = faust_wrap_add(l86, 1)) {
			fVec25[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec22[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 4096; l88 = faust_wrap_add(l88, 1)) {
			fRec23[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			fRec69[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 1024; l90 = faust_wrap_add(l90, 1)) {
			fVec26[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fVec27[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec5[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fRec4[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fRec3[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 3; l95 = faust_wrap_add(l95, 1)) {
			fRec2[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fVec28[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec1[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec0[l98] = 0.0f;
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
		ui_interface->addNumEntry("Aftertouch", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Frets", &fButton3);
		ui_interface->addButton("Articulation_Glide", &fButton2);
		ui_interface->addButton("Articulation_Legato", &fButton1);
		ui_interface->addNumEntry("Articulation_Mute", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("Articulation_Ring", &fButton4);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Dead", &fEntry15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider4, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry14, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider3, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Rnd_0", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_1", &fEntry16, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_2", &fEntry19, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_3", &fEntry18, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_4", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_5", &fEntry17, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("String_Open", &fEntry1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton0);
		ui_interface->declare(&fHslider9, "220", "");
		ui_interface->declare(&fHslider9, "export", "Sustain");
		ui_interface->declare(&fHslider9, "group", "Bass");
		ui_interface->declare(&fHslider9, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider9, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "230", "");
		ui_interface->declare(&fHslider2, "export", "String Brightness");
		ui_interface->declare(&fHslider2, "group", "Bass");
		ui_interface->declare(&fHslider2, "unit", "%");
		ui_interface->addHorizontalSlider("Brightness", &fHslider2, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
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
		ui_interface->declare(&fHslider8, "270", "");
		ui_interface->declare(&fHslider8, "export", "Ring");
		ui_interface->declare(&fHslider8, "group", "Bass");
		ui_interface->declare(&fHslider8, "unit", "%");
		ui_interface->addHorizontalSlider("Ring", &fHslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "280", "");
		ui_interface->declare(&fHslider6, "export", "Glide Time");
		ui_interface->declare(&fHslider6, "group", "Bass");
		ui_interface->declare(&fHslider6, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider6, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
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
		ui_interface->declare(&fHslider5, "320", "");
		ui_interface->declare(&fHslider5, "export", "Aftertouch Range");
		ui_interface->declare(&fHslider5, "group", "MIDI");
		ui_interface->declare(&fHslider5, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_Afterouch_range", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "330", "");
		ui_interface->declare(&fHslider1, "export", "PitchWheel Range");
		ui_interface->declare(&fHslider1, "group", "MIDI");
		ui_interface->declare(&fHslider1, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_PitchWheel_range", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gain", &fEntry13, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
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
		int iSlow32 = fSlow20 < 53.0f;
		float fSlow33 = static_cast<float>(fEntry5);
		float fSlow34 = static_cast<float>((fSlow22 - fSlow20) > 0.5f);
		float fSlow35 = ((0.1f - 0.0006f * static_cast<float>(fHslider2)) * ((iSlow32) ? 1.3f : 0.75f) + 0.15f * fSlow33 + 0.02f * fSlow34) * std::min<float>(1.0f, std::pow(0.13636364f / fSlow25, 1.25f));
		float fSlow36 = 5.0f * fSlow35;
		float fSlow37 = -8.5f - fSlow36;
		float fSlow38 = -4.5f - fSlow36;
		float fSlow39 = static_cast<float>(fHslider4);
		float fSlow40 = std::min<float>(0.5f * (fSlow26 + fSlow38), std::max<float>(1.5f, fConst27 * ((0.0023f * static_cast<float>(fHslider3) + 0.07f) * (0.003f * fSlow39 * static_cast<float>(fEntry6) + 1.0f) / fSlow21)));
		float fSlow41 = static_cast<float>(fButton0);
		float fSlow42 = ((fSlow20 < 43.0f) ? 8e-05f : ((fSlow20 < 48.0f) ? 7e-05f : ((iSlow32) ? 6e-05f : ((fSlow20 < 57.0f) ? 0.00015f : ((fSlow20 < 62.0f) ? 8e-05f : 5e-05f))))) * DSP_Guitar_faustpower2_f(fSlow25) * DSP_Guitar_faustpower3_f(fConst26 / fSlow25);
		float fSlow43 = DSP_Guitar_faustpower2_f(fSlow21);
		float fSlow44 = std::pow(1.0f / (0.012665148f * (fSlow42 / fSlow43) + 1.0f), 0.33333334f);
		float fSlow45 = 1.0f - fSlow44;
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9f, 1.0f - (fSlow44 + (fSlow45 * (2.0f - fSlow44) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow44) / fSlow43)) / (2.0f * fSlow45 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow44) / fSlow43) + 1.0f))));
		float fSlow47 = 1.0f - fSlow46;
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow46 - (fSlow46 * (fSlow46 + 1.0f) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow47) / fSlow43)) / (2.0f * fSlow46 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow47) / fSlow43) + 1.0f)));
		float fSlow49 = 1.0f - fSlow48;
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow48 - (fSlow48 * (fSlow48 + 1.0f) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow49) / fSlow43)) / (2.0f * fSlow48 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow49) / fSlow43) + 1.0f)));
		float fSlow51 = 1.0f - fSlow50;
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow50 - (fSlow50 * (fSlow50 + 1.0f) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow51) / fSlow43)) / (2.0f * fSlow50 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow51) / fSlow43) + 1.0f)));
		float fSlow53 = 1.0f - fSlow52;
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow52 - (fSlow52 * (fSlow52 + 1.0f) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow53) / fSlow43)) / (2.0f * fSlow52 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow53) / fSlow43) + 1.0f)));
		float fSlow55 = 1.0f - fSlow54;
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9f, fSlow54 - (fSlow54 * (fSlow54 + 1.0f) - 0.012665148f * (fSlow42 * DSP_Guitar_faustpower3_f(fSlow55) / fSlow43)) / (2.0f * fSlow54 + 0.037995443f * (fSlow42 * DSP_Guitar_faustpower2_f(fSlow55) / fSlow43) + 1.0f)));
		float fSlow57 = static_cast<float>(fEntry7) * static_cast<float>(fHslider5);
		float fSlow58 = static_cast<float>(fButton1);
		float fSlow59 = static_cast<float>(fButton2);
		int iSlow60 = std::max<float>(fSlow58, fSlow59) > 0.5f;
		float fSlow61 = ((iSlow60) ? fConst33 / std::max<float>(0.0002f, 0.001f * static_cast<float>(fHslider6)) : 128.0f);
		float fSlow62 = static_cast<float>(fEntry8) - static_cast<float>(fEntry9);
		float fSlow63 = 48.0f * fSlow62 * static_cast<float>(((48.0f * fSlow62) != 0.0f) > 0);
		float fSlow64 = static_cast<float>(fEntry10);
		float fSlow65 = static_cast<float>(fButton3);
		float fSlow66 = fSlow23 + static_cast<float>(fEntry11);
		float fSlow67 = 0.0003f * static_cast<float>(fEntry12);
		float fSlow68 = static_cast<float>(fEntry13);
		float fSlow69 = 0.002f * DSP_Guitar_faustpower2_f(fSlow68);
		int iSlow70 = (fSlow22 >= 38.0f) * (fSlow22 <= 88.0f);
		float fSlow71 = 0.01f * static_cast<float>(fHslider7);
		float fSlow72 = -5.999995f - fSlow36;
		float fSlow73 = -7.5f - fSlow36;
		float fSlow74 = -6.5f - fSlow36;
		float fSlow75 = -5.5f - fSlow36;
		float fSlow76 = std::min<float>(0.0f, std::max<float>(-1.0f, -fSlow35));
		float fSlow77 = std::tan(fConst13 * std::pow(3.25f, -fSlow76));
		float fSlow78 = fConst40 * fSlow77;
		float fSlow79 = fConst12 + fSlow78;
		float fSlow80 = 0.0005590909f * (fSlow39 / fSlow25);
		float fSlow81 = 0.01f * static_cast<float>(fHslider9);
		float fSlow82 = std::pow(1e+01f, -(5.6818182e-05f * (((fSlow81 + static_cast<float>(fEntry14) * (-1.0f - fSlow81)) * (((iSlow32) ? 1.15f : 0.9f) * (0.04f * (fSlow24 + -38.0f) + 6.0f) * (0.3f * fSlow34 + 1.0f) + -6e+01f) + 6e+01f) / fSlow25)));
		float fSlow83 = std::pow(1e+01f, -(5.6818182e-05f * ((9e+02f * DSP_Guitar_faustpower2_f(fSlow33) + 1.5e+03f * static_cast<float>(fEntry15)) / fSlow25)));
		float fSlow84 = fSlow82 * fSlow83;
		float fSlow85 = std::exp(-(std::exp(std::max<float>(0.01f * static_cast<float>(fHslider8), static_cast<float>(fButton4)) * (std::log(std::max<float>(1e-06f, -(std::log(fSlow84)))) + 0.36651292f) + -0.36651292f)));
		float fSlow86 = fSlow84 - fSlow85;
		float fSlow87 = static_cast<float>(fButton5);
		int iSlow88 = fSlow87 > 0.5f;
		float fSlow89 = static_cast<float>(iSlow88) * fSlow82 * fSlow83;
		float fSlow90 = 0.005f * fSlow39;
		float fSlow91 = 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.004f, 0.0011363636f / fSlow25));
		float fSlow92 = 0.00013079545f / fSlow25;
		float fSlow93 = fSlow78 - fConst12;
		float fSlow94 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fSlow76));
		float fSlow95 = fConst40 * fSlow94;
		float fSlow96 = fConst14 * ((fConst12 + fSlow95) / fSlow77);
		float fSlow97 = fSlow95 - fConst12;
		float fSlow98 = fConst14 / fSlow77;
		float fSlow99 = fConst9 / fSlow94;
		float fSlow100 = 0.8f * fSlow68;
		float fSlow101 = fSlow100 + 0.3f;
		float fSlow102 = 0.02f * (fSlow68 + 1.0f);
		float fSlow103 = fSlow100 + 0.2f;
		float fSlow104 = 0.3f * fSlow103 + 0.1f;
		float fSlow105 = std::pow(1e+01f, -(0.0075f * std::min<float>(2e+01f, std::max<float>(0.0f, fSlow24 + -6e+01f))));
		float fSlow106 = fSlow31 * fSlow105;
		float fSlow107 = static_cast<float>(fHslider10) * fSlow30;
		float fSlow108 = fSlow103 * std::pow(1e+01f, 0.001f * fSlow39 * static_cast<float>(fEntry16)) * (1.0f - 0.0018f * fSlow107);
		float fSlow109 = static_cast<float>(fHslider11) * std::pow(fSlow68, 1.5f);
		float fSlow110 = (0.9f - 0.0065f * fSlow109) * (0.004f * fSlow39 * static_cast<float>(fEntry17) + 1.0f);
		float fSlow111 = 0.9f * (std::pow(0.18727273f / fSlow25, 0.85f) / fSlow110);
		float fSlow112 = 1.0f / std::tan(fConst3 * fSlow25);
		float fSlow113 = 1.0f / (fSlow112 + 1.0f);
		float fSlow114 = 1.0f - fSlow112;
		float fSlow115 = std::max<float>(1.0f, fConst42 * fSlow110);
		float fSlow116 = 1.0f / fSlow115;
		float fSlow117 = 1.0f / std::max<float>(1.0f, fConst35 * fSlow110);
		float fSlow118 = 1.0f / std::tan(fConst4 * (1.0f - 0.6f * fSlow33) * (26.0f * fSlow107 + 6e+03f) * (0.0035f * fSlow39 * static_cast<float>(fEntry18) + 1.0f));
		float fSlow119 = 1.0f / (fSlow118 + 1.0f);
		float fSlow120 = 1.0f - fSlow118;
		float fSlow121 = 1.0f / std::tan(fConst4 * (3.0f * fSlow107 + 5e+02f));
		float fSlow122 = 1.0f / (fSlow121 + 1.0f);
		float fSlow123 = 1.0f - fSlow121;
		float fSlow124 = 0.004f * fSlow109 * std::pow(1e+01f, 0.002f * fSlow39 * static_cast<float>(fEntry19));
		float fSlow125 = 5e-05f * DSP_Guitar_faustpower2_f(fSlow39) * std::min<float>(1.0f, 0.75f / fSlow25);
		float fSlow126 = std::sqrt(1.0f - fSlow125);
		int iSlow127 = faust_wrap_mul(61, static_cast<int>(fSlow20));
		float fSlow128 = std::sqrt(fSlow125);
		float fSlow129 = 1.0f / std::max<float>(1.0f, fConst35 * (0.06f * fSlow109 + 2.0f) * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow107));
		float fSlow130 = 0.5f * fSlow108 * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fSlow68));
		float fSlow131 = 0.03f * static_cast<float>(fHslider12);
		float fSlow132 = 1.5f - fSlow131;
		int iSlow133 = static_cast<int>(fSlow27);
		int iSlow134 = std::min<int>(513, std::max<int>(0, iSlow133));
		float fSlow135 = fSlow27 - fSlow28;
		int iSlow136 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow133, 1)));
		float fSlow137 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow138 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow21), fSlow26);
		float fSlow139 = std::floor(fSlow138);
		float fSlow140 = fSlow139 + (1.0f - fSlow138);
		int iSlow141 = static_cast<int>(fSlow138);
		int iSlow142 = std::min<int>(513, std::max<int>(0, iSlow141));
		float fSlow143 = fSlow138 - fSlow139;
		int iSlow144 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow141, 1)));
		float fSlow145 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow146 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow147 = std::floor(fSlow146);
		float fSlow148 = fSlow147 + (1.0f - fSlow146);
		int iSlow149 = static_cast<int>(fSlow146);
		int iSlow150 = std::min<int>(513, std::max<int>(0, iSlow149));
		float fSlow151 = fSlow146 - fSlow147;
		int iSlow152 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow149, 1)));
		float fSlow153 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow154 = std::floor(fSlow153);
		float fSlow155 = fSlow154 + (1.0f - fSlow153);
		int iSlow156 = static_cast<int>(fSlow153);
		int iSlow157 = std::min<int>(513, std::max<int>(0, iSlow156));
		float fSlow158 = fSlow153 - fSlow154;
		int iSlow159 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow156, 1)));
		float fSlow160 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow161 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec1[0] = fSlow22;
			fVec2[0] = fSlow41;
			float fTemp1 = static_cast<float>(fSlow41 <= fVec2[1]);
			fRec24[0] = fSlow40 * (1.0f - fConst28 * fTemp1) + fConst28 * fTemp1 * fRec24[1];
			fRec25[0] = fSlow56 * (1.0f - fConst29 * fTemp1) + fConst29 * fTemp1 * fRec25[1];
			float fTemp2 = 1.0f - fConst32 * fTemp1;
			fRec27[0] = fSlow57 * fTemp2 + fConst32 * fTemp1 * fRec27[1];
			fRec29[0] = fSlow58 * fTemp2 + fConst32 * fTemp1 * fRec29[1];
			fRec30[0] = fSlow59 * fTemp2 + fConst32 * fTemp1 * fRec30[1];
			float fTemp3 = 0.012f * std::max<float>(fRec29[0], fRec30[0]);
			int iTemp4 = std::fabs(fTemp3) < 1.1920929e-07f;
			float fTemp5 = fTemp1 * ((iTemp4) ? 0.0f : std::exp(-(fConst33 / ((iTemp4) ? 1.0f : fTemp3))));
			fRec31[0] = fRec31[1] + std::max<float>(-fSlow61, std::min<float>(fSlow61, fSlow22 - fRec31[1]));
			fRec28[0] = (1.0f - fTemp5) * fRec31[0] + fTemp5 * fRec28[1];
			fVec3[0] = fSlow64;
			float fTemp6 = ((fSlow64 > fVec3[1]) ? fSlow64 : 0.0f);
			fVec4[0] = fTemp6;
			int iTemp7 = fTemp6 > fVec4[1];
			fRec32[0] = fSlow63 + fRec32[1] * static_cast<float>(iTemp7 == 0);
			float fTemp8 = fRec28[0] + fConst33 * fRec32[0];
			fRec33[0] = fSlow65 * fTemp2 + fConst32 * fTemp1 * fRec33[1];
			float fTemp9 = std::floor(fTemp8);
			float fTemp10 = fTemp8 - fTemp9;
			float fTemp11 = 1.0f - fConst34 * fTemp1;
			fRec34[0] = fSlow66 * fTemp11 + fConst34 * fTemp1 * fRec34[1];
			float fTemp12 = fRec27[0] + fTemp8 + fRec33[0] * (fTemp9 + ((fTemp10 < 0.4125f) ? 0.0f : ((fTemp10 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp9 + fTemp8) : 1.0f)) - fTemp8) + fRec34[0];
			fVec5[0] = fTemp12;
			fRec26[0] = (1.0f - fConst31 * fTemp1) * std::min<float>(88.0f, std::max<float>(38.0f, fTemp12)) + fConst31 * fTemp1 * fRec26[1];
			int iTemp13 = ((iSlow70) ? iTemp7 : 0);
			iVec6[0] = iTemp13;
			int iTemp14 = iTemp13 > iVec6[1];
			iVec7[0] = iTemp14;
			iRec35[0] = faust_wrap_add(iTemp14, faust_wrap_mul(faust_wrap_add(iRec35[1], iRec35[1] > 0), iTemp13 <= iVec6[1]));
			float fTemp15 = static_cast<float>(iRec35[0]);
			fRec36[0] = fSlow71 * fTemp11 + fConst34 * fTemp1 * fRec36[1];
			float fTemp16 = std::pow(2.0f, 0.083333336f * (-69.0f + fRec26[0] + fSlow39 * (fSlow67 + fSlow69 * std::max<float>(0.0f, std::min<float>(fConst37 * fTemp15, 1.0f + fConst38 * (fConst36 - fTemp15)))))) * std::pow(2.0f, 0.083333336f * fRec36[0]);
			float fTemp17 = fRec24[0] + 2.0f * ((1.0f - DSP_Guitar_faustpower2_f(fRec25[0])) / (1.0f + fRec25[0] * (fRec25[0] - 2.0f * std::cos(fConst30 * fTemp16))));
			float fTemp18 = fConst27 / fTemp16;
			float fTemp19 = fSlow72 - fTemp17 + fTemp18;
			float fTemp20 = fTemp17 + std::floor(fTemp19);
			float fTemp21 = fSlow37 - fTemp20 + fTemp18;
			float fTemp22 = fSlow73 - fTemp20 + fTemp18;
			float fTemp23 = fSlow74 - fTemp20 + fTemp18;
			int iTemp24 = static_cast<int>(fTemp19);
			int iTemp25 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, iTemp24)))));
			float fTemp26 = fSlow75 - fTemp20 + fTemp18;
			float fTemp27 = fSlow38 - fTemp20 + fTemp18;
			int iTemp28 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp24))))));
			float fTemp29 = fTemp27 * fTemp26;
			int iTemp30 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp24))))));
			float fTemp31 = fTemp29 * fTemp23;
			int iTemp32 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp24))))));
			float fTemp33 = fTemp31 * fTemp22;
			int iTemp34 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp24))))));
			fRec6[0] = fTemp21 * (fTemp22 * (fTemp23 * (0.041666668f * fRec12[(faust_wrap_sub(IOTA0, iTemp25)) & 4095] * fTemp26 - 0.16666667f * fTemp27 * fRec12[(faust_wrap_sub(IOTA0, iTemp28)) & 4095]) + 0.25f * fTemp29 * fRec12[(faust_wrap_sub(IOTA0, iTemp30)) & 4095]) - 0.16666667f * fTemp31 * fRec12[(faust_wrap_sub(IOTA0, iTemp32)) & 4095]) + 0.041666668f * fTemp33 * fRec12[(faust_wrap_sub(IOTA0, iTemp34)) & 4095];
			float fTemp35 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec22[1]));
			fRec38[0] = fSlow87 * fTemp2 + fConst32 * fTemp1 * fRec38[1];
			float fTemp36 = fSlow86 * fRec38[0];
			float fTemp37 = fSlow85 + fTemp36;
			fVec8[0] = fTemp37;
			float fTemp38 = ((fTemp37 != fVec8[1]) ? fConst41 : -1.0f + fRec39[1]);
			fRec39[0] = fTemp38;
			fRec37[0] = ((fTemp38 > 0.0f) ? fRec37[1] + (fSlow85 - fRec37[1] + fTemp36) / fTemp38 : fTemp37);
			float fTemp39 = std::max<float>(fRec37[0], fSlow89);
			float fTemp40 = 1.0f - fSlow90 * std::max<float>(0.0f, std::min<float>(fConst44 * fTemp15, 1.0f + fSlow91 * (fConst43 - fTemp15)));
			float fTemp41 = 1.0f - fSlow92 * std::min<float>(6e+01f, 0.5f * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp12 - fVec5[1])));
			float fTemp42 = fTemp35 * (1.0f - fSlow80 * DSP_Guitar_faustpower2_f(fTemp35)) * fTemp39 * fTemp40 * fTemp41;
			fVec9[0] = fTemp42;
			fRec7[0] = -(fConst22 * (fSlow79 * fTemp42 + fSlow93 * fVec9[1] + fConst23 * fRec7[1]));
			fRec8[0] = fRec10[1];
			fVec10[0] = fSlow98 * fRec7[0];
			fRec9[0] = -(fConst16 * (fConst17 * fRec9[1] - (fSlow96 * fRec7[0] + fSlow97 * fVec10[1])));
			float fTemp43 = -1.499995f + fRec24[0];
			float fTemp44 = std::floor(fTemp43);
			float fTemp45 = -4.0f - fTemp44 + fRec24[0];
			float fTemp46 = -3.0f - fTemp44 + fRec24[0];
			float fTemp47 = -2.0f - fTemp44 + fRec24[0];
			int iTemp48 = static_cast<int>(fTemp43);
			int iTemp49 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, iTemp48)))));
			float fTemp50 = -1.0f - fTemp44 + fRec24[0];
			float fTemp51 = fRec24[0] - fTemp44;
			int iTemp52 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp48))))));
			float fTemp53 = fTemp51 * fTemp50;
			int iTemp54 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp48))))));
			float fTemp55 = fTemp53 * fTemp47;
			int iTemp56 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp48))))));
			float fTemp57 = fTemp55 * fTemp46;
			int iTemp58 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst39, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp48))))));
			fRec10[0] = fTemp45 * (fTemp46 * (fTemp47 * (0.041666668f * fRec23[(faust_wrap_sub(IOTA0, iTemp49)) & 4095] * fTemp50 - 0.16666667f * fTemp51 * fRec23[(faust_wrap_sub(IOTA0, iTemp52)) & 4095]) + 0.25f * fTemp53 * fRec23[(faust_wrap_sub(IOTA0, iTemp54)) & 4095]) - 0.16666667f * fTemp55 * fRec23[(faust_wrap_sub(IOTA0, iTemp56)) & 4095]) + 0.041666668f * fTemp57 * fRec23[(faust_wrap_sub(IOTA0, iTemp58)) & 4095];
			float fTemp59 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec8[1]));
			float fTemp60 = fTemp39 * fTemp40 * fTemp41 * fTemp59 * (1.0f - fSlow80 * DSP_Guitar_faustpower2_f(fTemp59));
			fVec11[0] = fTemp60;
			fRec11[0] = -(fConst22 * (fSlow79 * fTemp60 + fSlow93 * fVec11[1] + fConst23 * fRec11[1]));
			fRec12[IOTA0 & 4095] = fSlow99 * fRec9[0];
			fVec12[0] = fSlow98 * fRec11[0];
			fRec13[0] = -(fConst16 * (fConst17 * fRec13[1] - (fSlow96 * fRec11[0] + fSlow97 * fVec12[1])));
			float fTemp61 = fSlow99 * fRec13[0];
			fVec13[0] = fTemp61;
			fRec14[0] = fVec13[1] + fRec25[0] * (fRec14[1] - fTemp61);
			fRec15[0] = fRec14[1] + fRec25[0] * (fRec15[1] - fRec14[0]);
			fRec16[0] = fRec15[1] + fRec25[0] * (fRec16[1] - fRec15[0]);
			fRec17[0] = fRec16[1] + fRec25[0] * (fRec17[1] - fRec16[0]);
			fRec18[IOTA0 & 4095] = fRec17[0];
			int iTemp62 = faust_wrap_sub(1, iTemp13);
			int iTemp63 = faust_wrap_mul(iSlow88, faust_wrap_mul((fSlow22 != fVec1[1]) * (fRec29[0] > 0.5f), iTemp62));
			iVec14[0] = iTemp63;
			fVec15[0] = fTemp45 * (fTemp46 * (fTemp47 * (0.041666668f * fTemp50 * fRec18[(faust_wrap_sub(IOTA0, iTemp49)) & 4095] - 0.16666667f * fTemp51 * fRec18[(faust_wrap_sub(IOTA0, iTemp52)) & 4095]) + 0.25f * fTemp53 * fRec18[(faust_wrap_sub(IOTA0, iTemp54)) & 4095]) - 0.16666667f * fTemp55 * fRec18[(faust_wrap_sub(IOTA0, iTemp56)) & 4095]) + 0.041666668f * fTemp57 * fRec18[(faust_wrap_sub(IOTA0, iTemp58)) & 4095];
			float fTemp64 = fRec6[1] + fVec15[1];
			int iTemp65 = faust_wrap_add(-1, faust_wrap_mul(2, fTemp64 >= 0.0f));
			iRec19[0] = ((iTemp63) ? iTemp65 : iRec19[1]);
			float fTemp66 = std::fabs(fTemp64);
			fRec20[0] = std::max<float>(fTemp66, fConst34 * fRec20[1] + fConst45 * fTemp66);
			float fTemp67 = 3.0f * fRec20[0];
			fRec21[0] = ((iTemp13) ? std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow101 - fTemp67))) : fRec21[1]);
			float fTemp68 = std::floor(0.5f + fRec31[0]);
			fVec16[0] = fTemp68;
			int iTemp69 = faust_wrap_mul(iSlow60, fTemp68 != fVec16[1]);
			iVec17[0] = iTemp69;
			iRec40[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec40[1], iRec40[1] > 0), iTemp69 <= iVec17[1]), iTemp69 > iVec17[1]);
			float fTemp70 = static_cast<float>(iRec40[0]);
			float fTemp71 = 0.006f * std::max<float>(0.0f, std::min<float>(fConst48 * fTemp70, 1.0f + fConst49 * (fConst47 - fTemp70))) * static_cast<float>(iTemp65);
			iRec41[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec41[1], iRec41[1] > 0), iTemp63 <= iVec14[1]), iTemp63 > iVec14[1]);
			float fTemp72 = static_cast<float>(iRec41[0]);
			float fTemp73 = fSlow102 * std::max<float>(0.0f, std::min<float>(fConst44 * fTemp72, 1.0f + fConst50 * (fConst43 - fTemp72))) * static_cast<float>(iRec19[0]) * std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow104 - fTemp67)));
			float fTemp74 = std::max<float>(0.0f, std::min<float>(fSlow116 * fTemp15, 1.0f + fSlow117 * (fSlow115 - fTemp15)));
			fVec18[0] = fTemp74;
			fRec42[0] = -(fSlow113 * (fSlow114 * fRec42[1] - (fTemp74 + fVec18[1])));
			int iTemp75 = (faust_wrap_sub(1, iVec0[1])) | iTemp14;
			float fTemp76 = ((iTemp75) ? 0.0f : fRec44[1] + fConst51 * fTemp16);
			fRec44[0] = fTemp76 - std::floor(fTemp76);
			float fTemp77 = ((iTemp75) ? 0.0f : fRec45[1] + fConst52 * fTemp16);
			fRec45[0] = fTemp77 - std::floor(fTemp77);
			float fTemp78 = ((iTemp75) ? 0.0f : fRec46[1] + fConst53 * fTemp16);
			fRec46[0] = fTemp78 - std::floor(fTemp78);
			float fTemp79 = ((iTemp75) ? 0.0f : fRec47[1] + fConst54 * fTemp16);
			fRec47[0] = fTemp79 - std::floor(fTemp79);
			int iTemp80 = iTemp14 > iVec7[1];
			iVec20[0] = iTemp80;
			iRec48[0] = faust_wrap_add(iTemp80, faust_wrap_mul(faust_wrap_add(iRec48[1], iRec48[1] > 0), iTemp14 <= iVec7[1]));
			float fTemp81 = static_cast<float>(iRec48[0]);
			float fTemp82 = std::max<float>(0.0f, std::min<float>(fTemp81, 1.0f + fConst48 * (1.0f - fTemp81)));
			float fTemp83 = std::max<float>(std::min<float>(0.0005681818f / fTemp16, 0.002f), 0.00015f);
			float fTemp84 = fConst0 * fTemp83;
			fRec50[0] = ((iTemp80 > 0) ? fTemp84 : std::max<float>(0.0f, -1.0f + fRec50[1]));
			iRec51[0] = (iTemp80 > iVec20[1]) + faust_wrap_mul(faust_wrap_add(iRec51[1], iRec51[1] > 0), iTemp80 <= iVec20[1]);
			float fTemp85 = static_cast<float>(iRec51[0]);
			float fTemp86 = std::max<float>(1.0f, fTemp84);
			float fTemp87 = std::max<float>(0.0f, std::min<float>(fTemp85 / fTemp86, 1.0f + (fTemp86 - fTemp85) / std::max<float>(1.0f, fConst55 / fTemp16)));
			fVec21[0] = fTemp87;
			fRec52[0] = ((iTemp80) ? fVec21[1] : fRec52[1]);
			float fTemp88 = (((fConst33 * (fRec50[0] / fTemp83)) > 0.0f) ? fTemp87 + fConst33 * (fRec50[0] * (fRec52[0] - fTemp87) / fTemp83) : fTemp87);
			fVec22[0] = fTemp88;
			fRec49[0] = ((iTemp14) ? 0.33333334f * fVec22[1] : fRec49[1]);
			fRec53[0] = ((iTemp14) ? 0.33333334f * (fVec22[1] - fVec22[2]) : fRec53[1]);
			float fTemp89 = 1.0f - fTemp82;
			float fTemp90 = fTemp82 * (fRec49[0] + fConst46 * fRec53[0] * fTemp89);
			float fTemp91 = fSlow111 * fRec42[0] + 0.10948905f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec44[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec45[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec46[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec47[0])]) * (fTemp90 + fTemp89 * (0.33333334f * fTemp88 - fTemp90));
			iRec61[0] = std::min<int>(4095, faust_wrap_add(1, faust_wrap_mul(iTemp62, iRec61[1])));
			iRec64[0] = faust_wrap_add(1, iRec64[1]);
			iRec65[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec65[1]));
			fRec63[0] = (((iRec64[1] % iConst60) == 0) ? 4.656613e-10f * static_cast<float>(iRec65[0]) : fRec63[1]);
			float fTemp93 = ((fRec63[0] != fRec63[1]) ? fConst59 : -1.0f + fRec66[1]);
			fRec66[0] = fTemp93;
			fRec62[0] = ((fTemp93 > 0.0f) ? fRec62[1] + (fRec63[0] - fRec62[1]) / fTemp93 : fRec63[0]);
			fRec67[0] = ((iTemp14 > 0) ? fConst46 : std::max<float>(0.0f, -1.0f + fRec67[1]));
			float fTemp94 = std::max<float>(0.0f, std::min<float>(fConst48 * fTemp81, 1.0f + fSlow129 * (fConst47 - fTemp81)));
			fVec23[0] = fTemp94;
			fRec68[0] = ((iTemp14) ? fVec23[1] : fRec68[1]);
			float fTemp95 = fSlow124 * (fSlow126 * ftbl1DSP_GuitarSIG1[(faust_wrap_add(iSlow127, iRec61[0])) & 8191] + fSlow128 * fRec62[0]) * (((fConst61 * fRec67[0]) > 0.0f) ? fTemp94 + fConst61 * fRec67[0] * (fRec68[0] - fTemp94) : fTemp94);
			fVec24[0] = fTemp95;
			fRec55[0] = -(fSlow122 * (fSlow123 * fRec55[1] - fSlow121 * (fTemp95 - fVec24[1])));
			fRec54[0] = -(fSlow119 * (fSlow120 * fRec54[1] - (fRec55[1] + fRec55[0])));
			float fTemp96 = 1.0f - fRec29[0];
			float fTemp97 = fSlow108 * fTemp91 + fRec54[0] * fTemp96;
			float fTemp98 = fSlow106 * fRec21[0] * fTemp97;
			float fTemp99 = fTemp0 + fTemp71 + fTemp73 + fVec15[1] + fTemp98;
			fVec25[IOTA0 & 4095] = fTemp99;
			fRec22[0] = fTemp21 * (fTemp22 * (fTemp23 * (0.041666668f * fTemp26 * fVec25[(faust_wrap_sub(IOTA0, iTemp25)) & 4095] - 0.16666667f * fTemp27 * fVec25[(faust_wrap_sub(IOTA0, iTemp28)) & 4095]) + 0.25f * fTemp29 * fVec25[(faust_wrap_sub(IOTA0, iTemp30)) & 4095]) - 0.16666667f * fTemp31 * fVec25[(faust_wrap_sub(IOTA0, iTemp32)) & 4095]) + 0.041666668f * fTemp33 * fVec25[(faust_wrap_sub(IOTA0, iTemp34)) & 4095];
			fRec23[IOTA0 & 4095] = fTemp0 + fTemp71 + fTemp73 + fRec6[1] + fTemp98;
			fRec69[0] = fSlow33 * fTemp2 + fConst32 * fTemp1 * fRec69[1];
			float fTemp100 = fSlow31 * fRec21[0] * (fSlow105 * fTemp97 + fSlow130 * fTemp91 * fTemp96 * (fSlow131 + fSlow132 * fRec69[0])) + fTemp71 + fRec6[1] + fTemp73;
			float fTemp101 = fTemp0 + fTemp100;
			fVec26[IOTA0 & 1023] = fTemp101;
			float fTemp102 = fSlow19 * (fTemp0 - (fSlow29 * fVec26[(faust_wrap_sub(IOTA0, iSlow134)) & 1023] + fSlow135 * fVec26[(faust_wrap_sub(IOTA0, iSlow136)) & 1023]) + fTemp100) + fSlow137 * (fTemp0 - (fSlow140 * fVec26[(faust_wrap_sub(IOTA0, iSlow142)) & 1023] + fSlow143 * fVec26[(faust_wrap_sub(IOTA0, iSlow144)) & 1023]) + fTemp100) + fSlow145 * (fTemp0 - (fSlow148 * fVec26[(faust_wrap_sub(IOTA0, iSlow150)) & 1023] + fSlow151 * fVec26[(faust_wrap_sub(IOTA0, iSlow152)) & 1023]) + fTemp100 + fTemp0 - (fSlow155 * fVec26[(faust_wrap_sub(IOTA0, iSlow157)) & 1023] + fSlow158 * fVec26[(faust_wrap_sub(IOTA0, iSlow159)) & 1023]) + fTemp100);
			fVec27[0] = fTemp102;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp102 + fConst62 * fVec27[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst63 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow160 * fRec2[2] + fSlow161 * fRec2[1]);
			float fTemp103 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec28[0] = fTemp103;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp103 + fVec28[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst64 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			output1[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec27[1] = fRec27[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec28[1] = fRec28[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fVec5[1] = fVec5[0];
			fRec26[1] = fRec26[0];
			iVec6[1] = iVec6[0];
			iVec7[1] = iVec7[0];
			iRec35[1] = iRec35[0];
			fRec36[1] = fRec36[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec6[1] = fRec6[0];
			fRec38[1] = fRec38[0];
			fVec8[1] = fVec8[0];
			fRec39[1] = fRec39[0];
			fRec37[1] = fRec37[0];
			fVec9[1] = fVec9[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fVec10[1] = fVec10[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec11[1] = fVec11[0];
			fRec11[1] = fRec11[0];
			fVec12[1] = fVec12[0];
			fRec13[1] = fRec13[0];
			fVec13[1] = fVec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			iVec14[1] = iVec14[0];
			fVec15[1] = fVec15[0];
			iRec19[1] = iRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fVec16[1] = fVec16[0];
			iVec17[1] = iVec17[0];
			iRec40[1] = iRec40[0];
			iRec41[1] = iRec41[0];
			fVec18[1] = fVec18[0];
			fRec42[1] = fRec42[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			iVec20[1] = iVec20[0];
			iRec48[1] = iRec48[0];
			fRec50[1] = fRec50[0];
			iRec51[1] = iRec51[0];
			fVec21[1] = fVec21[0];
			fRec52[1] = fRec52[0];
			fVec22[2] = fVec22[1];
			fVec22[1] = fVec22[0];
			fRec49[1] = fRec49[0];
			fRec53[1] = fRec53[0];
			iRec61[1] = iRec61[0];
			iRec64[1] = iRec64[0];
			iRec65[1] = iRec65[0];
			fRec63[1] = fRec63[0];
			fRec66[1] = fRec66[0];
			fRec62[1] = fRec62[0];
			fRec67[1] = fRec67[0];
			fVec23[1] = fVec23[0];
			fRec68[1] = fRec68[0];
			fVec24[1] = fVec24[0];
			fRec55[1] = fRec55[0];
			fRec54[1] = fRec54[0];
			fRec22[1] = fRec22[0];
			fRec69[1] = fRec69[0];
			fVec27[1] = fVec27[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec28[1] = fVec28[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
