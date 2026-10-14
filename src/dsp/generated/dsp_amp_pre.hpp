/* ------------------------------------------------------------
name: "amp_pre"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_AmpPre -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_AmpPre_H__
#define  __DSP_AmpPre_H__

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
#define FAUSTCLASS DSP_AmpPre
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

static float DSP_AmpPre_faustpower2_f(float value) {
	return value * value;
}

class DSP_AmpPre : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	FAUSTFLOAT fEntry0;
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
	float fVec0[2];
	float fRec11[2];
	float fRec10[3];
	float fVec1[2];
	float fRec9[2];
	float fRec8[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec7[3];
	float fRec13[2];
	float fRec12[3];
	float fConst24;
	FAUSTFLOAT fHslider0;
	float fConst25;
	float fRec14[2];
	float fVec2[2];
	float fVec3[2];
	float fRec6[2];
	float fRec5[2];
	float fVec4[2];
	float fVec5[2];
	float fRec4[2];
	float fRec3[2];
	float fVec6[2];
	float fVec7[2];
	float fRec2[2];
	float fRec1[2];
	float fVec8[2];
	float fVec9[2];
	float fConst26;
	float fRec0[2];
	
 public:
	DSP_AmpPre() {
	}
	
	DSP_AmpPre(const DSP_AmpPre&) = default;
	
	virtual ~DSP_AmpPre() = default;
	
	DSP_AmpPre& operator=(const DSP_AmpPre&) = default;
	
	void metadata(Meta* m) { 
		m->declare("aanl.lib/ADAA1:author", "Dario Sanfilippo");
		m->declare("aanl.lib/ADAA1:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/ADAA1:license", "MIT");
		m->declare("aanl.lib/name", "Faust Antialiased Nonlinearities");
		m->declare("aanl.lib/sinarctan:author", "Dario Sanfilippo");
		m->declare("aanl.lib/sinarctan:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/sinarctan:license", "MIT");
		m->declare("aanl.lib/version", "1.5.0");
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_AmpPre -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("filename", "amp_pre.dsp");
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
		m->declare("filters.lib/highshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/highshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highshelf:license", "LicenseRef-STK-4.3");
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
		m->declare("name", "amp_pre");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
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
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = 62.831852f / fConst0;
		fConst2 = 1.0f / (fConst1 + 1.0f);
		fConst3 = 1.0f / std::tan(23561.945f / fConst0);
		fConst4 = 1.0f / (fConst3 + 1.0f);
		fConst5 = 1.0f - fConst3;
		fConst6 = 0.9424778f / fConst0;
		fConst7 = 1.8849556f / fConst0;
		fConst8 = 1.0f / std::tan(28274.334f / fConst0);
		fConst9 = 1.0f / (fConst8 + 1.0f);
		fConst10 = 1.0f - fConst8;
		fConst11 = 3.1415927f / fConst0;
		fConst12 = std::tan(5654.8667f / fConst0);
		fConst13 = 1.0f / fConst12;
		fConst14 = 1.0f / ((fConst13 + 1.0f) / fConst12 + 1.0f);
		fConst15 = 1.0f / (fConst13 + 1.0f);
		fConst16 = 1.0f - fConst13;
		fConst17 = std::tan(2670.3538f / fConst0);
		fConst18 = 1.0f / fConst17;
		fConst19 = 4450.5894f / (fConst0 * std::sin(5340.7075f / fConst0));
		fConst20 = 2.0f * (1.0f - 1.0f / DSP_AmpPre_faustpower2_f(fConst17));
		fConst21 = (fConst13 + -1.0f) / fConst12 + 1.0f;
		fConst22 = 1.0f / DSP_AmpPre_faustpower2_f(fConst12);
		fConst23 = 2.0f * (1.0f - fConst22);
		fConst24 = 0.441f / fConst0;
		fConst25 = 1.0f - 44.1f / fConst0;
		fConst26 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fEntry0 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec11[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = faust_wrap_add(l2, 1)) {
			fRec10[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 3; l6 = faust_wrap_add(l6, 1)) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = faust_wrap_add(l8, 1)) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fVec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec4[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec3[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fVec6[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fVec7[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec2[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec1[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fVec8[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec0[l24] = 0.0f;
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
	
	virtual DSP_AmpPre* clone() {
		return new DSP_AmpPre(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_pre");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("Voice", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fEntry0);
		int iSlow1 = fSlow0 >= 3.0f;
		int iSlow2 = fSlow0 >= 2.0f;
		int iSlow3 = fSlow0 >= 1.0f;
		int iSlow4 = fSlow0 >= 4.0f;
		float fSlow5 = static_cast<float>(((iSlow1) ? ((iSlow4) ? 170 : 190) : ((iSlow2) ? 300 : ((iSlow3) ? 160 : 40))));
		float fSlow6 = 1.0f / std::tan(fConst6 * fSlow5);
		float fSlow7 = 1.0f / (fSlow6 + 1.0f);
		float fSlow8 = 1.0f - fSlow6;
		float fSlow9 = 1.0f / std::tan(fConst7 * fSlow5);
		float fSlow10 = 1.0f / (fSlow9 + 1.0f);
		float fSlow11 = 1.0f - fSlow9;
		float fSlow12 = 1.0f / std::tan(fConst11 * fSlow5);
		float fSlow13 = 1.0f / (fSlow12 + 1.0f);
		float fSlow14 = 1.0f - fSlow12;
		float fSlow15 = 1.0f / std::tan(fConst11 * static_cast<float>(((iSlow1) ? ((iSlow4) ? 7000 : 7500) : ((iSlow2) ? 12000 : 18000))));
		float fSlow16 = 1.0f / (fSlow15 + 1.0f);
		float fSlow17 = 1.0f - fSlow15;
		int iSlow18 = ((iSlow1) ? ((iSlow4) ? 6 : 7) : ((iSlow2) ? 3 : 0));
		int iSlow19 = iSlow18 > 0;
		float fSlow20 = fConst19 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow18)));
		float fSlow21 = ((iSlow19) ? fConst19 : fSlow20);
		float fSlow22 = 1.0f / (fConst18 * (fConst18 + fSlow21) + 1.0f);
		float fSlow23 = 1.0f / std::tan(fConst11 * static_cast<float>(((iSlow1) ? ((iSlow4) ? 90 : 95) : ((iSlow2) ? 180 : ((iSlow3) ? 110 : 70)))));
		float fSlow24 = 1.0f / (fSlow23 + 1.0f);
		float fSlow25 = 1.0f - fSlow23;
		float fSlow26 = fConst18 * (fConst18 - fSlow21) + 1.0f;
		float fSlow27 = ((iSlow19) ? fSlow20 : fConst19);
		float fSlow28 = fConst18 * (fConst18 + fSlow27) + 1.0f;
		float fSlow29 = fConst18 * (fConst18 - fSlow27) + 1.0f;
		float fSlow30 = fConst22 * std::pow(1e+01f, 0.05f * static_cast<float>(((iSlow1) ? 0 : ((iSlow2) ? 0 : ((iSlow3) ? 3 : 5)))));
		float fSlow31 = ((iSlow1) ? ((iSlow4) ? 4.0f : 5.6f) : static_cast<float>(((iSlow2) ? 14 : ((iSlow3) ? 8 : 2))));
		float fSlow32 = static_cast<float>(((iSlow1) ? 40 : ((iSlow2) ? 30 : ((iSlow3) ? 26 : 18))));
		float fSlow33 = fConst24 * static_cast<float>(fHslider0);
		float fSlow34 = ((iSlow1) ? ((iSlow4) ? 3.5f : 4.1f) : static_cast<float>(((iSlow2) ? 10 : ((iSlow3) ? 4 : 0))));
		float fSlow35 = static_cast<float>(((iSlow1) ? ((iSlow4) ? 22 : 20) : ((iSlow2) ? 24 : ((iSlow3) ? 18 : 6))));
		float fSlow36 = ((iSlow1) ? ((iSlow4) ? 5.0f : 3.4f) : static_cast<float>(((iSlow2) ? 6 : 0)));
		float fSlow37 = static_cast<float>(((iSlow1) ? ((iSlow4) ? 16 : 14) : ((iSlow2) ? 20 : ((iSlow3) ? 6 : 0))));
		float fSlow38 = ((iSlow1) ? ((iSlow4) ? 4.5f : 2.7f) : 0.0f);
		float fSlow39 = static_cast<float>(((iSlow1) ? ((iSlow4) ? 10 : 8) : 0));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			float fTemp0 = static_cast<float>(input0[i0]);
			fVec0[0] = fTemp0;
			fRec11[0] = -(fSlow24 * (fSlow25 * fRec11[1] - fSlow23 * (fTemp0 - fVec0[1])));
			float fTemp1 = fConst20 * fRec10[1];
			fRec10[0] = fRec11[0] - fSlow22 * (fSlow26 * fRec10[2] + fTemp1);
			float fTemp2 = fSlow22 * (fTemp1 + fSlow28 * fRec10[0] + fSlow29 * fRec10[2]);
			fVec1[0] = fTemp2;
			fRec9[0] = -(fSlow16 * (fSlow17 * fRec9[1] - (fTemp2 + fVec1[1])));
			fRec8[0] = -(fConst15 * (fConst16 * fRec8[1] - (fRec9[1] + fRec9[0])));
			fRec7[0] = fRec8[0] - fConst14 * (fConst21 * fRec7[2] + fConst23 * fRec7[1]);
			fRec13[0] = -(fConst15 * (fConst16 * fRec13[1] - fConst13 * (fRec9[0] - fRec9[1])));
			fRec12[0] = fRec13[0] - fConst14 * (fConst21 * fRec12[2] + fConst23 * fRec12[1]);
			fRec14[0] = fSlow33 + fConst25 * fRec14[1];
			float fTemp3 = fConst14 * (fRec7[2] + fRec7[0] + 2.0f * fRec7[1] + fSlow30 * (fRec12[2] + (fRec12[0] - 2.0f * fRec12[1]))) * std::pow(1e+01f, 0.05f * (fSlow31 + fSlow32 * fRec14[0]));
			float fTemp4 = 0.25f + fTemp3;
			fVec2[0] = fTemp4;
			float fTemp5 = 0.25f - fVec2[1] + fTemp3;
			float fTemp6 = 0.25f + fTemp3 + fVec2[1];
			float fTemp7 = -0.24253562f + ((std::fabs(fTemp5) <= 0.001f) ? 0.5f * (fTemp6 / std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(0.5f * fTemp6))) : (std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fTemp4)) - std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fVec2[1]))) / fTemp5);
			fVec3[0] = fTemp7;
			fRec6[0] = -(fSlow13 * (fSlow14 * fRec6[1] - fSlow12 * (fTemp7 - fVec3[1])));
			fRec5[0] = -(fConst9 * (fConst10 * fRec5[1] - (fRec6[1] + fRec6[0])));
			float fTemp8 = fRec5[0] * std::pow(1e+01f, 0.05f * (fSlow34 + fSlow35 * fRec14[0]));
			float fTemp9 = 0.35f - fTemp8;
			fVec4[0] = fTemp9;
			float fTemp10 = 0.35f - (fTemp8 + fVec4[1]);
			float fTemp11 = fTemp9 + fVec4[1];
			float fTemp12 = -0.33035043f + ((std::fabs(fTemp10) <= 0.001f) ? 0.5f * (fTemp11 / std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(0.5f * fTemp11))) : (std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fTemp9)) - std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fVec4[1]))) / fTemp10);
			fVec5[0] = fTemp12;
			fRec4[0] = -(fSlow10 * (fSlow11 * fRec4[1] - fSlow9 * (fTemp12 - fVec5[1])));
			fRec3[0] = -(fConst4 * (fConst5 * fRec3[1] - (fRec4[1] + fRec4[0])));
			float fTemp13 = fRec3[0] * std::pow(1e+01f, 0.05f * (fSlow36 + fSlow37 * fRec14[0]));
			float fTemp14 = 0.15f + fTemp13;
			fVec6[0] = fTemp14;
			float fTemp15 = 0.15f - fVec6[1] + fTemp13;
			float fTemp16 = 0.15f + fTemp13 + fVec6[1];
			float fTemp17 = -0.14834045f + ((std::fabs(fTemp15) <= 0.001f) ? 0.5f * (fTemp16 / std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(0.5f * fTemp16))) : (std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fTemp14)) - std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fVec6[1]))) / fTemp15);
			fVec7[0] = fTemp17;
			fRec2[0] = -(fSlow7 * (fSlow8 * fRec2[1] - fSlow6 * (fTemp17 - fVec7[1])));
			fRec1[0] = -(fConst4 * (fConst5 * fRec1[1] - (fRec2[1] + fRec2[0])));
			float fTemp18 = fRec1[0] * std::pow(1e+01f, 0.05f * (fSlow38 + fSlow39 * fRec14[0]));
			float fTemp19 = 0.2f - fTemp18;
			fVec8[0] = fTemp19;
			float fTemp20 = 0.2f - (fTemp18 + fVec8[1]);
			float fTemp21 = fTemp19 + fVec8[1];
			float fTemp22 = -0.19611613f + ((std::fabs(fTemp20) <= 0.001f) ? 0.5f * (fTemp21 / std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(0.5f * fTemp21))) : (std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fTemp19)) - std::sqrt(1.0f + DSP_AmpPre_faustpower2_f(fVec8[1]))) / fTemp20);
			fVec9[0] = fTemp22;
			fRec0[0] = fConst2 * (fTemp22 - fVec9[1] + fConst26 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			fVec0[1] = fVec0[0];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec14[1] = fRec14[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fVec4[1] = fVec4[0];
			fVec5[1] = fVec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fVec6[1] = fVec6[0];
			fVec7[1] = fVec7[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fVec8[1] = fVec8[0];
			fVec9[1] = fVec9[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
