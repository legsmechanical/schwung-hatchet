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
	
	int iVec18[2];
	int iRec38[2];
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
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			iVec18[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iRec38[l49] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec18[0] = 1;
			iRec38[0] = (faust_wrap_add(iVec18[1], iRec38[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec38[0]));
			iVec18[1] = iVec18[0];
			iRec38[1] = iRec38[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

class DSP_GuitarSIG1 {
	
  private:
	
	int iRec53[2];
	int fSampleRate;
	float fConst54;
	float fConst55;
	int iConst56;
	int iRec54[2];
	float fRec52[2];
	float fRec55[2];
	float fRec51[2];
	
  public:
	
	int getNumInputsDSP_GuitarSIG1() {
		return 0;
	}
	int getNumOutputsDSP_GuitarSIG1() {
		return 1;
	}
	
	void instanceInitDSP_GuitarSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst54 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst55 = fConst54 / std::min<float>(std::min<float>(4.8e+04f, fConst54), fConst54);
		iConst56 = static_cast<int>(fConst55);
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			iRec53[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			iRec54[l64] = 0;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec52[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec55[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec51[l67] = 0.0f;
		}
	}
	
	void fillDSP_GuitarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iRec53[0] = faust_wrap_add(1, iRec53[1]);
			iRec54[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec54[1]));
			fRec52[0] = (((iRec53[1] % iConst56) == 0) ? 4.656613e-10f * static_cast<float>(iRec54[0]) : fRec52[1]);
			float fTemp90 = ((fRec52[0] != fRec52[1]) ? fConst55 : -1.0f + fRec55[1]);
			fRec55[0] = fTemp90;
			fRec51[0] = ((fTemp90 > 0.0f) ? fRec51[1] + (fRec52[0] - fRec51[1]) / fTemp90 : fRec52[0]);
			table[i2] = fRec51[0];
			iRec53[1] = iRec53[0];
			iRec54[1] = iRec54[0];
			fRec52[1] = fRec52[0];
			fRec55[1] = fRec55[0];
			fRec51[1] = fRec51[0];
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
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fButton0;
	FAUSTFLOAT fHslider5;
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
	FAUSTFLOAT fEntry9;
	FAUSTFLOAT fHslider6;
	float fRec24[2];
	FAUSTFLOAT fButton3;
	float fRec26[2];
	FAUSTFLOAT fButton4;
	float fRec27[2];
	float fConst34;
	FAUSTFLOAT fHslider7;
	float fRec28[2];
	float fRec25[2];
	FAUSTFLOAT fEntry10;
	FAUSTFLOAT fEntry11;
	float fRec29[2];
	FAUSTFLOAT fButton5;
	float fRec30[2];
	FAUSTFLOAT fEntry12;
	float fConst35;
	float fRec31[2];
	float fVec8[2];
	float fVec9[2];
	float fRec6[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fEntry13;
	float fConst36;
	float fRec32[2];
	int IOTA0;
	float fConst37;
	float fRec7[2];
	float fRec8[2];
	float fVec10[2];
	float fRec9[2];
	float fConst38;
	float fRec33[2];
	FAUSTFLOAT fEntry14;
	FAUSTFLOAT fEntry15;
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst42;
	FAUSTFLOAT fHslider9;
	float fRec34[2];
	float fRec10[2];
	float fVec11[2];
	float fRec11[2];
	float fVec12[2];
	float fRec12[2];
	float fRec13[4096];
	float fRec14[4096];
	int iVec13[2];
	float fVec14[2];
	int iRec15[2];
	float fConst43;
	float fRec16[2];
	float fRec17[2];
	float fConst44;
	float fConst45;
	float fConst46;
	float fVec15[2];
	int iVec16[2];
	int iRec35[2];
	float fConst47;
	int iRec36[2];
	float fConst48;
	FAUSTFLOAT fEntry16;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fEntry17;
	float fVec17[2];
	float fRec37[2];
	float fConst49;
	float fRec39[2];
	float fConst50;
	float fRec40[2];
	float fConst51;
	float fRec41[2];
	float fConst52;
	float fRec42[2];
	int iVec19[2];
	int iRec43[2];
	float fRec45[2];
	int iRec46[2];
	float fConst53;
	float fVec20[2];
	float fRec47[2];
	float fVec21[3];
	float fRec44[2];
	float fRec48[2];
	FAUSTFLOAT fEntry18;
	FAUSTFLOAT fEntry19;
	int iRec56[2];
	int iRec59[2];
	float fConst57;
	int iConst58;
	int iRec60[2];
	float fRec58[2];
	float fRec61[2];
	float fRec57[2];
	float fConst59;
	float fRec62[2];
	float fVec22[2];
	float fRec63[2];
	float fVec23[2];
	float fRec50[2];
	float fRec49[2];
	float fVec24[4096];
	float fRec18[2];
	float fRec19[4096];
	FAUSTFLOAT fHslider12;
	float fRec64[2];
	float fVec25[1024];
	float fVec26[2];
	float fConst60;
	float fRec5[2];
	float fConst61;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec27[2];
	float fRec1[2];
	float fConst62;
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
		fConst34 = 1.0f / fConst0;
		fConst35 = std::exp(-(1e+02f / fConst0));
		fConst36 = std::exp(-(333.33334f / fConst0));
		fConst37 = 0.013620974f * fConst0;
		fConst38 = std::exp(-(5e+02f / fConst0));
		fConst39 = 0.001f * fConst0;
		fConst40 = std::max<float>(1.0f, fConst39);
		fConst41 = 1.0f / fConst40;
		fConst42 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst43 = 1.0f - fConst35;
		fConst44 = 0.0002f * fConst0;
		fConst45 = std::max<float>(1.0f, fConst44);
		fConst46 = 1.0f / fConst45;
		fConst47 = 1.0f / std::max<float>(1.0f, 0.0012f * fConst0);
		fConst48 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst49 = 4.4e+02f / fConst0;
		fConst50 = 8.8e+02f / fConst0;
		fConst51 = 1.32e+03f / fConst0;
		fConst52 = 1.76e+03f / fConst0;
		fConst53 = 0.0045454544f * fConst0;
		fConst57 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst58 = static_cast<int>(fConst57);
		fConst59 = 5e+03f / fConst0;
		fConst60 = fConst24 - fConst12;
		fConst61 = fConst20 - fConst12;
		fConst62 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(4e+01f);
		fEntry2 = static_cast<FAUSTFLOAT>(36.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider3 = static_cast<FAUSTFLOAT>(6e+01f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(1.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(18.0f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(4e+01f);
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
			fRec24[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec26[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec27[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec28[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec25[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec29[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec30[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec31[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fVec8[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fVec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec6[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec32[l23] = 0.0f;
		}
		IOTA0 = 0;
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec7[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec8[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fVec10[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec33[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec34[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec10[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fVec11[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec11[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fVec12[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec12[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 4096; l35 = faust_wrap_add(l35, 1)) {
			fRec13[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 4096; l36 = faust_wrap_add(l36, 1)) {
			fRec14[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			iVec13[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fVec14[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			iRec15[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec16[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec17[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fVec15[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			iVec16[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			iRec35[l44] = 0;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			iRec36[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fVec17[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec37[l47] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec39[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec40[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec41[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec42[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			iVec19[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			iRec43[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec45[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iRec46[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fVec20[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec47[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 3; l60 = faust_wrap_add(l60, 1)) {
			fVec21[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec44[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec48[l62] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			iRec56[l68] = 0;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			iRec59[l69] = 0;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			iRec60[l70] = 0;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec58[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec61[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec57[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec62[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fVec22[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec63[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fVec23[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec50[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec49[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 4096; l80 = faust_wrap_add(l80, 1)) {
			fVec24[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec18[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 4096; l82 = faust_wrap_add(l82, 1)) {
			fRec19[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec64[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 1024; l84 = faust_wrap_add(l84, 1)) {
			fVec25[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fVec26[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			fRec5[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec4[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec3[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 3; l89 = faust_wrap_add(l89, 1)) {
			fRec2[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fVec27[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fRec1[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec0[l92] = 0.0f;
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
		ui_interface->addNumEntry("Aftertouch", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Frets", &fButton5);
		ui_interface->addButton("Articulation_Glide", &fButton4);
		ui_interface->addButton("Articulation_Legato", &fButton3);
		ui_interface->addNumEntry("Articulation_Mute", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("Articulation_Ring", &fButton0);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Dead", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider3, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider8, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider8, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Rnd_0", &fEntry13, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_1", &fEntry16, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_2", &fEntry19, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_3", &fEntry18, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_4", &fEntry14, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("Rnd_5", &fEntry17, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addNumEntry("String_Open", &fEntry1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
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
		ui_interface->declare(&fHslider7, "280", "");
		ui_interface->declare(&fHslider7, "export", "Glide Time");
		ui_interface->declare(&fHslider7, "group", "Bass");
		ui_interface->declare(&fHslider7, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider7, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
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
		float fSlow32 = static_cast<float>(fEntry5);
		int iSlow33 = fSlow20 < 53.0f;
		float fSlow34 = (0.15f * fSlow32 + (0.1f - 0.0006f * static_cast<float>(fHslider2)) * ((iSlow33) ? 1.3f : 0.75f)) * std::min<float>(1.0f, std::pow(0.13636364f / fSlow25, 1.25f));
		float fSlow35 = std::min<float>(0.0f, std::max<float>(-1.0f, -fSlow34));
		float fSlow36 = std::tan(fConst13 * std::pow(3.25f, -fSlow35));
		float fSlow37 = fConst28 * fSlow36;
		float fSlow38 = fConst12 + fSlow37;
		float fSlow39 = static_cast<float>(fHslider3);
		float fSlow40 = 0.0005590909f * (fSlow39 / fSlow25);
		float fSlow41 = 0.01f * static_cast<float>(fHslider5);
		float fSlow42 = std::pow(1e+01f, -(5.6818182e-05f * (((fSlow41 + static_cast<float>(fEntry6) * (-1.0f - fSlow41)) * (((iSlow33) ? 1.15f : 0.9f) * (0.04f * (fSlow24 + -38.0f) + 6.0f) + -6e+01f) + 6e+01f) / fSlow25)));
		float fSlow43 = std::pow(1e+01f, -(5.6818182e-05f * ((9e+02f * DSP_Guitar_faustpower2_f(fSlow32) + 1.5e+03f * static_cast<float>(fEntry7)) / fSlow25)));
		float fSlow44 = fSlow42 * fSlow43;
		float fSlow45 = std::exp(-(std::exp(std::max<float>(0.01f * static_cast<float>(fHslider4), static_cast<float>(fButton0)) * (std::log(std::max<float>(1e-06f, -(std::log(fSlow44)))) + 0.36651292f) + -0.36651292f)));
		float fSlow46 = fSlow44 - fSlow45;
		float fSlow47 = static_cast<float>(fButton1);
		float fSlow48 = static_cast<float>(fButton2);
		int iSlow49 = fSlow47 > 0.5f;
		float fSlow50 = static_cast<float>(iSlow49) * fSlow42 * fSlow43;
		float fSlow51 = 0.005f * fSlow39;
		int iSlow52 = (fSlow22 >= 38.0f) * (fSlow22 <= 88.0f);
		float fSlow53 = static_cast<float>(fEntry8);
		float fSlow54 = 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.004f, 0.0011363636f / fSlow25));
		float fSlow55 = 0.00013079545f / fSlow25;
		float fSlow56 = static_cast<float>(fEntry9) * static_cast<float>(fHslider6);
		float fSlow57 = static_cast<float>(fButton3);
		float fSlow58 = static_cast<float>(fButton4);
		int iSlow59 = std::max<float>(fSlow57, fSlow58) > 0.5f;
		float fSlow60 = ((iSlow59) ? fConst34 / std::max<float>(0.0002f, 0.001f * static_cast<float>(fHslider7)) : 128.0f);
		float fSlow61 = static_cast<float>(fEntry10) - static_cast<float>(fEntry11);
		float fSlow62 = 48.0f * fSlow61 * static_cast<float>(((48.0f * fSlow61) != 0.0f) > 0);
		float fSlow63 = static_cast<float>(fButton5);
		float fSlow64 = fSlow23 + static_cast<float>(fEntry12);
		float fSlow65 = fSlow37 - fConst12;
		float fSlow66 = 5.0f * fSlow34;
		float fSlow67 = -4.5f - fSlow66;
		float fSlow68 = std::min<float>(0.5f * (fSlow26 + fSlow67), std::max<float>(1.5f, fConst27 * ((0.0023f * static_cast<float>(fHslider8) + 0.07f) * (0.003f * fSlow39 * static_cast<float>(fEntry13) + 1.0f) / fSlow21)));
		float fSlow69 = -8.5f - fSlow66;
		float fSlow70 = -5.999995f - fSlow66;
		float fSlow71 = 0.0003f * static_cast<float>(fEntry14);
		float fSlow72 = static_cast<float>(fEntry15);
		float fSlow73 = 0.002f * DSP_Guitar_faustpower2_f(fSlow72);
		float fSlow74 = 0.01f * static_cast<float>(fHslider9);
		float fSlow75 = -7.5f - fSlow66;
		float fSlow76 = -6.5f - fSlow66;
		float fSlow77 = -5.5f - fSlow66;
		float fSlow78 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fSlow35));
		float fSlow79 = fConst28 * fSlow78;
		float fSlow80 = fConst14 * ((fConst12 + fSlow79) / fSlow36);
		float fSlow81 = fSlow79 - fConst12;
		float fSlow82 = fConst14 / fSlow36;
		float fSlow83 = fConst9 / fSlow78;
		float fSlow84 = 0.8f * fSlow72;
		float fSlow85 = fSlow84 + 0.3f;
		float fSlow86 = 0.02f * (fSlow72 + 1.0f);
		float fSlow87 = fSlow84 + 0.2f;
		float fSlow88 = 0.3f * fSlow87 + 0.1f;
		float fSlow89 = std::pow(1e+01f, -(0.0075f * std::min<float>(2e+01f, std::max<float>(0.0f, fSlow24 + -6e+01f))));
		float fSlow90 = fSlow31 * fSlow89;
		float fSlow91 = static_cast<float>(fHslider10) * fSlow30;
		float fSlow92 = fSlow87 * std::pow(1e+01f, 0.001f * fSlow39 * static_cast<float>(fEntry16)) * (1.0f - 0.0018f * fSlow91);
		float fSlow93 = static_cast<float>(fHslider11) * std::pow(fSlow72, 1.5f);
		float fSlow94 = (0.9f - 0.0065f * fSlow93) * (0.004f * fSlow39 * static_cast<float>(fEntry17) + 1.0f);
		float fSlow95 = 0.9f * (std::pow(0.18727273f / fSlow25, 0.85f) / fSlow94);
		float fSlow96 = 1.0f / std::tan(fConst3 * fSlow25);
		float fSlow97 = 1.0f / (fSlow96 + 1.0f);
		float fSlow98 = 1.0f - fSlow96;
		float fSlow99 = std::max<float>(1.0f, fConst31 * fSlow94);
		float fSlow100 = 1.0f / fSlow99;
		float fSlow101 = 1.0f / std::max<float>(1.0f, fConst39 * fSlow94);
		float fSlow102 = 1.0f / std::tan(fConst4 * (1.0f - 0.6f * fSlow32) * (26.0f * fSlow91 + 6e+03f) * (0.0035f * fSlow39 * static_cast<float>(fEntry18) + 1.0f));
		float fSlow103 = 1.0f / (fSlow102 + 1.0f);
		float fSlow104 = 1.0f - fSlow102;
		float fSlow105 = 1.0f / std::tan(fConst4 * (3.0f * fSlow91 + 5e+02f));
		float fSlow106 = 1.0f / (fSlow105 + 1.0f);
		float fSlow107 = 1.0f - fSlow105;
		float fSlow108 = 0.004f * fSlow93 * std::pow(1e+01f, 0.002f * fSlow39 * static_cast<float>(fEntry19));
		float fSlow109 = 5e-05f * DSP_Guitar_faustpower2_f(fSlow39) * std::min<float>(1.0f, 0.75f / fSlow25);
		float fSlow110 = std::sqrt(1.0f - fSlow109);
		int iSlow111 = faust_wrap_mul(61, static_cast<int>(fSlow20));
		float fSlow112 = std::sqrt(fSlow109);
		float fSlow113 = 1.0f / std::max<float>(1.0f, fConst39 * (0.06f * fSlow93 + 2.0f) * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow91));
		float fSlow114 = 0.5f * fSlow92 * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fSlow72));
		float fSlow115 = 0.03f * static_cast<float>(fHslider12);
		float fSlow116 = 1.5f - fSlow115;
		int iSlow117 = static_cast<int>(fSlow27);
		int iSlow118 = std::min<int>(513, std::max<int>(0, iSlow117));
		float fSlow119 = fSlow27 - fSlow28;
		int iSlow120 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow117, 1)));
		float fSlow121 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow122 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow21), fSlow26);
		float fSlow123 = std::floor(fSlow122);
		float fSlow124 = fSlow123 + (1.0f - fSlow122);
		int iSlow125 = static_cast<int>(fSlow122);
		int iSlow126 = std::min<int>(513, std::max<int>(0, iSlow125));
		float fSlow127 = fSlow122 - fSlow123;
		int iSlow128 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow125, 1)));
		float fSlow129 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow130 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow131 = std::floor(fSlow130);
		float fSlow132 = fSlow131 + (1.0f - fSlow130);
		int iSlow133 = static_cast<int>(fSlow130);
		int iSlow134 = std::min<int>(513, std::max<int>(0, iSlow133));
		float fSlow135 = fSlow130 - fSlow131;
		int iSlow136 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow133, 1)));
		float fSlow137 = std::min<float>(fConst26 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow21), fSlow26);
		float fSlow138 = std::floor(fSlow137);
		float fSlow139 = fSlow138 + (1.0f - fSlow137);
		int iSlow140 = static_cast<int>(fSlow137);
		int iSlow141 = std::min<int>(513, std::max<int>(0, iSlow140));
		float fSlow142 = fSlow137 - fSlow138;
		int iSlow143 = std::min<int>(513, std::max<int>(0, faust_wrap_add(iSlow140, 1)));
		float fSlow144 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow145 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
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
			fRec24[0] = fSlow56 * fTemp3 + fConst29 * fTemp2 * fRec24[1];
			fRec26[0] = fSlow57 * fTemp3 + fConst29 * fTemp2 * fRec26[1];
			fRec27[0] = fSlow58 * fTemp3 + fConst29 * fTemp2 * fRec27[1];
			float fTemp14 = 0.012f * std::max<float>(fRec26[0], fRec27[0]);
			int iTemp15 = std::fabs(fTemp14) < 1.1920929e-07f;
			float fTemp16 = fTemp2 * ((iTemp15) ? 0.0f : std::exp(-(fConst34 / ((iTemp15) ? 1.0f : fTemp14))));
			fRec28[0] = fRec28[1] + std::max<float>(-fSlow60, std::min<float>(fSlow60, fSlow22 - fRec28[1]));
			fRec25[0] = (1.0f - fTemp16) * fRec28[0] + fTemp16 * fRec25[1];
			fRec29[0] = fSlow62 + fRec29[1] * static_cast<float>(iTemp9 == 0);
			float fTemp17 = fRec25[0] + fConst34 * fRec29[0];
			fRec30[0] = fSlow63 * fTemp3 + fConst29 * fTemp2 * fRec30[1];
			float fTemp18 = std::floor(fTemp17);
			float fTemp19 = fTemp17 - fTemp18;
			float fTemp20 = 1.0f - fConst35 * fTemp2;
			fRec31[0] = fSlow64 * fTemp20 + fConst35 * fTemp2 * fRec31[1];
			float fTemp21 = fRec24[0] + fTemp17 + fRec30[0] * (fTemp18 + ((fTemp19 < 0.4125f) ? 0.0f : ((fTemp19 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp18 + fTemp17) : 1.0f)) - fTemp17) + fRec31[0];
			fVec8[0] = fTemp21;
			float fTemp22 = 1.0f - fSlow55 * std::min<float>(6e+01f, 0.5f * std::min<float>(4e+02f, fConst0 * std::fabs(fTemp21 - fVec8[1])));
			float fTemp23 = fTemp1 * (1.0f - fSlow40 * DSP_Guitar_faustpower2_f(fTemp1)) * fTemp7 * fTemp13 * fTemp22;
			fVec9[0] = fTemp23;
			fRec6[0] = -(fConst22 * (fSlow38 * fTemp23 + fSlow65 * fVec9[1] + fConst23 * fRec6[1]));
			fRec32[0] = fSlow68 * (1.0f - fConst36 * fTemp2) + fConst36 * fTemp2 * fRec32[1];
			float fTemp24 = -1.499995f + fRec32[0];
			float fTemp25 = std::floor(fTemp24);
			float fTemp26 = -4.0f - fTemp25 + fRec32[0];
			float fTemp27 = -3.0f - fTemp25 + fRec32[0];
			float fTemp28 = -2.0f - fTemp25 + fRec32[0];
			int iTemp29 = static_cast<int>(fTemp24);
			int iTemp30 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, iTemp29)))));
			float fTemp31 = -1.0f - fTemp25 + fRec32[0];
			float fTemp32 = fRec32[0] - fTemp25;
			int iTemp33 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp29))))));
			float fTemp34 = fTemp32 * fTemp31;
			int iTemp35 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp29))))));
			float fTemp36 = fTemp34 * fTemp28;
			int iTemp37 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp29))))));
			float fTemp38 = fTemp36 * fTemp27;
			int iTemp39 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp29))))));
			fRec7[0] = fTemp26 * (fTemp27 * (fTemp28 * (0.041666668f * fRec19[(faust_wrap_sub(IOTA0, iTemp30)) & 4095] * fTemp31 - 0.16666667f * fTemp32 * fRec19[(faust_wrap_sub(IOTA0, iTemp33)) & 4095]) + 0.25f * fTemp34 * fRec19[(faust_wrap_sub(IOTA0, iTemp35)) & 4095]) - 0.16666667f * fTemp36 * fRec19[(faust_wrap_sub(IOTA0, iTemp37)) & 4095]) + 0.041666668f * fTemp38 * fRec19[(faust_wrap_sub(IOTA0, iTemp39)) & 4095];
			fRec8[0] = fRec7[1];
			float fTemp40 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec18[1]));
			float fTemp41 = fTemp7 * fTemp13 * fTemp22 * fTemp40 * (1.0f - fSlow40 * DSP_Guitar_faustpower2_f(fTemp40));
			fVec10[0] = fTemp41;
			fRec9[0] = -(fConst22 * (fSlow38 * fTemp41 + fSlow65 * fVec10[1] + fConst23 * fRec9[1]));
			fRec33[0] = (1.0f - fConst38 * fTemp2) * std::min<float>(88.0f, std::max<float>(38.0f, fTemp21)) + fConst38 * fTemp2 * fRec33[1];
			fRec34[0] = fSlow74 * fTemp20 + fConst35 * fTemp2 * fRec34[1];
			float fTemp42 = std::pow(2.0f, 0.083333336f * (-69.0f + fRec33[0] + fSlow39 * (fSlow71 + fSlow73 * std::max<float>(0.0f, std::min<float>(fConst41 * fTemp12, 1.0f + fConst42 * (fConst40 - fTemp12)))))) * std::pow(2.0f, 0.083333336f * fRec34[0]);
			float fTemp43 = fConst27 / fTemp42;
			float fTemp44 = fSlow70 - fRec32[0] + fTemp43;
			float fTemp45 = fRec32[0] + std::floor(fTemp44);
			float fTemp46 = fSlow69 - fTemp45 + fTemp43;
			float fTemp47 = fSlow75 - fTemp45 + fTemp43;
			float fTemp48 = fSlow76 - fTemp45 + fTemp43;
			int iTemp49 = static_cast<int>(fTemp44);
			int iTemp50 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, iTemp49)))));
			float fTemp51 = fSlow77 - fTemp45 + fTemp43;
			float fTemp52 = fSlow67 - fTemp45 + fTemp43;
			int iTemp53 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp49))))));
			float fTemp54 = fTemp52 * fTemp51;
			int iTemp55 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp49))))));
			float fTemp56 = fTemp54 * fTemp48;
			int iTemp57 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp49))))));
			float fTemp58 = fTemp56 * fTemp47;
			int iTemp59 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp49))))));
			fRec10[0] = fTemp46 * (fTemp47 * (fTemp48 * (0.041666668f * fRec14[(faust_wrap_sub(IOTA0, iTemp50)) & 4095] * fTemp51 - 0.16666667f * fTemp52 * fRec14[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.25f * fTemp54 * fRec14[(faust_wrap_sub(IOTA0, iTemp55)) & 4095]) - 0.16666667f * fTemp56 * fRec14[(faust_wrap_sub(IOTA0, iTemp57)) & 4095]) + 0.041666668f * fTemp58 * fRec14[(faust_wrap_sub(IOTA0, iTemp59)) & 4095];
			fVec11[0] = fSlow82 * fRec9[0];
			fRec11[0] = -(fConst16 * (fConst17 * fRec11[1] - (fSlow80 * fRec9[0] + fSlow81 * fVec11[1])));
			fVec12[0] = fSlow82 * fRec6[0];
			fRec12[0] = -(fConst16 * (fConst17 * fRec12[1] - (fSlow80 * fRec6[0] + fSlow81 * fVec12[1])));
			fRec13[IOTA0 & 4095] = fSlow83 * fRec12[0];
			fRec14[IOTA0 & 4095] = fSlow83 * fRec11[0];
			int iTemp60 = faust_wrap_sub(1, iTemp10);
			int iTemp61 = faust_wrap_mul(iSlow49, faust_wrap_mul((fSlow22 != fVec1[1]) * (fRec26[0] > 0.5f), iTemp60));
			iVec13[0] = iTemp61;
			fVec14[0] = fTemp26 * (fTemp27 * (fTemp28 * (0.041666668f * fTemp31 * fRec13[(faust_wrap_sub(IOTA0, iTemp30)) & 4095] - 0.16666667f * fTemp32 * fRec13[(faust_wrap_sub(IOTA0, iTemp33)) & 4095]) + 0.25f * fTemp34 * fRec13[(faust_wrap_sub(IOTA0, iTemp35)) & 4095]) - 0.16666667f * fTemp36 * fRec13[(faust_wrap_sub(IOTA0, iTemp37)) & 4095]) + 0.041666668f * fTemp38 * fRec13[(faust_wrap_sub(IOTA0, iTemp39)) & 4095];
			float fTemp62 = fRec10[1] + fVec14[1];
			int iTemp63 = faust_wrap_add(-1, faust_wrap_mul(2, fTemp62 >= 0.0f));
			iRec15[0] = ((iTemp61) ? iTemp63 : iRec15[1]);
			float fTemp64 = std::fabs(fTemp62);
			fRec16[0] = std::max<float>(fTemp64, fConst35 * fRec16[1] + fConst43 * fTemp64);
			float fTemp65 = 3.0f * fRec16[0];
			fRec17[0] = ((iTemp10) ? std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow85 - fTemp65))) : fRec17[1]);
			float fTemp66 = std::floor(0.5f + fRec28[0]);
			fVec15[0] = fTemp66;
			int iTemp67 = faust_wrap_mul(iSlow59, fTemp66 != fVec15[1]);
			iVec16[0] = iTemp67;
			iRec35[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec35[1], iRec35[1] > 0), iTemp67 <= iVec16[1]), iTemp67 > iVec16[1]);
			float fTemp68 = static_cast<float>(iRec35[0]);
			float fTemp69 = 0.006f * std::max<float>(0.0f, std::min<float>(fConst46 * fTemp68, 1.0f + fConst47 * (fConst45 - fTemp68))) * static_cast<float>(iTemp63);
			iRec36[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec36[1], iRec36[1] > 0), iTemp61 <= iVec13[1]), iTemp61 > iVec13[1]);
			float fTemp70 = static_cast<float>(iRec36[0]);
			float fTemp71 = fSlow86 * std::max<float>(0.0f, std::min<float>(fConst33 * fTemp70, 1.0f + fConst48 * (fConst32 - fTemp70))) * static_cast<float>(iRec15[0]) * std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (fSlow88 - fTemp65)));
			float fTemp72 = std::max<float>(0.0f, std::min<float>(fSlow100 * fTemp12, 1.0f + fSlow101 * (fSlow99 - fTemp12)));
			fVec17[0] = fTemp72;
			fRec37[0] = -(fSlow97 * (fSlow98 * fRec37[1] - (fTemp72 + fVec17[1])));
			int iTemp73 = (faust_wrap_sub(1, iVec0[1])) | iTemp11;
			float fTemp74 = ((iTemp73) ? 0.0f : fRec39[1] + fConst49 * fTemp42);
			fRec39[0] = fTemp74 - std::floor(fTemp74);
			float fTemp75 = ((iTemp73) ? 0.0f : fRec40[1] + fConst50 * fTemp42);
			fRec40[0] = fTemp75 - std::floor(fTemp75);
			float fTemp76 = ((iTemp73) ? 0.0f : fRec41[1] + fConst51 * fTemp42);
			fRec41[0] = fTemp76 - std::floor(fTemp76);
			float fTemp77 = ((iTemp73) ? 0.0f : fRec42[1] + fConst52 * fTemp42);
			fRec42[0] = fTemp77 - std::floor(fTemp77);
			int iTemp78 = iTemp11 > iVec7[1];
			iVec19[0] = iTemp78;
			iRec43[0] = faust_wrap_add(iTemp78, faust_wrap_mul(faust_wrap_add(iRec43[1], iRec43[1] > 0), iTemp11 <= iVec7[1]));
			float fTemp79 = static_cast<float>(iRec43[0]);
			float fTemp80 = std::max<float>(0.0f, std::min<float>(fTemp79, 1.0f + fConst46 * (1.0f - fTemp79)));
			float fTemp81 = std::max<float>(std::min<float>(0.0005681818f / fTemp42, 0.002f), 0.00015f);
			float fTemp82 = fConst0 * fTemp81;
			fRec45[0] = ((iTemp78 > 0) ? fTemp82 : std::max<float>(0.0f, -1.0f + fRec45[1]));
			iRec46[0] = (iTemp78 > iVec19[1]) + faust_wrap_mul(faust_wrap_add(iRec46[1], iRec46[1] > 0), iTemp78 <= iVec19[1]);
			float fTemp83 = static_cast<float>(iRec46[0]);
			float fTemp84 = std::max<float>(1.0f, fTemp82);
			float fTemp85 = std::max<float>(0.0f, std::min<float>(fTemp83 / fTemp84, 1.0f + (fTemp84 - fTemp83) / std::max<float>(1.0f, fConst53 / fTemp42)));
			fVec20[0] = fTemp85;
			fRec47[0] = ((iTemp78) ? fVec20[1] : fRec47[1]);
			float fTemp86 = (((fConst34 * (fRec45[0] / fTemp81)) > 0.0f) ? fTemp85 + fConst34 * (fRec45[0] * (fRec47[0] - fTemp85) / fTemp81) : fTemp85);
			fVec21[0] = fTemp86;
			fRec44[0] = ((iTemp11) ? 0.33333334f * fVec21[1] : fRec44[1]);
			fRec48[0] = ((iTemp11) ? 0.33333334f * (fVec21[1] - fVec21[2]) : fRec48[1]);
			float fTemp87 = 1.0f - fTemp80;
			float fTemp88 = fTemp80 * (fRec44[0] + fConst44 * fRec48[0] * fTemp87);
			float fTemp89 = fSlow95 * fRec37[0] + 0.10948905f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec39[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec40[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec41[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec42[0])]) * (fTemp88 + fTemp87 * (0.33333334f * fTemp86 - fTemp88));
			iRec56[0] = std::min<int>(4095, faust_wrap_add(1, faust_wrap_mul(iTemp60, iRec56[1])));
			iRec59[0] = faust_wrap_add(1, iRec59[1]);
			iRec60[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec60[1]));
			fRec58[0] = (((iRec59[1] % iConst58) == 0) ? 4.656613e-10f * static_cast<float>(iRec60[0]) : fRec58[1]);
			float fTemp91 = ((fRec58[0] != fRec58[1]) ? fConst57 : -1.0f + fRec61[1]);
			fRec61[0] = fTemp91;
			fRec57[0] = ((fTemp91 > 0.0f) ? fRec57[1] + (fRec58[0] - fRec57[1]) / fTemp91 : fRec58[0]);
			fRec62[0] = ((iTemp11 > 0) ? fConst44 : std::max<float>(0.0f, -1.0f + fRec62[1]));
			float fTemp92 = std::max<float>(0.0f, std::min<float>(fConst46 * fTemp79, 1.0f + fSlow113 * (fConst45 - fTemp79)));
			fVec22[0] = fTemp92;
			fRec63[0] = ((iTemp11) ? fVec22[1] : fRec63[1]);
			float fTemp93 = fSlow108 * (fSlow110 * ftbl1DSP_GuitarSIG1[(faust_wrap_add(iSlow111, iRec56[0])) & 8191] + fSlow112 * fRec57[0]) * (((fConst59 * fRec62[0]) > 0.0f) ? fTemp92 + fConst59 * fRec62[0] * (fRec63[0] - fTemp92) : fTemp92);
			fVec23[0] = fTemp93;
			fRec50[0] = -(fSlow106 * (fSlow107 * fRec50[1] - fSlow105 * (fTemp93 - fVec23[1])));
			fRec49[0] = -(fSlow103 * (fSlow104 * fRec49[1] - (fRec50[1] + fRec50[0])));
			float fTemp94 = 1.0f - fRec26[0];
			float fTemp95 = fSlow92 * fTemp89 + fRec49[0] * fTemp94;
			float fTemp96 = fSlow90 * fRec17[0] * fTemp95;
			float fTemp97 = fTemp0 + fTemp69 + fTemp71 + fVec14[1] + fTemp96;
			fVec24[IOTA0 & 4095] = fTemp97;
			fRec18[0] = fTemp46 * (fTemp47 * (fTemp48 * (0.041666668f * fTemp51 * fVec24[(faust_wrap_sub(IOTA0, iTemp50)) & 4095] - 0.16666667f * fTemp52 * fVec24[(faust_wrap_sub(IOTA0, iTemp53)) & 4095]) + 0.25f * fTemp54 * fVec24[(faust_wrap_sub(IOTA0, iTemp55)) & 4095]) - 0.16666667f * fTemp56 * fVec24[(faust_wrap_sub(IOTA0, iTemp57)) & 4095]) + 0.041666668f * fTemp58 * fVec24[(faust_wrap_sub(IOTA0, iTemp59)) & 4095];
			fRec19[IOTA0 & 4095] = fTemp0 + fTemp69 + fTemp71 + fRec10[1] + fTemp96;
			fRec64[0] = fSlow32 * fTemp3 + fConst29 * fTemp2 * fRec64[1];
			float fTemp98 = fSlow31 * fRec17[0] * (fSlow89 * fTemp95 + fSlow114 * fTemp89 * fTemp94 * (fSlow115 + fSlow116 * fRec64[0])) + fTemp69 + fRec10[1] + fTemp71;
			float fTemp99 = fTemp0 + fTemp98;
			fVec25[IOTA0 & 1023] = fTemp99;
			float fTemp100 = fSlow19 * (fTemp0 - (fSlow29 * fVec25[(faust_wrap_sub(IOTA0, iSlow118)) & 1023] + fSlow119 * fVec25[(faust_wrap_sub(IOTA0, iSlow120)) & 1023]) + fTemp98) + fSlow121 * (fTemp0 - (fSlow124 * fVec25[(faust_wrap_sub(IOTA0, iSlow126)) & 1023] + fSlow127 * fVec25[(faust_wrap_sub(IOTA0, iSlow128)) & 1023]) + fTemp98) + fSlow129 * (fTemp0 - (fSlow132 * fVec25[(faust_wrap_sub(IOTA0, iSlow134)) & 1023] + fSlow135 * fVec25[(faust_wrap_sub(IOTA0, iSlow136)) & 1023]) + fTemp98 + fTemp0 - (fSlow139 * fVec25[(faust_wrap_sub(IOTA0, iSlow141)) & 1023] + fSlow142 * fVec25[(faust_wrap_sub(IOTA0, iSlow143)) & 1023]) + fTemp98);
			fVec26[0] = fTemp100;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp100 + fConst60 * fVec26[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst61 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow144 * fRec2[2] + fSlow145 * fRec2[1]);
			float fTemp101 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec27[0] = fTemp101;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp101 + fVec27[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst62 * fRec0[1]);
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
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec25[1] = fRec25[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fVec8[1] = fVec8[0];
			fVec9[1] = fVec9[0];
			fRec6[1] = fRec6[0];
			fRec32[1] = fRec32[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fVec10[1] = fVec10[0];
			fRec9[1] = fRec9[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec10[1] = fRec10[0];
			fVec11[1] = fVec11[0];
			fRec11[1] = fRec11[0];
			fVec12[1] = fVec12[0];
			fRec12[1] = fRec12[0];
			iVec13[1] = iVec13[0];
			fVec14[1] = fVec14[0];
			iRec15[1] = iRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fVec15[1] = fVec15[0];
			iVec16[1] = iVec16[0];
			iRec35[1] = iRec35[0];
			iRec36[1] = iRec36[0];
			fVec17[1] = fVec17[0];
			fRec37[1] = fRec37[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			iVec19[1] = iVec19[0];
			iRec43[1] = iRec43[0];
			fRec45[1] = fRec45[0];
			iRec46[1] = iRec46[0];
			fVec20[1] = fVec20[0];
			fRec47[1] = fRec47[0];
			fVec21[2] = fVec21[1];
			fVec21[1] = fVec21[0];
			fRec44[1] = fRec44[0];
			fRec48[1] = fRec48[0];
			iRec56[1] = iRec56[0];
			iRec59[1] = iRec59[0];
			iRec60[1] = iRec60[0];
			fRec58[1] = fRec58[0];
			fRec61[1] = fRec61[0];
			fRec57[1] = fRec57[0];
			fRec62[1] = fRec62[0];
			fVec22[1] = fVec22[0];
			fRec63[1] = fRec63[0];
			fVec23[1] = fVec23[0];
			fRec50[1] = fRec50[0];
			fRec49[1] = fRec49[0];
			fRec18[1] = fRec18[0];
			fRec64[1] = fRec64[0];
			fVec26[1] = fVec26[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec27[1] = fVec27[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
