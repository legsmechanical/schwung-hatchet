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
	
	int iVec14[2];
	int iRec35[2];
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
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			iVec14[l41] = 0;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			iRec35[l42] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec14[0] = 1;
			iRec35[0] = (faust_wrap_add(iVec14[1], iRec35[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec35[0]));
			iVec14[1] = iVec14[0];
			iRec35[1] = iRec35[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

class DSP_GuitarSIG1 {
	
  private:
	
	int iRec50[2];
	int fSampleRate;
	float fConst53;
	float fConst54;
	int iConst55;
	int iRec51[2];
	float fRec49[2];
	float fRec52[2];
	float fRec48[2];
	
  public:
	
	int getNumInputsDSP_GuitarSIG1() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG1() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst53 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst54 = fConst53 / std::min<float>(std::min<float>(4.8e+04f, fConst53), fConst53);
		iConst55 = static_cast<int>(fConst54);
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			iRec50[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iRec51[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec49[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec52[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec48[l60] = 0.0f;
		}
	}
	
	void fillDSP_GuitarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iRec50[0] = faust_wrap_add(1, iRec50[1]);
			iRec51[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec51[1]));
			fRec49[0] = (((iRec50[1] % iConst55) == 0) ? 4.656613e-10f * static_cast<float>(iRec51[0]) : fRec49[1]);
			float fTemp82 = ((fRec49[0] != fRec49[1]) ? fConst54 : -1.0f + fRec52[1]);
			fRec52[0] = fTemp82;
			fRec48[0] = ((fTemp82 > 0.0f) ? fRec48[1] + (fRec49[0] - fRec48[1]) / fTemp82 : fRec49[0]);
			table[i2] = fRec48[0];
			iRec50[1] = iRec50[0];
			iRec51[1] = iRec51[0];
			fRec49[1] = fRec49[0];
			fRec52[1] = fRec52[0];
			fRec48[1] = fRec48[0];
		}
	}

};

static DSP_GuitarSIG1* newDSP_GuitarSIG1() { return (DSP_GuitarSIG1*)new DSP_GuitarSIG1(); }
static void deleteDSP_GuitarSIG1(DSP_GuitarSIG1* dsp) { delete dsp; }

static float DSP_Guitar_faustpower2_f(float value) {
	return value * value;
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fButton0;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT fButton1;
	float fConst29;
	FAUSTFLOAT fButton2;
	float fVec2[2];
	float fRec21[2];
	float fVec3[2];
	float fConst30;
	float fRec22[2];
	float fRec20[2];
	float fConst31;
	float fConst32;
	float fConst33;
	FAUSTFLOAT fEntry8;
	float fVec4[2];
	float fVec5[2];
	int iVec6[2];
	int iVec7[2];
	int iRec23[2];
	float fVec8[2];
	float fRec6[2];
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fEntry9;
	float fConst34;
	float fRec24[2];
	int IOTA0;
	float fConst35;
	float fRec7[2];
	float fRec8[2];
	float fConst36;
	FAUSTFLOAT fEntry10;
	FAUSTFLOAT fHslider7;
	float fRec26[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fButton3;
	float fRec28[2];
	FAUSTFLOAT fButton4;
	float fRec29[2];
	float fConst37;
	float fRec27[2];
	FAUSTFLOAT fEntry11;
	FAUSTFLOAT fEntry12;
	float fRec30[2];
	FAUSTFLOAT fButton5;
	float fRec31[2];
	FAUSTFLOAT fEntry13;
	float fConst38;
	float fRec32[2];
	float fRec25[2];
	FAUSTFLOAT fEntry14;
	FAUSTFLOAT fEntry15;
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst42;
	FAUSTFLOAT fHslider9;
	float fRec33[2];
	float fRec9[2];
	float fVec9[2];
	float fRec10[2];
	float fVec10[2];
	float fRec11[2];
	float fVec11[2];
	float fRec12[2];
	float fRec13[4096];
	float fRec14[4096];
	float fVec12[2];
	float fConst43;
	float fRec15[2];
	int iVec13[2];
	int iRec16[2];
	float fRec17[2];
	int iRec34[2];
	float fConst44;
	FAUSTFLOAT fEntry16;
	float fConst45;
	float fRec36[2];
	float fConst46;
	float fRec37[2];
	float fConst47;
	float fRec38[2];
	float fConst48;
	float fRec39[2];
	int iVec15[2];
	int iRec40[2];
	float fConst49;
	float fConst50;
	float fConst51;
	FAUSTFLOAT fHslider10;
	float fRec42[2];
	int iRec43[2];
	float fConst52;
	float fVec16[2];
	float fRec44[2];
	float fVec17[3];
	float fRec41[2];
	float fRec45[2];
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fEntry17;
	FAUSTFLOAT fEntry18;
	FAUSTFLOAT fEntry19;
	int iRec53[2];
	int iRec56[2];
	float fConst56;
	int iConst57;
	int iRec57[2];
	float fRec55[2];
	float fRec58[2];
	float fRec54[2];
	float fConst58;
	float fRec59[2];
	float fVec18[2];
	float fRec60[2];
	float fVec19[2];
	float fRec47[2];
	float fRec46[2];
	float fVec20[4096];
	float fRec18[2];
	float fRec19[4096];
	FAUSTFLOAT fHslider12;
	float fRec61[2];
	float fVec21[1024];
	float fVec22[2];
	float fConst59;
	float fRec5[2];
	float fConst60;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec23[2];
	float fRec1[2];
	float fConst61;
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
		fConst28 = 12566.371f / fConst14;
		fConst29 = std::exp(-(1e+03f / fConst0));
		fConst30 = 0.002f * fConst0;
		fConst31 = 0.0003f * fConst0;
		fConst32 = std::max<float>(1.0f, fConst31);
		fConst33 = 1.0f / fConst32;
		fConst34 = std::exp(-(333.33334f / fConst0));
		fConst35 = 0.013620974f * fConst0;
		fConst36 = std::exp(-(5e+02f / fConst0));
		fConst37 = 1.0f / fConst0;
		fConst38 = std::exp(-(1e+02f / fConst0));
		fConst39 = 0.001f * fConst0;
		fConst40 = std::max<float>(1.0f, fConst39);
		fConst41 = 1.0f / fConst40;
		fConst42 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst43 = 1.0f - fConst38;
		fConst44 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst45 = 4.4e+02f / fConst0;
		fConst46 = 8.8e+02f / fConst0;
		fConst47 = 1.32e+03f / fConst0;
		fConst48 = 1.76e+03f / fConst0;
		fConst49 = 0.0002f * fConst0;
		fConst50 = std::max<float>(1.0f, fConst49);
		fConst51 = 1.0f / fConst50;
		fConst52 = 0.0045454544f * fConst0;
		fConst56 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst57 = static_cast<int>(fConst56);
		fConst58 = 5e+03f / fConst0;
		fConst59 = fConst24 - fConst12;
		fConst60 = fConst20 - fConst12;
		fConst61 = 1.0f - fConst1;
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
		fHslider3 = static_cast<FAUSTFLOAT>(6e+01f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(35.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry13 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry14 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry15 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.0f);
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
			fRec21[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fVec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec20[l6] = 0.0f;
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
			iRec23[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fVec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec24[l14] = 0.0f;
		}
		IOTA0 = 0;
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec26[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec28[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec29[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec27[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec30[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec31[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec32[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec25[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec33[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fVec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec10[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec11[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fVec11[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec12[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 4096; l33 = faust_wrap_add(l33, 1)) {
			fRec13[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 4096; l34 = faust_wrap_add(l34, 1)) {
			fRec14[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec15[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			iVec13[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			iRec16[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec17[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			iRec34[l40] = 0;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec36[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec37[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec38[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec39[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			iVec15[l47] = 0;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			iRec40[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec42[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			iRec43[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fVec16[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec44[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 3; l53 = faust_wrap_add(l53, 1)) {
			fVec17[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec41[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec45[l55] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			iRec53[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			iRec56[l62] = 0;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			iRec57[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec55[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec58[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec54[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec59[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fVec18[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec60[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fVec19[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec47[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec46[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 4096; l73 = faust_wrap_add(l73, 1)) {
			fVec20[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec18[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 4096; l75 = faust_wrap_add(l75, 1)) {
			fRec19[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec61[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 1024; l77 = faust_wrap_add(l77, 1)) {
			fVec21[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fVec22[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec5[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec4[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec3[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 3; l82 = faust_wrap_add(l82, 1)) {
			fRec2[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fVec23[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec1[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec0[l85] = 0.0f;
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
		ui_interface->addNumEntry("Aftertouch", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Frets", &fButton5);
		ui_interface->addButton("Articulation_Glide", &fButton4);
		ui_interface->addButton("Articulation_Legato", &fButton3);
		ui_interface->addNumEntry("Articulation_Mute", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("Articulation_Ring", &fButton0);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Dead", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider3, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider6, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Rnd_0", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_1", &fEntry16, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_2", &fEntry19, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_3", &fEntry18, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_4", &fEntry14, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_5", &fEntry17, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("String_Open", &fEntry1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry13, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton2);
		ui_interface->declare(&fHslider5, "220", "");
		ui_interface->declare(&fHslider5, "export", "Sustain");
		ui_interface->declare(&fHslider5, "group", "Bass");
		ui_interface->declare(&fHslider5, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider5, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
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
		ui_interface->declare(&fHslider4, "270", "");
		ui_interface->declare(&fHslider4, "export", "Ring");
		ui_interface->declare(&fHslider4, "group", "Bass");
		ui_interface->declare(&fHslider4, "unit", "%");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "280", "");
		ui_interface->declare(&fHslider8, "export", "Glide Time");
		ui_interface->declare(&fHslider8, "group", "Bass");
		ui_interface->declare(&fHslider8, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider8, FAUSTFLOAT(35.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "290", "");
		ui_interface->declare(&fHslider10, "export", "Pick Depth");
		ui_interface->declare(&fHslider10, "group", "Bass");
		ui_interface->declare(&fHslider10, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Depth", &fHslider10, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider9, "310", "");
		ui_interface->declare(&fHslider9, "export", "Fine Tune");
		ui_interface->declare(&fHslider9, "group", "MIDI");
		ui_interface->declare(&fHslider9, "unit", "c");
		ui_interface->addHorizontalSlider("Fine_Tune", &fHslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider7, "320", "");
		ui_interface->declare(&fHslider7, "export", "Aftertouch Range");
		ui_interface->declare(&fHslider7, "group", "MIDI");
		ui_interface->declare(&fHslider7, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_Afterouch_range", &fHslider7, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "330", "");
		ui_interface->declare(&fHslider1, "export", "PitchWheel Range");
		ui_interface->declare(&fHslider1, "group", "MIDI");
		ui_interface->declare(&fHslider1, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_PitchWheel_range", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gain", &fEntry15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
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
		float fSlow14 = 1.0f / ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 2.0f : 1.8f) : ((iSlow11) ? 2.0f : ((iSlow12) ? 1.6f : 1.5f))) : ((iSlow5) ? ((iSlow8) ? 1.6f : ((iSlow9) ? 2.4f : 2.0f)) : ((iSlow6) ? 2.4f : ((iSlow7) ? 2.0f : 2.4f))));
		float fSlow15 = std::tan(fConst4 * static_cast<float>(((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 3100 : 3900) : ((iSlow11) ? 3300 : ((iSlow12) ? 2500 : 3300))) : ((iSlow5) ? ((iSlow8) ? 2700 : ((iSlow9) ? 4000 : 4900)) : ((iSlow6) ? 4200 : ((iSlow7) ? 4900 : 4200))))));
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
		float fSlow33 = (0.1f - 0.0006f * static_cast<float>(fHslider2)) * ((iSlow32) ? 1.3f : 0.75f) * std::min<float>(1.0f, std::pow(0.13636364f / fSlow25, 1.25f));
		float fSlow34 = std::min<float>(0.0f, std::max<float>(-1.0f, -fSlow33));
		float fSlow35 = std::tan(fConst13 * std::pow(3.25f, -fSlow34));
		float fSlow36 = fConst28 * fSlow35;
		float fSlow37 = fConst12 + fSlow36;
		float fSlow38 = static_cast<float>(fHslider3);
		float fSlow39 = 0.0005590909f * (fSlow38 / fSlow25);
		float fSlow40 = 0.01f * static_cast<float>(fHslider5);
		float fSlow41 = std::pow(1e+01f, -(5.6818182e-05f * (((fSlow40 + static_cast<float>(fEntry5) * (-1.0f - fSlow40)) * (((iSlow32) ? 1.15f : 0.9f) * (0.04f * (fSlow24 + -38.0f) + 6.0f) + -6e+01f) + 6e+01f) / fSlow25)));
		float fSlow42 = static_cast<float>(fEntry6);
		float fSlow43 = std::pow(1e+01f, -(5.6818182e-05f * ((1.7e+02f * fSlow42 + 1.5e+03f * static_cast<float>(fEntry7)) / fSlow25)));
		float fSlow44 = fSlow41 * fSlow43;
		float fSlow45 = std::exp(-(std::exp(std::max<float>(0.01f * static_cast<float>(fHslider4), static_cast<float>(fButton0)) * (std::log(std::max<float>(1e-06f, -(std::log(fSlow44)))) + 0.36651292f) + -0.36651292f)));
		float fSlow46 = fSlow44 - fSlow45;
		float fSlow47 = static_cast<float>(fButton1);
		float fSlow48 = static_cast<float>(fButton2);
		int iSlow49 = fSlow47 > 0.5f;
		float fSlow50 = static_cast<float>(iSlow49) * fSlow41 * fSlow43;
		float fSlow51 = 0.005f * fSlow38;
		int iSlow52 = (fSlow22 >= 38.0f) * (fSlow22 <= 88.0f);
		float fSlow53 = static_cast<float>(fEntry8);
		float fSlow54 = 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.004f, 0.0011363636f / fSlow25));
		float fSlow55 = fSlow36 - fConst12;
		float fSlow56 = 5.0f * fSlow33;
		float fSlow57 = -4.5f - fSlow56;
		float fSlow58 = std::min<float>(0.5f * (fSlow26 + fSlow57), std::max<float>(1.5f, fConst27 * ((0.0023f * static_cast<float>(fHslider6) + 0.07f) * (0.003f * fSlow38 * static_cast<float>(fEntry9) + 1.0f) / fSlow21)));
		float fSlow59 = -8.5f - fSlow56;
		float fSlow60 = -5.999995f - fSlow56;
		float fSlow61 = static_cast<float>(fEntry10) * static_cast<float>(fHslider7);
		float fSlow62 = 0.001f * static_cast<float>(fHslider8);
		float fSlow63 = static_cast<float>(fButton3);
		float fSlow64 = static_cast<float>(fButton4);
		float fSlow65 = static_cast<float>(fEntry11) - static_cast<float>(fEntry12);
		float fSlow66 = 48.0f * fSlow65 * static_cast<float>(((48.0f * fSlow65) != 0.0f) > 0);
		float fSlow67 = static_cast<float>(fButton5);
		float fSlow68 = fSlow23 + static_cast<float>(fEntry13);
		float fSlow69 = 0.0003f * static_cast<float>(fEntry14);
		float fSlow70 = static_cast<float>(fEntry15);
		float fSlow71 = 0.002f * DSP_Guitar_faustpower2_f(fSlow70);
		float fSlow72 = 0.01f * static_cast<float>(fHslider9);
		float fSlow73 = -7.5f - fSlow56;
		float fSlow74 = -6.5f - fSlow56;
		float fSlow75 = -5.5f - fSlow56;
		float fSlow76 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fSlow34));
		float fSlow77 = fConst28 * fSlow76;
		float fSlow78 = fConst14 * ((fConst12 + fSlow77) / fSlow35);
		float fSlow79 = fSlow77 - fConst12;
		float fSlow80 = fConst14 / fSlow35;
		float fSlow81 = fConst9 / fSlow76;
		float fSlow82 = 0.8f * fSlow70;
		float fSlow83 = fSlow82 + 0.3f;
		float fSlow84 = 0.02f * (fSlow70 + 1.0f);
		float fSlow85 = fSlow82 + 0.2f;
		float fSlow86 = 0.3f * fSlow85 + 0.1f;
		float fSlow87 = std::pow(1e+01f, 0.05f * (0.75f * std::max<float>(0.0f, fSlow24 + -82.0f) - 0.3f * std::min<float>(2e+01f, std::max<float>(0.0f, fSlow24 + -6e+01f))));
		float fSlow88 = fSlow31 * fSlow87;
		float fSlow89 = std::pow(1e+01f, 0.001f * fSlow38 * static_cast<float>(fEntry16));
		float fSlow90 = static_cast<float>(fHslider10) * fSlow30;
		float fSlow91 = 1.0f - 0.0018f * fSlow90;
		float fSlow92 = 0.33333334f * fSlow85 * fSlow91;
		float fSlow93 = 0.0012f * fSlow38 * fSlow85 * fSlow91;
		float fSlow94 = static_cast<float>(fHslider11) * std::pow(fSlow70, 1.5f);
		float fSlow95 = (1.2f - 0.009f * fSlow94) * (0.004f * fSlow38 * static_cast<float>(fEntry17) + 1.0f);
		float fSlow96 = std::max<float>(1.0f, fConst31 * fSlow95);
		float fSlow97 = 1.0f / fSlow96;
		float fSlow98 = 1.0f / std::max<float>(1.0f, fConst39 * fSlow95);
		float fSlow99 = 1.0f / std::tan(fConst4 * (26.0f * fSlow90 + 6e+03f) * (0.0035f * fSlow38 * static_cast<float>(fEntry18) + 1.0f));
		float fSlow100 = 1.0f / (fSlow99 + 1.0f);
		float fSlow101 = 1.0f - fSlow99;
		float fSlow102 = 1.0f / std::tan(fConst4 * (3.0f * fSlow90 + 5e+02f));
		float fSlow103 = 1.0f / (fSlow102 + 1.0f);
		float fSlow104 = 1.0f - fSlow102;
		float fSlow105 = 0.01f * fSlow94 * std::pow(1e+01f, 0.002f * fSlow38 * static_cast<float>(fEntry19));
		float fSlow106 = 5e-05f * DSP_Guitar_faustpower2_f(fSlow38) * std::min<float>(1.0f, 0.75f / fSlow25);
		float fSlow107 = std::sqrt(1.0f - fSlow106);
		int iSlow108 = faust_wrap_mul(61, static_cast<int>(fSlow20));
		float fSlow109 = std::sqrt(fSlow106);
		float fSlow110 = 1.0f / std::max<float>(1.0f, fConst39 * (0.06f * fSlow94 + 2.0f) * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow90));
		float fSlow111 = 0.5f * fSlow89 * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fSlow70));
		float fSlow112 = 0.03f * static_cast<float>(fHslider12);
		float fSlow113 = 1.5f - fSlow112;
		int iSlow114 = static_cast<int>(fSlow27);
		int iSlow115 = std::min<int>(513, std::max<int>(0, iSlow114));
		float fSlow116 = fSlow27 - fSlow28;
		int iSlow117 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow114, 1)));
		float fSlow118 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow119 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow21), fSlow26);
		float fSlow120 = std::floor(fSlow119);
		float fSlow121 = fSlow120 + (1.0f - fSlow119);
		int iSlow122 = static_cast<int>(fSlow119);
		int iSlow123 = std::min<int>(513, std::max<int>(0, iSlow122));
		float fSlow124 = fSlow119 - fSlow120;
		int iSlow125 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow122, 1)));
		float fSlow126 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow127 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow128 = std::floor(fSlow127);
		float fSlow129 = fSlow128 + (1.0f - fSlow127);
		int iSlow130 = static_cast<int>(fSlow127);
		int iSlow131 = std::min<int>(513, std::max<int>(0, iSlow130));
		float fSlow132 = fSlow127 - fSlow128;
		int iSlow133 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow130, 1)));
		float fSlow134 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow135 = std::floor(fSlow134);
		float fSlow136 = fSlow135 + (1.0f - fSlow134);
		int iSlow137 = static_cast<int>(fSlow134);
		int iSlow138 = std::min<int>(513, std::max<int>(0, iSlow137));
		float fSlow139 = fSlow134 - fSlow135;
		int iSlow140 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow137, 1)));
		float fSlow141 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow142 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec1[0] = fSlow22;
			float fTemp1 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec8[1]));
			fVec2[0] = fSlow48;
			float fTemp2 = static_cast<float>(fSlow48 <= fVec2[1]);
			float fTemp3 = 1.0f - fConst29 * fTemp2;
			fRec21[0] = fSlow47 * fTemp3 + fConst29 * fTemp2 * fRec21[1];
			float fTemp4 = fSlow46 * fRec21[0];
			float fTemp5 = fSlow45 + fTemp4;
			fVec3[0] = fTemp5;
			float fTemp6 = ((fTemp5 != fVec3[1]) ? fConst30 : -1.0f + fRec22[1]);
			fRec22[0] = fTemp6;
			fRec20[0] = ((fTemp6 > 0.0f) ? fRec20[1] + (fSlow45 - fRec20[1] + fTemp4) / fTemp6 : fTemp5);
			float fTemp7 = std::max<float>(fRec20[0], fSlow50);
			fVec4[0] = fSlow53;
			float fTemp8 = ((fSlow53 > fVec4[1]) ? fSlow53 : 0.0f);
			fVec5[0] = fTemp8;
			int iTemp9 = fTemp8 > fVec5[1];
			int iTemp10 = ((iSlow52) ? iTemp9 : 0);
			iVec6[0] = iTemp10;
			int iTemp11 = iTemp10 > iVec6[1];
			iVec7[0] = iTemp11;
			iRec23[0] = faust_wrap_add(iTemp11, faust_wrap_mul(faust_wrap_add(iRec23[1], iRec23[1] > 0), iTemp10 <= iVec6[1]));
			float fTemp12 = static_cast<float>(iRec23[0]);
			float fTemp13 = 1.0f - fSlow51 * std::max<float>(0.0f, std::min<float>(fConst33 * fTemp12, 1.0f + fSlow54 * (fConst32 - fTemp12)));
			float fTemp14 = fTemp1 * (1.0f - fSlow39 * DSP_Guitar_faustpower2_f(fTemp1)) * fTemp7 * fTemp13;
			fVec8[0] = fTemp14;
			fRec6[0] = -(fConst22 * (fSlow37 * fTemp14 + fSlow55 * fVec8[1] + fConst23 * fRec6[1]));
			fRec24[0] = fSlow58 * (1.0f - fConst34 * fTemp2) + fConst34 * fTemp2 * fRec24[1];
			float fTemp15 = -1.499995f + fRec24[0];
			float fTemp16 = std::floor(fTemp15);
			float fTemp17 = -4.0f - fTemp16 + fRec24[0];
			float fTemp18 = -3.0f - fTemp16 + fRec24[0];
			float fTemp19 = -2.0f - fTemp16 + fRec24[0];
			int iTemp20 = static_cast<int>(fTemp15);
			int iTemp21 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, iTemp20)))));
			float fTemp22 = -1.0f - fTemp16 + fRec24[0];
			float fTemp23 = fRec24[0] - fTemp16;
			int iTemp24 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp20))))));
			float fTemp25 = fTemp23 * fTemp22;
			int iTemp26 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp20))))));
			float fTemp27 = fTemp25 * fTemp19;
			int iTemp28 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp20))))));
			float fTemp29 = fTemp27 * fTemp18;
			int iTemp30 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp20))))));
			fRec7[0] = fTemp17 * (fTemp18 * (fTemp19 * (0.041666668f * fRec19[(faust_wrap_sub(IOTA0, iTemp21)) & 4095] * fTemp22 - 0.16666667f * fTemp23 * fRec19[(faust_wrap_sub(IOTA0, iTemp24)) & 4095]) + 0.25f * fTemp25 * fRec19[(faust_wrap_sub(IOTA0, iTemp26)) & 4095]) - 0.16666667f * fTemp27 * fRec19[(faust_wrap_sub(IOTA0, iTemp28)) & 4095]) + 0.041666668f * fTemp29 * fRec19[(faust_wrap_sub(IOTA0, iTemp30)) & 4095];
			fRec8[0] = fRec7[1];
			fRec26[0] = fSlow61 * fTemp3 + fConst29 * fTemp2 * fRec26[1];
			fRec28[0] = fSlow63 * fTemp3 + fConst29 * fTemp2 * fRec28[1];
			fRec29[0] = fSlow64 * fTemp3 + fConst29 * fTemp2 * fRec29[1];
			float fTemp31 = fSlow62 * std::max<float>(fRec28[0], fRec29[0]);
			int iTemp32 = std::fabs(fTemp31) < 1.1920929e-07f;
			float fTemp33 = ((iTemp32) ? 0.0f : std::exp(-(fConst37 / ((iTemp32) ? 1.0f : fTemp31))));
			fRec27[0] = fSlow22 * (1.0f - fTemp33) + fTemp33 * fRec27[1];
			fRec30[0] = fSlow66 + fRec30[1] * static_cast<float>(iTemp9 == 0);
			float fTemp34 = fRec27[0] + fConst37 * fRec30[0];
			fRec31[0] = fSlow67 * fTemp3 + fConst29 * fTemp2 * fRec31[1];
			float fTemp35 = std::floor(fTemp34);
			float fTemp36 = fTemp34 - fTemp35;
			float fTemp37 = 1.0f - fConst38 * fTemp2;
			fRec32[0] = fSlow68 * fTemp37 + fConst38 * fTemp2 * fRec32[1];
			fRec25[0] = (1.0f - fConst36 * fTemp2) * std::min<float>(88.0f, std::max<float>(38.0f, fRec26[0] + fTemp34 + fRec31[0] * (fTemp35 + ((fTemp36 < 0.4125f) ? 0.0f : ((fTemp36 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp35 + fTemp34) : 1.0f)) - fTemp34) + fRec32[0])) + fConst36 * fTemp2 * fRec25[1];
			fRec33[0] = fSlow72 * fTemp37 + fConst38 * fTemp2 * fRec33[1];
			float fTemp38 = std::pow(2.0f, 0.083333336f * (-69.0f + fRec25[0] + fSlow38 * (fSlow69 + fSlow71 * std::max<float>(0.0f, std::min<float>(fConst41 * fTemp12, 1.0f + fConst42 * (fConst40 - fTemp12)))))) * std::pow(2.0f, 0.083333336f * fRec33[0]);
			float fTemp39 = fConst27 / fTemp38;
			float fTemp40 = fSlow60 - fRec24[0] + fTemp39;
			float fTemp41 = fRec24[0] + std::floor(fTemp40);
			float fTemp42 = fSlow59 - fTemp41 + fTemp39;
			float fTemp43 = fSlow73 - fTemp41 + fTemp39;
			float fTemp44 = fSlow74 - fTemp41 + fTemp39;
			int iTemp45 = static_cast<int>(fTemp40);
			int iTemp46 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, iTemp45)))));
			float fTemp47 = fSlow75 - fTemp41 + fTemp39;
			float fTemp48 = fSlow57 - fTemp41 + fTemp39;
			int iTemp49 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp45))))));
			float fTemp50 = fTemp48 * fTemp47;
			int iTemp51 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp45))))));
			float fTemp52 = fTemp50 * fTemp44;
			int iTemp53 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp45))))));
			float fTemp54 = fTemp52 * fTemp43;
			int iTemp55 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst35, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp45))))));
			fRec9[0] = fTemp42 * (fTemp43 * (fTemp44 * (0.041666668f * fRec14[(faust_wrap_sub(IOTA0, iTemp46)) & 4095] * fTemp47 - 0.16666667f * fTemp48 * fRec14[(faust_wrap_sub(IOTA0, iTemp49)) & 4095]) + 0.25f * fTemp50 * fRec14[(faust_wrap_sub(IOTA0, iTemp51)) & 4095]) - 0.16666667f * fTemp52 * fRec14[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.041666668f * fTemp54 * fRec14[(faust_wrap_sub(IOTA0, iTemp55)) & 4095];
			float fTemp56 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec18[1]));
			float fTemp57 = fTemp7 * fTemp13 * fTemp56 * (1.0f - fSlow39 * DSP_Guitar_faustpower2_f(fTemp56));
			fVec9[0] = fTemp57;
			fRec10[0] = -(fConst22 * (fSlow37 * fTemp57 + fSlow55 * fVec9[1] + fConst23 * fRec10[1]));
			fVec10[0] = fSlow80 * fRec6[0];
			fRec11[0] = -(fConst16 * (fConst17 * fRec11[1] - (fSlow78 * fRec6[0] + fSlow79 * fVec10[1])));
			fVec11[0] = fSlow80 * fRec10[0];
			fRec12[0] = -(fConst16 * (fConst17 * fRec12[1] - (fSlow78 * fRec10[0] + fSlow79 * fVec11[1])));
			fRec13[IOTA0 & 4095] = fSlow81 * fRec11[0];
			fRec14[IOTA0 & 4095] = fSlow81 * fRec12[0];
			fVec12[0] = fTemp17 * (fTemp18 * (fTemp19 * (0.041666668f * fTemp22 * fRec13[(faust_wrap_sub(IOTA0, iTemp21)) & 4095] - 0.16666667f * fTemp23 * fRec13[(faust_wrap_sub(IOTA0, iTemp24)) & 4095]) + 0.25f * fTemp25 * fRec13[(faust_wrap_sub(IOTA0, iTemp26)) & 4095]) - 0.16666667f * fTemp27 * fRec13[(faust_wrap_sub(IOTA0, iTemp28)) & 4095]) + 0.041666668f * fTemp29 * fRec13[(faust_wrap_sub(IOTA0, iTemp30)) & 4095];
			float fTemp58 = fRec9[1] + fVec12[1];
			float fTemp59 = std::fabs(fTemp58);
			fRec15[0] = std::max<float>(fTemp59, fConst38 * fRec15[1] + fConst43 * fTemp59);
			int iTemp60 = faust_wrap_sub(1, iTemp10);
			int iTemp61 = faust_wrap_mul(iSlow49, faust_wrap_mul((fSlow22 != fVec1[1]) * (fRec28[0] > 0.5f), iTemp60));
			iVec13[0] = iTemp61;
			iRec16[0] = ((iTemp61) ? faust_wrap_add(-1, faust_wrap_mul(2, fTemp58 >= 0.0f)) : iRec16[1]);
			float fTemp62 = 3.0f * fRec15[0];
			fRec17[0] = ((iTemp10) ? std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow83 - fTemp62))) : fRec17[1]);
			iRec34[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec34[1], iRec34[1] > 0), iTemp61 <= iVec13[1]), iTemp61 > iVec13[1]);
			float fTemp63 = static_cast<float>(iRec34[0]);
			float fTemp64 = fSlow84 * std::max<float>(0.0f, std::min<float>(fConst33 * fTemp63, 1.0f + fConst44 * (fConst32 - fTemp63))) * static_cast<float>(iRec16[0]) * std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow86 - fTemp62)));
			int iTemp65 = (faust_wrap_sub(1, iVec0[1])) | iTemp11;
			float fTemp66 = ((iTemp65) ? 0.0f : fRec36[1] + fConst45 * fTemp38);
			fRec36[0] = fTemp66 - std::floor(fTemp66);
			float fTemp67 = ((iTemp65) ? 0.0f : fRec37[1] + fConst46 * fTemp38);
			fRec37[0] = fTemp67 - std::floor(fTemp67);
			float fTemp68 = ((iTemp65) ? 0.0f : fRec38[1] + fConst47 * fTemp38);
			fRec38[0] = fTemp68 - std::floor(fTemp68);
			float fTemp69 = ((iTemp65) ? 0.0f : fRec39[1] + fConst48 * fTemp38);
			fRec39[0] = fTemp69 - std::floor(fTemp69);
			int iTemp70 = iTemp11 > iVec7[1];
			iVec15[0] = iTemp70;
			iRec40[0] = faust_wrap_add(iTemp70, faust_wrap_mul(faust_wrap_add(iRec40[1], iRec40[1] > 0), iTemp11 <= iVec7[1]));
			float fTemp71 = static_cast<float>(iRec40[0]);
			float fTemp72 = std::max<float>(0.0f, std::min<float>(fTemp71, 1.0f + fConst51 * (1.0f - fTemp71)));
			float fTemp73 = std::max<float>(std::min<float>(0.0005681818f / fTemp38, 0.002f), 0.00015f);
			float fTemp74 = fConst0 * fTemp73;
			fRec42[0] = ((iTemp70 > 0) ? fTemp74 : std::max<float>(0.0f, -1.0f + fRec42[1]));
			iRec43[0] = (iTemp70 > iVec15[1]) + faust_wrap_mul(faust_wrap_add(iRec43[1], iRec43[1] > 0), iTemp70 <= iVec15[1]);
			float fTemp75 = static_cast<float>(iRec43[0]);
			float fTemp76 = std::max<float>(1.0f, fTemp74);
			float fTemp77 = std::max<float>(0.0f, std::min<float>(fTemp75 / fTemp76, 1.0f + (fTemp76 - fTemp75) / std::max<float>(1.0f, fConst52 / fTemp38)));
			fVec16[0] = fTemp77;
			fRec44[0] = ((iTemp70) ? fVec16[1] : fRec44[1]);
			float fTemp78 = fSlow92 * (((fConst37 * (fRec42[0] / fTemp73)) > 0.0f) ? fTemp77 + fConst37 * (fRec42[0] * (fRec44[0] - fTemp77) / fTemp73) : fTemp77);
			fVec17[0] = fTemp78;
			fRec41[0] = ((iTemp11) ? fVec17[1] : fRec41[1]);
			fRec45[0] = ((iTemp11) ? fVec17[1] - fVec17[2] : fRec45[1]);
			float fTemp79 = 1.0f - fTemp72;
			float fTemp80 = fTemp72 * (fRec41[0] + fConst49 * fRec45[0] * fTemp79);
			float fTemp81 = 0.4379562f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec36[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec37[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec38[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec39[0])]) * (fTemp80 + fTemp79 * (fTemp78 - fTemp80)) + fSlow93 * std::max<float>(0.0f, std::min<float>(fSlow97 * fTemp12, 1.0f + fSlow98 * (fSlow96 - fTemp12)));
			iRec53[0] = std::min<int>(4095, faust_wrap_add(1, faust_wrap_mul(iTemp60, iRec53[1])));
			iRec56[0] = faust_wrap_add(1, iRec56[1]);
			iRec57[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec57[1]));
			fRec55[0] = (((iRec56[1] % iConst57) == 0) ? 4.656613e-10f * static_cast<float>(iRec57[0]) : fRec55[1]);
			float fTemp83 = ((fRec55[0] != fRec55[1]) ? fConst56 : -1.0f + fRec58[1]);
			fRec58[0] = fTemp83;
			fRec54[0] = ((fTemp83 > 0.0f) ? fRec54[1] + (fRec55[0] - fRec54[1]) / fTemp83 : fRec55[0]);
			fRec59[0] = ((iTemp11 > 0) ? fConst49 : std::max<float>(0.0f, -1.0f + fRec59[1]));
			float fTemp84 = std::max<float>(0.0f, std::min<float>(fConst51 * fTemp71, 1.0f + fSlow110 * (fConst50 - fTemp71)));
			fVec18[0] = fTemp84;
			fRec60[0] = ((iTemp11) ? fVec18[1] : fRec60[1]);
			float fTemp85 = fSlow105 * (fSlow107 * ftbl1DSP_GuitarSIG1[(faust_wrap_add(iSlow108, iRec53[0])) & 8191] + fSlow109 * fRec54[0]) * (((fConst58 * fRec59[0]) > 0.0f) ? fTemp84 + fConst58 * fRec59[0] * (fRec60[0] - fTemp84) : fTemp84);
			fVec19[0] = fTemp85;
			fRec47[0] = -(fSlow103 * (fSlow104 * fRec47[1] - fSlow102 * (fTemp85 - fVec19[1])));
			fRec46[0] = -(fSlow100 * (fSlow101 * fRec46[1] - (fRec47[1] + fRec47[0])));
			float fTemp86 = 1.0f - fRec28[0];
			float fTemp87 = fSlow89 * fTemp81 + fRec46[0] * fTemp86;
			float fTemp88 = fSlow88 * fRec17[0] * fTemp87;
			float fTemp89 = fTemp0 + fTemp64 + fVec12[1] + fTemp88;
			fVec20[IOTA0 & 4095] = fTemp89;
			fRec18[0] = fTemp42 * (fTemp43 * (fTemp44 * (0.041666668f * fTemp47 * fVec20[(faust_wrap_sub(IOTA0, iTemp46)) & 4095] - 0.16666667f * fTemp48 * fVec20[(faust_wrap_sub(IOTA0, iTemp49)) & 4095]) + 0.25f * fTemp50 * fVec20[(faust_wrap_sub(IOTA0, iTemp51)) & 4095]) - 0.16666667f * fTemp52 * fVec20[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.041666668f * fTemp54 * fVec20[(faust_wrap_sub(IOTA0, iTemp55)) & 4095];
			fRec19[IOTA0 & 4095] = fTemp0 + fTemp64 + fRec9[1] + fTemp88;
			fRec61[0] = fSlow42 * fTemp3 + fConst29 * fTemp2 * fRec61[1];
			float fTemp90 = fSlow31 * fRec17[0] * (fSlow87 * fTemp87 + fSlow111 * fTemp81 * fTemp86 * (fSlow112 + fSlow113 * fRec61[0])) + fRec9[1] + fTemp64;
			float fTemp91 = fTemp0 + fTemp90;
			fVec21[IOTA0 & 1023] = fTemp91;
			float fTemp92 = fSlow19 * (fTemp0 - (fSlow29 * fVec21[(faust_wrap_sub(IOTA0, iSlow115)) & 1023] + fSlow116 * fVec21[(faust_wrap_sub(IOTA0, iSlow117)) & 1023]) + fTemp90) + fSlow118 * (fTemp0 - (fSlow121 * fVec21[(faust_wrap_sub(IOTA0, iSlow123)) & 1023] + fSlow124 * fVec21[(faust_wrap_sub(IOTA0, iSlow125)) & 1023]) + fTemp90) + fSlow126 * (fTemp0 - (fSlow129 * fVec21[(faust_wrap_sub(IOTA0, iSlow131)) & 1023] + fSlow132 * fVec21[(faust_wrap_sub(IOTA0, iSlow133)) & 1023]) + fTemp90 + fTemp0 - (fSlow136 * fVec21[(faust_wrap_sub(IOTA0, iSlow138)) & 1023] + fSlow139 * fVec21[(faust_wrap_sub(IOTA0, iSlow140)) & 1023]) + fTemp90);
			fVec22[0] = fTemp92;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp92 + fConst59 * fVec22[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst60 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow141 * fRec2[2] + fSlow142 * fRec2[1]);
			float fTemp93 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec23[0] = fTemp93;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp93 + fVec23[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst61 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			output1[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec21[1] = fRec21[0];
			fVec3[1] = fVec3[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fVec4[1] = fVec4[0];
			fVec5[1] = fVec5[0];
			iVec6[1] = iVec6[0];
			iVec7[1] = iVec7[0];
			iRec23[1] = iRec23[0];
			fVec8[1] = fVec8[0];
			fRec6[1] = fRec6[0];
			fRec24[1] = fRec24[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec26[1] = fRec26[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec25[1] = fRec25[0];
			fRec33[1] = fRec33[0];
			fRec9[1] = fRec9[0];
			fVec9[1] = fVec9[0];
			fRec10[1] = fRec10[0];
			fVec10[1] = fVec10[0];
			fRec11[1] = fRec11[0];
			fVec11[1] = fVec11[0];
			fRec12[1] = fRec12[0];
			fVec12[1] = fVec12[0];
			fRec15[1] = fRec15[0];
			iVec13[1] = iVec13[0];
			iRec16[1] = iRec16[0];
			fRec17[1] = fRec17[0];
			iRec34[1] = iRec34[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			iVec15[1] = iVec15[0];
			iRec40[1] = iRec40[0];
			fRec42[1] = fRec42[0];
			iRec43[1] = iRec43[0];
			fVec16[1] = fVec16[0];
			fRec44[1] = fRec44[0];
			fVec17[2] = fVec17[1];
			fVec17[1] = fVec17[0];
			fRec41[1] = fRec41[0];
			fRec45[1] = fRec45[0];
			iRec53[1] = iRec53[0];
			iRec56[1] = iRec56[0];
			iRec57[1] = iRec57[0];
			fRec55[1] = fRec55[0];
			fRec58[1] = fRec58[0];
			fRec54[1] = fRec54[0];
			fRec59[1] = fRec59[0];
			fVec18[1] = fVec18[0];
			fRec60[1] = fRec60[0];
			fVec19[1] = fVec19[0];
			fRec47[1] = fRec47[0];
			fRec46[1] = fRec46[0];
			fRec18[1] = fRec18[0];
			fRec61[1] = fRec61[0];
			fVec22[1] = fVec22[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec23[1] = fVec23[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
