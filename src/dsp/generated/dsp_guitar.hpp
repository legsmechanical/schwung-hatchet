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
	
	int iVec16[2];
	int iRec40[2];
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
			iVec16[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iRec40[l49] = 0;
		}
	}
	
	void fillDSP_GuitarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec16[0] = 1;
			iRec40[0] = (faust_wrap_add(iVec16[1], iRec40[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec40[0]));
			iVec16[1] = iVec16[0];
			iRec40[1] = iRec40[0];
		}
	}

};

static DSP_GuitarSIG0* newDSP_GuitarSIG0() { return (DSP_GuitarSIG0*)new DSP_GuitarSIG0(); }
static void deleteDSP_GuitarSIG0(DSP_GuitarSIG0* dsp) { delete dsp; }

static float DSP_Guitar_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0DSP_GuitarSIG0[65536];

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
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fEntry2;
	float fConst26;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT fHslider2;
	float fConst27;
	float fRec20[2];
	FAUSTFLOAT fEntry4;
	float fVec2[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fButton1;
	float fRec22[2];
	FAUSTFLOAT fButton2;
	float fRec23[2];
	float fConst28;
	float fRec21[2];
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT fEntry7;
	float fVec3[2];
	float fVec4[2];
	float fRec24[2];
	FAUSTFLOAT fButton3;
	float fRec25[2];
	FAUSTFLOAT fEntry8;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry9;
	float fConst29;
	float fRec26[2];
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst30;
	float fConst31;
	float fConst32;
	int iVec5[2];
	int iVec6[2];
	int iRec27[2];
	float fConst33;
	FAUSTFLOAT fEntry10;
	float fRec28[2];
	int iRec30[2];
	int IOTA0;
	float fVec7[8192];
	FAUSTFLOAT fEntry11;
	float fRec29[2];
	FAUSTFLOAT fHslider6;
	float fRec31[2];
	float fConst34;
	float fConst35;
	float fConst36;
	FAUSTFLOAT fHslider7;
	float fVec8[8192];
	float fRec33[2];
	float fRec32[2];
	float fConst37;
	float fRec6[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fButton4;
	float fRec35[2];
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fEntry12;
	FAUSTFLOAT fButton5;
	float fRec36[2];
	FAUSTFLOAT fButton6;
	float fRec37[2];
	float fVec9[2];
	float fConst38;
	float fRec38[2];
	float fRec34[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fVec10[2];
	float fConst42;
	float fRec7[2];
	float fVec11[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fVec12[2];
	float fRec11[2];
	float fRec12[4096];
	float fVec13[2];
	float fRec13[2];
	float fRec14[4096];
	float fVec14[2];
	float fConst43;
	float fRec15[2];
	int iVec15[2];
	int iRec16[2];
	float fConst44;
	float fConst45;
	float fConst46;
	int iRec39[2];
	float fConst47;
	float fConst48;
	float fRec41[2];
	float fConst49;
	float fRec42[2];
	float fConst50;
	float fRec43[2];
	float fConst51;
	float fRec44[2];
	int iVec17[2];
	int iRec45[2];
	float fConst52;
	float fConst53;
	float fConst54;
	FAUSTFLOAT fHslider10;
	float fRec47[2];
	int iRec48[2];
	float fConst55;
	float fVec18[2];
	float fRec49[2];
	float fVec19[3];
	float fRec46[2];
	float fRec50[2];
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fButton7;
	float fRec51[2];
	FAUSTFLOAT fButton8;
	float fRec52[2];
	FAUSTFLOAT fButton9;
	float fRec53[2];
	float fVec20[8192];
	float fRec54[2];
	float fVec21[8192];
	float fRec55[2];
	float fVec22[8192];
	float fRec57[2];
	int iRec61[2];
	float fConst56;
	int iConst57;
	int iRec62[2];
	float fRec60[2];
	float fRec63[2];
	float fRec59[2];
	float fConst58;
	float fRec64[2];
	float fVec23[2];
	float fRec65[2];
	float fVec24[8192];
	float fRec66[2];
	float fVec25[2];
	float fRec58[2];
	float fRec56[2];
	float fRec17[4096];
	float fVec26[4096];
	float fRec18[2];
	FAUSTFLOAT fHslider12;
	float fVec27[1024];
	float fConst59;
	float fVec28[2];
	float fConst60;
	float fRec5[2];
	float fConst61;
	float fRec4[2];
	float fRec3[2];
	float fRec2[3];
	float fVec29[2];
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
		deleteDSP_GuitarSIG0(sig0);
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
		fConst26 = std::exp(-(5e+02f / fConst0));
		fConst27 = std::exp(-(1e+03f / fConst0));
		fConst28 = 1.0f / fConst0;
		fConst29 = std::exp(-(1e+02f / fConst0));
		fConst30 = 0.001f * fConst0;
		fConst31 = std::max<float>(1.0f, fConst30);
		fConst32 = 1.0f / fConst31;
		fConst33 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst34 = std::exp(-(333.33334f / fConst0));
		fConst35 = 1.0f - fConst34;
		fConst36 = 0.0011363636f * fConst0;
		fConst37 = 0.013620974f * fConst0;
		fConst38 = 0.002f * fConst0;
		fConst39 = std::max<float>(1.0f, 0.0005f * fConst0);
		fConst40 = 1.0f / fConst39;
		fConst41 = 1.0f / std::max<float>(1.0f, 0.004f * fConst0);
		fConst42 = 12566.371f / fConst14;
		fConst43 = 1.0f - fConst29;
		fConst44 = 0.0003f * fConst0;
		fConst45 = std::max<float>(1.0f, fConst44);
		fConst46 = 1.0f / fConst45;
		fConst47 = 1.0f / std::max<float>(1.0f, 0.0015f * fConst0);
		fConst48 = 4.4e+02f / fConst0;
		fConst49 = 8.8e+02f / fConst0;
		fConst50 = 1.32e+03f / fConst0;
		fConst51 = 1.76e+03f / fConst0;
		fConst52 = 0.0002f * fConst0;
		fConst53 = std::max<float>(1.0f, fConst52);
		fConst54 = 1.0f / fConst53;
		fConst55 = 0.0045454544f * fConst0;
		fConst56 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst57 = static_cast<int>(fConst56);
		fConst58 = 5e+03f / fConst0;
		fConst59 = 0.0022727272f * fConst0;
		fConst60 = fConst24 - fConst12;
		fConst61 = fConst20 - fConst12;
		fConst62 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry2 = static_cast<FAUSTFLOAT>(4e+01f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(36.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(35.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(6e+01f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry11 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(4e+01f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider9 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry12 = static_cast<FAUSTFLOAT>(0.0f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fButton6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider10 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fButton7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton8 = static_cast<FAUSTFLOAT>(0.0f);
		fButton9 = static_cast<FAUSTFLOAT>(0.0f);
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
			fRec20[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec22[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec21[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec24[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec25[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec26[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec19[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			iVec5[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			iVec6[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			iRec27[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec28[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			iRec30[l17] = 0;
		}
		IOTA0 = 0;
		for (int l18 = 0; l18 < 8192; l18 = faust_wrap_add(l18, 1)) {
			fVec7[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec29[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec31[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 8192; l21 = faust_wrap_add(l21, 1)) {
			fVec8[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec33[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec32[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec6[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec35[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec36[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec37[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fVec9[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec38[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec34[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fVec10[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec7[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fVec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec8[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec9[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec10[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec12[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec11[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 4096; l39 = faust_wrap_add(l39, 1)) {
			fRec12[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fVec13[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec13[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = faust_wrap_add(l42, 1)) {
			fRec14[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fVec14[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec15[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			iVec15[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			iRec16[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			iRec39[l47] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec41[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec42[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec43[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec44[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			iVec17[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			iRec45[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec47[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iRec48[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fVec18[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec49[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 3; l60 = faust_wrap_add(l60, 1)) {
			fVec19[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec46[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec50[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec51[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec52[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec53[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 8192; l66 = faust_wrap_add(l66, 1)) {
			fVec20[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec54[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = faust_wrap_add(l68, 1)) {
			fVec21[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec55[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 8192; l70 = faust_wrap_add(l70, 1)) {
			fVec22[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec57[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			iRec61[l72] = 0;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			iRec62[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec60[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec63[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec59[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fRec64[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fVec23[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec65[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 8192; l80 = faust_wrap_add(l80, 1)) {
			fVec24[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec66[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fVec25[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec58[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec56[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 4096; l85 = faust_wrap_add(l85, 1)) {
			fRec17[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 4096; l86 = faust_wrap_add(l86, 1)) {
			fVec26[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec18[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 1024; l88 = faust_wrap_add(l88, 1)) {
			fVec27[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			fVec28[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec5[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fRec4[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec3[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 3; l93 = faust_wrap_add(l93, 1)) {
			fRec2[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fVec29[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fRec1[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec0[l96] = 0.0f;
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
		ui_interface->addNumEntry("Aftertouch", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Finger", &fButton9);
		ui_interface->addButton("Articulation_Frets", &fButton3);
		ui_interface->addButton("Articulation_Glide", &fButton2);
		ui_interface->addButton("Articulation_Legato", &fButton1);
		ui_interface->addButton("Articulation_Mute", &fButton5);
		ui_interface->addButton("Articulation_Pick", &fButton8);
		ui_interface->addButton("Articulation_Ring", &fButton4);
		ui_interface->addButton("Articulation_Slap", &fButton7);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "unit", "%");
		ui_interface->addHorizontalSlider("Loose", &fHslider5, FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("ModWheel", &fEntry12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Position", &fHslider7, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Pick_Up", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Pickup_Config", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("String_Open", &fEntry2, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Take", &fEntry11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("Transpose", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton0);
		ui_interface->declare(&fHslider9, "220", "");
		ui_interface->declare(&fHslider9, "export", "Sustain");
		ui_interface->declare(&fHslider9, "group", "Bass");
		ui_interface->declare(&fHslider9, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider9, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "230", "");
		ui_interface->declare(&fHslider1, "export", "String Brightness");
		ui_interface->declare(&fHslider1, "group", "Bass");
		ui_interface->declare(&fHslider1, "unit", "%");
		ui_interface->addHorizontalSlider("Brightness", &fHslider1, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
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
		ui_interface->declare(&fHslider3, "280", "");
		ui_interface->declare(&fHslider3, "export", "Glide Time");
		ui_interface->declare(&fHslider3, "group", "Bass");
		ui_interface->declare(&fHslider3, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider3, FAUSTFLOAT(35.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "290", "");
		ui_interface->declare(&fHslider10, "export", "Pick Depth");
		ui_interface->declare(&fHslider10, "group", "Bass");
		ui_interface->declare(&fHslider10, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Depth", &fHslider10, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider6, "310", "");
		ui_interface->declare(&fHslider6, "export", "Fine Tune");
		ui_interface->declare(&fHslider6, "group", "MIDI");
		ui_interface->declare(&fHslider6, "unit", "c");
		ui_interface->addHorizontalSlider("Fine_Tune", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "320", "");
		ui_interface->declare(&fHslider2, "export", "Aftertouch Range");
		ui_interface->declare(&fHslider2, "group", "MIDI");
		ui_interface->declare(&fHslider2, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_Afterouch_range", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "330", "");
		ui_interface->declare(&fHslider4, "export", "PitchWheel Range");
		ui_interface->declare(&fHslider4, "group", "MIDI");
		ui_interface->declare(&fHslider4, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_PitchWheel_range", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gain", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("gate", &fButton6);
		ui_interface->addNumEntry("key", &fEntry4, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(128.0f), FAUSTFLOAT(1.0f));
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
		float fSlow21 = 1.0f - 2.0f * fSlow20;
		float fSlow22 = static_cast<float>(fEntry2);
		int iSlow23 = fSlow22 < 53.0f;
		float fSlow24 = (0.1f - 0.0006f * static_cast<float>(fHslider1)) * ((iSlow23) ? 1.3f : 0.75f);
		float fSlow25 = 5.0f * fSlow24;
		float fSlow26 = static_cast<float>(fButton0);
		float fSlow27 = static_cast<float>(fEntry3) * static_cast<float>(fHslider2);
		float fSlow28 = static_cast<float>(fEntry4);
		float fSlow29 = 0.001f * static_cast<float>(fHslider3);
		float fSlow30 = static_cast<float>(fButton1);
		float fSlow31 = static_cast<float>(fButton2);
		float fSlow32 = static_cast<float>(fEntry5) - static_cast<float>(fEntry6);
		float fSlow33 = 48.0f * fSlow32 * static_cast<float>(((48.0f * fSlow32) != 0.0f) > 0);
		float fSlow34 = static_cast<float>(fEntry7);
		float fSlow35 = static_cast<float>(fButton3);
		float fSlow36 = static_cast<float>(fEntry8) + static_cast<float>(fHslider4) * static_cast<float>(fEntry9);
		float fSlow37 = static_cast<float>(fHslider5);
		int iSlow38 = (fSlow28 >= 38.0f) * (fSlow28 <= 88.0f);
		float fSlow39 = static_cast<float>(fEntry10);
		int iSlow40 = std::min<int>(8192, std::max<int>(0, faust_wrap_add(faust_wrap_mul(29, static_cast<int>(fSlow22)), faust_wrap_mul(977, static_cast<int>(static_cast<float>(fEntry11))))));
		float fSlow41 = 0.01f * static_cast<float>(fHslider6);
		float fSlow42 = std::pow(2.0f, 0.083333336f * (fSlow22 + -69.0f));
		float fSlow43 = fConst36 * ((0.0023f * static_cast<float>(fHslider7) + 0.07f) / fSlow42);
		float fSlow44 = 0.003f * fSlow37;
		float fSlow45 = 0.246f * fSlow37;
		float fSlow46 = 0.01f * static_cast<float>(fHslider8);
		float fSlow47 = static_cast<float>(fButton4);
		float fSlow48 = 0.01f * static_cast<float>(fHslider9);
		float fSlow49 = fSlow48 + static_cast<float>(fEntry12) * (-1.0f - fSlow48);
		float fSlow50 = ((iSlow23) ? 1.15f : 0.9f);
		float fSlow51 = static_cast<float>(fButton5);
		float fSlow52 = static_cast<float>(fButton6);
		float fSlow53 = 0.005f * fSlow37;
		int iSlow54 = fSlow52 > 0.5f;
		float fSlow55 = static_cast<float>(fHslider10) * fSlow20;
		float fSlow56 = 1.0f - 0.0018f * fSlow55;
		float fSlow57 = 0.33333334f * fSlow56;
		float fSlow58 = 0.0012f * fSlow37 * fSlow56;
		float fSlow59 = 0.01f * static_cast<float>(fHslider11);
		float fSlow60 = static_cast<float>(fButton7);
		float fSlow61 = static_cast<float>(fButton8);
		float fSlow62 = static_cast<float>(fButton9);
		float fSlow63 = 0.004f * fSlow37;
		float fSlow64 = 0.001f * fSlow37;
		float fSlow65 = fConst4 * (26.0f * fSlow55 + 6e+03f);
		float fSlow66 = 0.0035f * fSlow37;
		float fSlow67 = 1.0f / std::tan(fConst4 * (3.0f * fSlow55 + 5e+02f));
		float fSlow68 = 1.0f / (fSlow67 + 1.0f);
		float fSlow69 = 1.0f - fSlow67;
		float fSlow70 = fConst30 * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow55);
		float fSlow71 = 0.002f * fSlow37;
		float fSlow72 = 0.03f * static_cast<float>(fHslider12);
		float fSlow73 = 1.5f - fSlow72;
		float fSlow74 = fConst59 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.236f : 0.062f) : ((iSlow11) ? 0.062f : ((iSlow12) ? 0.221f : 0.046f))) : ((iSlow5) ? ((iSlow8) ? 0.046f : ((iSlow9) ? 0.25f : 0.151f)) : ((iSlow6) ? 0.151f : 0.063f - 0.02f * (std::min<float>(1.0f, std::max<float>(0.0f, 0.041666668f * (fSlow22 + -4e+01f))) + -0.5f)))) / fSlow42);
		float fSlow75 = ((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.625f) : ((iSlow11) ? 0.0f : fSlow18)) : ((iSlow5) ? ((iSlow8) ? 0.75f : ((iSlow9) ? 0.0f : 0.5f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.5f : 0.0f))));
		float fSlow76 = fConst59 * (((iSlow4) ? ((iSlow10) ? ((iSlow13) ? 0.0f : 0.236f) : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.249f : 0.074f))) : ((iSlow5) ? ((iSlow8) ? 0.074f : ((iSlow9) ? 0.0f : 0.25f)) : ((iSlow6) ? 0.0f : ((iSlow7) ? 0.151f : 0.0f)))) / fSlow42);
		float fSlow77 = ((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.375f))) : 0.0f);
		float fSlow78 = fConst59 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.221f))) : 0.0f) / fSlow42);
		float fSlow79 = fConst59 * (((iSlow4) ? ((iSlow10) ? 0.0f : ((iSlow11) ? 0.0f : ((iSlow12) ? 0.0f : 0.249f))) : 0.0f) / fSlow42);
		float fSlow80 = (fSlow16 - fSlow14) / fSlow15 + 1.0f;
		float fSlow81 = 2.0f * (1.0f - 1.0f / DSP_Guitar_faustpower2_f(fSlow15));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec1[0] = fSlow26;
			float fTemp1 = static_cast<float>(fSlow26 <= fVec1[1]);
			float fTemp2 = 1.0f - fConst27 * fTemp1;
			fRec20[0] = fSlow27 * fTemp2 + fConst27 * fTemp1 * fRec20[1];
			fVec2[0] = fSlow28;
			fRec22[0] = fSlow30 * fTemp2 + fConst27 * fTemp1 * fRec22[1];
			fRec23[0] = fSlow31 * fTemp2 + fConst27 * fTemp1 * fRec23[1];
			float fTemp3 = fSlow29 * std::max<float>(fRec22[0], fRec23[0]);
			int iTemp4 = std::fabs(fTemp3) < 1.1920929e-07f;
			float fTemp5 = ((iTemp4) ? 0.0f : std::exp(-(fConst28 / ((iTemp4) ? 1.0f : fTemp3))));
			fRec21[0] = fSlow28 * (1.0f - fTemp5) + fTemp5 * fRec21[1];
			fVec3[0] = fSlow34;
			float fTemp6 = ((fSlow34 > fVec3[1]) ? fSlow34 : 0.0f);
			fVec4[0] = fTemp6;
			int iTemp7 = fTemp6 > fVec4[1];
			fRec24[0] = fSlow33 + fRec24[1] * static_cast<float>(iTemp7 == 0);
			float fTemp8 = fRec21[0] + fConst28 * fRec24[0];
			fRec25[0] = fSlow35 * fTemp2 + fConst27 * fTemp1 * fRec25[1];
			float fTemp9 = std::floor(fTemp8);
			float fTemp10 = fTemp8 - fTemp9;
			float fTemp11 = 1.0f - fConst29 * fTemp1;
			fRec26[0] = fSlow36 * fTemp11 + fConst29 * fTemp1 * fRec26[1];
			fRec19[0] = (1.0f - fConst26 * fTemp1) * std::min<float>(88.0f, std::max<float>(38.0f, fRec20[0] + fTemp8 + fRec25[0] * (fTemp9 + ((fTemp10 < 0.4125f) ? 0.0f : ((fTemp10 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp9 + fTemp8) : 1.0f)) - fTemp8) + fRec26[0])) + fConst26 * fTemp1 * fRec19[1];
			int iTemp12 = ((iSlow38) ? iTemp7 : 0);
			iVec5[0] = iTemp12;
			int iTemp13 = iTemp12 > iVec5[1];
			iVec6[0] = iTemp13;
			iRec27[0] = faust_wrap_add(iTemp13, faust_wrap_mul(faust_wrap_add(iRec27[1], iRec27[1] > 0), iTemp12 <= iVec5[1]));
			float fTemp14 = static_cast<float>(iRec27[0]);
			fRec28[0] = ((iTemp7) ? fTemp6 : fRec28[1]);
			float fTemp15 = std::max<float>(fSlow39, fRec28[0]);
			int iTemp16 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iRec30[1]));
			int iTemp17 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp16));
			int iTemp18 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp17));
			int iTemp19 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp18));
			int iTemp20 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp19));
			iRec30[0] = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp20));
			fVec7[IOTA0 & 8191] = static_cast<float>(iTemp17);
			fRec29[0] = ((iTemp12) ? 4.656613e-10f * fVec7[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec29[1]);
			float fTemp21 = fRec19[0] + fSlow37 * (0.002f * std::max<float>(0.0f, std::min<float>(fConst32 * fTemp14, 1.0f + fConst33 * (fConst31 - fTemp14))) * DSP_Guitar_faustpower2_f(fTemp15) + 0.0003f * fRec29[0]);
			fRec31[0] = fSlow41 * fTemp11 + fConst29 * fTemp1 * fRec31[1];
			float fTemp22 = std::pow(2.0f, 0.083333336f * (-69.0f + fTemp21)) * std::pow(2.0f, 0.083333336f * fRec31[0]);
			float fTemp23 = std::max<float>(2e+01f, 4.4e+02f * fTemp22);
			float fTemp24 = std::min<float>(1.0f, std::pow(6e+01f / fTemp23, 1.25f));
			float fTemp25 = fSlow25 * fTemp24;
			float fTemp26 = fConst36 / fTemp22;
			fVec8[IOTA0 & 8191] = static_cast<float>(iRec30[0]);
			fRec33[0] = ((iTemp12) ? 4.656613e-10f * fVec8[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec33[1]);
			fRec32[0] = fConst35 * std::min<float>(0.5f * (-4.5f - fTemp25 + fTemp26), std::max<float>(1.5f, fSlow43 * (1.0f + fSlow44 * fRec33[0]))) + fConst34 * fRec32[1];
			float fTemp27 = fTemp25 + fRec32[0];
			float fTemp28 = -5.999995f - fTemp27 + fTemp26;
			float fTemp29 = fTemp27 + std::floor(fTemp28);
			float fTemp30 = -8.5f - fTemp29 + fTemp26;
			float fTemp31 = -7.5f - fTemp29 + fTemp26;
			float fTemp32 = -6.5f - fTemp29 + fTemp26;
			int iTemp33 = static_cast<int>(fTemp28);
			int iTemp34 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, iTemp33)))));
			float fTemp35 = -5.5f - fTemp29 + fTemp26;
			float fTemp36 = -4.5f - fTemp29 + fTemp26;
			int iTemp37 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp33))))));
			float fTemp38 = fTemp36 * fTemp35;
			int iTemp39 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp33))))));
			float fTemp40 = fTemp38 * fTemp32;
			int iTemp41 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp33))))));
			float fTemp42 = fTemp40 * fTemp31;
			int iTemp43 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp33))))));
			fRec6[0] = fTemp30 * (fTemp31 * (fTemp32 * (0.041666668f * fRec12[(faust_wrap_sub(IOTA0, iTemp34)) & 4095] * fTemp35 - 0.16666667f * fTemp36 * fRec12[(faust_wrap_sub(IOTA0, iTemp37)) & 4095]) + 0.25f * fTemp38 * fRec12[(faust_wrap_sub(IOTA0, iTemp39)) & 4095]) - 0.16666667f * fTemp40 * fRec12[(faust_wrap_sub(IOTA0, iTemp41)) & 4095]) + 0.041666668f * fTemp42 * fRec12[(faust_wrap_sub(IOTA0, iTemp43)) & 4095];
			float fTemp44 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec18[1]));
			fRec35[0] = fSlow47 * fTemp2 + fConst27 * fTemp1 * fRec35[1];
			fRec36[0] = fSlow51 * fTemp2 + fConst27 * fTemp1 * fRec36[1];
			float fTemp45 = std::pow(1e+01f, -(0.025f * ((6e+01f + fSlow49 * (-6e+01f + fSlow50 * (6.0f + 0.04f * (-38.0f + fTemp21)))) / fTemp23))) * std::pow(1e+01f, -(4.25f * (fRec36[0] / fTemp23)));
			float fTemp46 = std::exp(-(std::exp(-0.36651292f + std::max<float>(fSlow46, fRec35[0]) * (0.36651292f + std::log(std::max<float>(1e-06f, -(std::log(fTemp45))))))));
			fRec37[0] = fSlow52 * fTemp2 + fConst27 * fTemp1 * fRec37[1];
			float fTemp47 = fTemp46 + fRec37[0] * (fTemp45 - fTemp46);
			fVec9[0] = fTemp47;
			float fTemp48 = ((fTemp47 != fVec9[1]) ? fConst38 : -1.0f + fRec38[1]);
			fRec38[0] = fTemp48;
			fRec34[0] = ((fTemp48 > 0.0f) ? fRec34[1] + (fTemp47 - fRec34[1]) / fTemp48 : fTemp47);
			float fTemp49 = 1.0f - fSlow53 * std::max<float>(0.0f, std::min<float>(fConst40 * fTemp14, 1.0f + fConst41 * (fConst39 - fTemp14)));
			float fTemp50 = fTemp44 * (1.0f - fSlow45 * (DSP_Guitar_faustpower2_f(fTemp44) / fTemp23)) * fRec34[0] * fTemp49;
			fVec10[0] = fTemp50;
			float fTemp51 = std::min<float>(0.0f, std::max<float>(-1.0f, -(fSlow24 * fTemp24)));
			float fTemp52 = std::tan(fConst13 * std::pow(3.25f, -fTemp51));
			float fTemp53 = fConst42 * fTemp52;
			float fTemp54 = fConst12 + fTemp53;
			float fTemp55 = fTemp53 - fConst12;
			fRec7[0] = -(fConst22 * (fTemp50 * fTemp54 + fVec10[1] * fTemp55 + fConst23 * fRec7[1]));
			float fTemp56 = std::tan(fConst13 * std::pow(3.25f, 1.0f - fTemp51));
			float fTemp57 = fConst42 * fTemp56;
			float fTemp58 = fConst12 + fTemp57;
			fVec11[0] = fRec7[0] / fTemp52;
			float fTemp59 = fTemp57 - fConst12;
			fRec8[0] = -(fConst16 * (fConst17 * fRec8[1] - fConst14 * (fRec7[0] * fTemp58 / fTemp52 + fVec11[1] * fTemp59)));
			float fTemp60 = -1.499995f + fRec32[0];
			float fTemp61 = std::floor(fTemp60);
			float fTemp62 = -4.0f - fTemp61 + fRec32[0];
			float fTemp63 = -3.0f - fTemp61 + fRec32[0];
			float fTemp64 = -2.0f - fTemp61 + fRec32[0];
			int iTemp65 = static_cast<int>(fTemp60);
			int iTemp66 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, iTemp65)))));
			float fTemp67 = -1.0f - fTemp61 + fRec32[0];
			float fTemp68 = fRec32[0] - fTemp61;
			int iTemp69 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp65))))));
			float fTemp70 = fTemp68 * fTemp67;
			int iTemp71 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp65))))));
			float fTemp72 = fTemp70 * fTemp64;
			int iTemp73 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp65))))));
			float fTemp74 = fTemp72 * fTemp63;
			int iTemp75 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst37, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp65))))));
			fRec9[0] = fTemp62 * (fTemp63 * (fTemp64 * (0.041666668f * fRec17[(faust_wrap_sub(IOTA0, iTemp66)) & 4095] * fTemp67 - 0.16666667f * fTemp68 * fRec17[(faust_wrap_sub(IOTA0, iTemp69)) & 4095]) + 0.25f * fTemp70 * fRec17[(faust_wrap_sub(IOTA0, iTemp71)) & 4095]) - 0.16666667f * fTemp72 * fRec17[(faust_wrap_sub(IOTA0, iTemp73)) & 4095]) + 0.041666668f * fTemp74 * fRec17[(faust_wrap_sub(IOTA0, iTemp75)) & 4095];
			fRec10[0] = fRec9[1];
			float fTemp76 = fRec34[0] * fTemp49;
			float fTemp77 = std::min<float>(1.0f, std::max<float>(-1.0f, fRec10[1]));
			float fTemp78 = 1.0f - fSlow45 * (DSP_Guitar_faustpower2_f(fTemp77) / fTemp23);
			fVec12[0] = fTemp76 * fTemp77 * fTemp78;
			fRec11[0] = -(fConst22 * (fTemp76 * fTemp54 * fTemp77 * fTemp78 + fTemp55 * fVec12[1] + fConst23 * fRec11[1]));
			fRec12[IOTA0 & 4095] = fConst9 * (fRec8[0] / fTemp56);
			fVec13[0] = fRec11[0] / fTemp52;
			fRec13[0] = -(fConst16 * (fConst17 * fRec13[1] - fConst14 * (fTemp58 * fRec11[0] / fTemp52 + fTemp59 * fVec13[1])));
			fRec14[IOTA0 & 4095] = fConst9 * (fRec13[0] / fTemp56);
			fVec14[0] = fTemp62 * (fTemp63 * (fTemp64 * (0.041666668f * fTemp67 * fRec14[(faust_wrap_sub(IOTA0, iTemp66)) & 4095] - 0.16666667f * fTemp68 * fRec14[(faust_wrap_sub(IOTA0, iTemp69)) & 4095]) + 0.25f * fTemp70 * fRec14[(faust_wrap_sub(IOTA0, iTemp71)) & 4095]) - 0.16666667f * fTemp72 * fRec14[(faust_wrap_sub(IOTA0, iTemp73)) & 4095]) + 0.041666668f * fTemp74 * fRec14[(faust_wrap_sub(IOTA0, iTemp75)) & 4095];
			float fTemp79 = fRec6[1] + fVec14[1];
			float fTemp80 = std::fabs(fTemp79);
			fRec15[0] = std::max<float>(fTemp80, fConst29 * fRec15[1] + fConst43 * fTemp80);
			int iTemp81 = faust_wrap_mul(iSlow54, faust_wrap_mul((fSlow28 != fVec2[1]) * (fRec22[0] > 0.5f), faust_wrap_sub(1, iTemp12)));
			iVec15[0] = iTemp81;
			iRec16[0] = ((iTemp81) ? faust_wrap_add(-1, faust_wrap_mul(2, fTemp79 >= 0.0f)) : iRec16[1]);
			iRec39[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec39[1], iRec39[1] > 0), iTemp81 <= iVec15[1]), iTemp81 > iVec15[1]);
			float fTemp82 = static_cast<float>(iRec39[0]);
			float fTemp83 = 3.0f * fRec15[0];
			float fTemp84 = 0.8f * fTemp15;
			float fTemp85 = 0.2f + fTemp84;
			float fTemp86 = 0.02f * std::max<float>(0.0f, std::min<float>(fConst46 * fTemp82, 1.0f + fConst47 * (fConst45 - fTemp82))) * (1.0f + fTemp15) * static_cast<float>(iRec16[0]) * std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (0.1f - fTemp83 + 0.3f * fTemp85)));
			float fTemp87 = std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (0.3f - fTemp83 + fTemp84)));
			int iTemp88 = (faust_wrap_sub(1, iVec0[1])) | iTemp13;
			float fTemp89 = ((iTemp88) ? 0.0f : fRec41[1] + fConst48 * fTemp22);
			fRec41[0] = fTemp89 - std::floor(fTemp89);
			float fTemp90 = ((iTemp88) ? 0.0f : fRec42[1] + fConst49 * fTemp22);
			fRec42[0] = fTemp90 - std::floor(fTemp90);
			float fTemp91 = ((iTemp88) ? 0.0f : fRec43[1] + fConst50 * fTemp22);
			fRec43[0] = fTemp91 - std::floor(fTemp91);
			float fTemp92 = ((iTemp88) ? 0.0f : fRec44[1] + fConst51 * fTemp22);
			fRec44[0] = fTemp92 - std::floor(fTemp92);
			int iTemp93 = iTemp13 > iVec6[1];
			iVec17[0] = iTemp93;
			iRec45[0] = faust_wrap_add(iTemp93, faust_wrap_mul(faust_wrap_add(iRec45[1], iRec45[1] > 0), iTemp13 <= iVec6[1]));
			float fTemp94 = static_cast<float>(iRec45[0]);
			float fTemp95 = std::max<float>(0.0f, std::min<float>(fTemp94, 1.0f + fConst54 * (1.0f - fTemp94)));
			float fTemp96 = std::max<float>(std::min<float>(0.0005681818f / fTemp22, 0.002f), 0.00015f);
			float fTemp97 = fConst0 * fTemp96;
			fRec47[0] = ((iTemp93 > 0) ? fTemp97 : std::max<float>(0.0f, -1.0f + fRec47[1]));
			iRec48[0] = (iTemp93 > iVec17[1]) + faust_wrap_mul(faust_wrap_add(iRec48[1], iRec48[1] > 0), iTemp93 <= iVec17[1]);
			float fTemp98 = static_cast<float>(iRec48[0]);
			float fTemp99 = std::max<float>(1.0f, fTemp97);
			float fTemp100 = std::max<float>(0.0f, std::min<float>(fTemp98 / fTemp99, 1.0f + (fTemp99 - fTemp98) / std::max<float>(1.0f, fConst55 / fTemp22)));
			fVec18[0] = fTemp100;
			fRec49[0] = ((iTemp93) ? fVec18[1] : fRec49[1]);
			float fTemp101 = fSlow57 * (((fConst28 * (fRec47[0] / fTemp96)) > 0.0f) ? fTemp100 + fConst28 * (fRec47[0] * (fRec49[0] - fTemp100) / fTemp96) : fTemp100) * fTemp85;
			fVec19[0] = fTemp101;
			fRec46[0] = ((iTemp13) ? fVec19[1] : fRec46[1]);
			fRec50[0] = ((iTemp13) ? fVec19[1] - fVec19[2] : fRec50[1]);
			float fTemp102 = 1.0f - fTemp95;
			float fTemp103 = fTemp95 * (fRec46[0] + fConst52 * fRec50[0] * fTemp102);
			fRec51[0] = fSlow60 * fTemp2 + fConst27 * fTemp1 * fRec51[1];
			float fTemp104 = std::max<float>(0.0f, fRec51[0]);
			fRec52[0] = fSlow61 * fTemp2 + fConst27 * fTemp1 * fRec52[1];
			fRec53[0] = fSlow62 * fTemp2 + fConst27 * fTemp1 * fRec53[1];
			float fTemp105 = (fSlow59 + std::max<float>(fTemp104, std::max<float>(fRec52[0], fRec53[0])) * (std::max<float>(0.5f * fRec52[0], fTemp104) - fSlow59)) * std::pow(fTemp15, 1.5f);
			fVec20[IOTA0 & 8191] = static_cast<float>(iTemp16);
			fRec54[0] = ((iTemp12) ? 4.656613e-10f * fVec20[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec54[1]);
			float fTemp106 = (1.2f - 0.9f * fTemp105) * (1.0f + fSlow63 * fRec54[0]);
			float fTemp107 = std::max<float>(1.0f, fConst44 * fTemp106);
			fVec21[IOTA0 & 8191] = static_cast<float>(iTemp20);
			fRec55[0] = ((iTemp12) ? 4.656613e-10f * fVec21[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec55[1]);
			float fTemp108 = (0.4379562f * (ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec41[0])] + 0.5f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec42[0])] + 0.33333334f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec43[0])] + 0.25f * ftbl0DSP_GuitarSIG0[static_cast<int>(65536.0f * fRec44[0])]) * (fTemp103 + fTemp102 * (fTemp101 - fTemp103)) + fSlow58 * fTemp85 * std::max<float>(0.0f, std::min<float>(fTemp14 / fTemp107, 1.0f + (fTemp107 - fTemp14) / std::max<float>(1.0f, fConst30 * fTemp106)))) * std::pow(1e+01f, fSlow64 * fRec55[0]);
			fVec22[IOTA0 & 8191] = static_cast<float>(iTemp18);
			fRec57[0] = ((iTemp12) ? 4.656613e-10f * fVec22[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec57[1]);
			float fTemp109 = 1.0f / std::tan(fSlow65 * (1.0f + fSlow66 * fRec57[0]));
			iRec61[0] = faust_wrap_add(1, iRec61[1]);
			iRec62[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec62[1]));
			fRec60[0] = (((iRec61[1] % iConst57) == 0) ? 4.656613e-10f * static_cast<float>(iRec62[0]) : fRec60[1]);
			float fTemp110 = ((fRec60[0] != fRec60[1]) ? fConst56 : -1.0f + fRec63[1]);
			fRec63[0] = fTemp110;
			fRec59[0] = ((fTemp110 > 0.0f) ? fRec59[1] + (fRec60[0] - fRec59[1]) / fTemp110 : fRec60[0]);
			fRec64[0] = ((iTemp13 > 0) ? fConst52 : std::max<float>(0.0f, -1.0f + fRec64[1]));
			float fTemp111 = std::max<float>(0.0f, std::min<float>(fConst54 * fTemp94, 1.0f + (fConst53 - fTemp94) / std::max<float>(1.0f, fSlow70 * (2.0f + 6.0f * fTemp105))));
			fVec23[0] = fTemp111;
			fRec65[0] = ((iTemp13) ? fVec23[1] : fRec65[1]);
			fVec24[IOTA0 & 8191] = static_cast<float>(iTemp19);
			fRec66[0] = ((iTemp12) ? 4.656613e-10f * fVec24[(faust_wrap_sub(IOTA0, iSlow40)) & 8191] : fRec66[1]);
			float fTemp112 = fTemp105 * fRec59[0] * (((fConst58 * fRec64[0]) > 0.0f) ? fTemp111 + fConst58 * fRec64[0] * (fRec65[0] - fTemp111) : fTemp111) * std::pow(1e+01f, fSlow71 * fRec66[0]);
			fVec25[0] = fTemp112;
			fRec58[0] = -(fSlow68 * (fSlow69 * fRec58[1] - fSlow67 * (fTemp112 - fVec25[1])));
			fRec56[0] = -((fRec56[1] * (1.0f - fTemp109) - (fRec58[1] + fRec58[0])) / (1.0f + fTemp109));
			float fTemp113 = 1.0f - fRec22[0];
			float fTemp114 = fTemp108 + fRec56[0] * fTemp113;
			float fTemp115 = fSlow21 * fTemp87 * fTemp114;
			fRec17[IOTA0 & 4095] = fTemp0 + fTemp86 + fRec6[1] + fTemp115;
			float fTemp116 = fTemp0 + fTemp86 + fVec14[1] + fTemp115;
			fVec26[IOTA0 & 4095] = fTemp116;
			fRec18[0] = fTemp30 * (fTemp31 * (fTemp32 * (0.041666668f * fTemp35 * fVec26[(faust_wrap_sub(IOTA0, iTemp34)) & 4095] - 0.16666667f * fTemp36 * fVec26[(faust_wrap_sub(IOTA0, iTemp37)) & 4095]) + 0.25f * fTemp38 * fVec26[(faust_wrap_sub(IOTA0, iTemp39)) & 4095]) - 0.16666667f * fTemp40 * fVec26[(faust_wrap_sub(IOTA0, iTemp41)) & 4095]) + 0.041666668f * fTemp42 * fVec26[(faust_wrap_sub(IOTA0, iTemp43)) & 4095];
			float fTemp117 = fSlow21 * fTemp87 * (fTemp114 + 0.5f * fTemp108 * fTemp113 * (fSlow72 + fSlow73 * fRec36[0]) * (1.0f - DSP_Guitar_faustpower2_f(1.0f - fTemp15))) + fRec6[1] + fTemp86;
			float fTemp118 = fTemp0 + fTemp117;
			fVec27[IOTA0 & 1023] = fTemp118;
			float fTemp119 = std::min<float>(fSlow74, fTemp26);
			int iTemp120 = static_cast<int>(fTemp119);
			float fTemp121 = std::floor(fTemp119);
			float fTemp122 = std::min<float>(fSlow76, fTemp26);
			int iTemp123 = static_cast<int>(fTemp122);
			float fTemp124 = std::floor(fTemp122);
			float fTemp125 = std::min<float>(fSlow78, fTemp26);
			int iTemp126 = static_cast<int>(fTemp125);
			float fTemp127 = std::floor(fTemp125);
			float fTemp128 = std::min<float>(fSlow79, fTemp26);
			int iTemp129 = static_cast<int>(fTemp128);
			float fTemp130 = std::floor(fTemp128);
			float fTemp131 = fSlow19 * (fTemp0 - (fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, iTemp120)))) & 1023] * (1.0f - fTemp119 + fTemp121) + (fTemp119 - fTemp121) * fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, faust_wrap_add(1, iTemp120))))) & 1023]) + fTemp117) + fSlow75 * (fTemp0 - (fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, iTemp123)))) & 1023] * (1.0f - fTemp122 + fTemp124) + (fTemp122 - fTemp124) * fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, faust_wrap_add(1, iTemp123))))) & 1023]) + fTemp117) + fSlow77 * (fTemp0 - (fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, iTemp126)))) & 1023] * (1.0f - fTemp125 + fTemp127) + (fTemp125 - fTemp127) * fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, faust_wrap_add(1, iTemp126))))) & 1023]) + fTemp117 + fTemp0 - (fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, iTemp129)))) & 1023] * (1.0f - fTemp128 + fTemp130) + (fTemp128 - fTemp130) * fVec27[(faust_wrap_sub(IOTA0, std::min<int>(513, std::max<int>(0, faust_wrap_add(1, iTemp129))))) & 1023]) + fTemp117);
			fVec28[0] = fTemp131;
			fRec5[0] = -(fConst22 * (fConst23 * fRec5[1] - (fConst25 * fTemp131 + fConst60 * fVec28[1])));
			fRec4[0] = -(fConst16 * (fConst17 * fRec4[1] - fConst19 * (fConst21 * fRec5[0] + fConst61 * fRec5[1])));
			fRec3[0] = -(fConst7 * (fConst8 * fRec3[1] - fConst11 * (fRec4[0] - fRec4[1])));
			fRec2[0] = fRec3[0] - fSlow17 * (fSlow80 * fRec2[2] + fSlow81 * fRec2[1]);
			float fTemp132 = fSlow17 * (fRec2[2] + fRec2[0] + 2.0f * fRec2[1]);
			fVec29[0] = fTemp132;
			fRec1[0] = -(fSlow1 * (fSlow2 * fRec1[1] - (fTemp132 + fVec29[1])));
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst62 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			output1[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec20[1] = fRec20[0];
			fVec2[1] = fVec2[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec21[1] = fRec21[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec19[1] = fRec19[0];
			iVec5[1] = iVec5[0];
			iVec6[1] = iVec6[0];
			iRec27[1] = iRec27[0];
			fRec28[1] = fRec28[0];
			iRec30[1] = iRec30[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec29[1] = fRec29[0];
			fRec31[1] = fRec31[0];
			fRec33[1] = fRec33[0];
			fRec32[1] = fRec32[0];
			fRec6[1] = fRec6[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fVec9[1] = fVec9[0];
			fRec38[1] = fRec38[0];
			fRec34[1] = fRec34[0];
			fVec10[1] = fVec10[0];
			fRec7[1] = fRec7[0];
			fVec11[1] = fVec11[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec12[1] = fVec12[0];
			fRec11[1] = fRec11[0];
			fVec13[1] = fVec13[0];
			fRec13[1] = fRec13[0];
			fVec14[1] = fVec14[0];
			fRec15[1] = fRec15[0];
			iVec15[1] = iVec15[0];
			iRec16[1] = iRec16[0];
			iRec39[1] = iRec39[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			iVec17[1] = iVec17[0];
			iRec45[1] = iRec45[0];
			fRec47[1] = fRec47[0];
			iRec48[1] = iRec48[0];
			fVec18[1] = fVec18[0];
			fRec49[1] = fRec49[0];
			fVec19[2] = fVec19[1];
			fVec19[1] = fVec19[0];
			fRec46[1] = fRec46[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec57[1] = fRec57[0];
			iRec61[1] = iRec61[0];
			iRec62[1] = iRec62[0];
			fRec60[1] = fRec60[0];
			fRec63[1] = fRec63[0];
			fRec59[1] = fRec59[0];
			fRec64[1] = fRec64[0];
			fVec23[1] = fVec23[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fVec25[1] = fVec25[0];
			fRec58[1] = fRec58[0];
			fRec56[1] = fRec56[0];
			fRec18[1] = fRec18[0];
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
