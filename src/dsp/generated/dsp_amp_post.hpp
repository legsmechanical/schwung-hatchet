/* ------------------------------------------------------------
name: "amp_post"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_AmpPost -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_AmpPost_H__
#define  __DSP_AmpPost_H__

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
#define FAUSTCLASS DSP_AmpPost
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

static float DSP_AmpPost_faustpower2_f(float value) {
	return value * value;
}
static float DSP_AmpPost_faustpower3_f(float value) {
	return value * value * value;
}

class DSP_AmpPost : public dsp {
	
 private:
	
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fEntry1;
	float fConst3;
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
	FAUSTFLOAT fHslider0;
	float fConst25;
	float fRec16[2];
	FAUSTFLOAT fHslider1;
	float fRec17[2];
	float fConst26;
	float fRec15[4];
	FAUSTFLOAT fHslider2;
	float fRec18[2];
	float fConst27;
	float fRec14[3];
	float fRec13[3];
	float fVec0[2];
	float fRec12[2];
	float fConst28;
	float fConst29;
	float fRec11[3];
	float fRec20[2];
	float fRec19[3];
	float fRec10[3];
	float fVec1[2];
	float fRec9[2];
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec8[3];
	FAUSTFLOAT fHslider3;
	float fRec22[2];
	float fRec21[3];
	float fConst33;
	float fConst34;
	float fRec23[2];
	float fVec2[2];
	float fRec24[3];
	float fRec7[3];
	float fRec6[3];
	float fRec5[3];
	float fRec4[3];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	float fRec0[3];
	int IOTA0;
	float fVec3[64];
	
 public:
	DSP_AmpPost() {
	}
	
	DSP_AmpPost(const DSP_AmpPost&) = default;
	
	virtual ~DSP_AmpPost() = default;
	
	DSP_AmpPost& operator=(const DSP_AmpPost&) = default;
	
	void metadata(Meta* m) { 
		m->declare("aanl.lib/ADAA1:author", "Dario Sanfilippo");
		m->declare("aanl.lib/ADAA1:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/ADAA1:license", "MIT");
		m->declare("aanl.lib/name", "Faust Antialiased Nonlinearities");
		m->declare("aanl.lib/sinarctan:author", "Dario Sanfilippo");
		m->declare("aanl.lib/sinarctan:copyright", "Copyright (C) 2021 Dario Sanfilippo     <sanfilippo.dario@gmail.com>");
		m->declare("aanl.lib/sinarctan:license", "MIT");
		m->declare("aanl.lib/version", "1.5.0");
		m->declare("analyzers.lib/amp_follower_ar:author", "Jonatan Liljedahl, revised by Romain Michon");
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_AmpPost -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "amp_post.dsp");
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
		m->declare("filters.lib/resonhp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonhp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonhp:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/resonlp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonlp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonlp:license", "LicenseRef-STK-4.3");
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
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "amp_post");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/onePoleSwitching:author", "Jonatan Liljedahl, revised by Dario Sanfilippo");
		m->declare("signals.lib/onePoleSwitching:licence", "LicenseRef-STK-4.3");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("tonestacks.lib/author", "Guitarix project (<http://guitarix.sourceforge.net/>)");
		m->declare("tonestacks.lib/copyright", "Guitarix project");
		m->declare("tonestacks.lib/license", "LGPL-2.1-or-later");
		m->declare("tonestacks.lib/name", "Faust Tonestack Emulation Library");
		m->declare("tonestacks.lib/version", "1.28.0");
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
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 6.2831855f / fConst0;
		fConst3 = std::tan(10053.097f / fConst0);
		fConst4 = 1.0f / fConst3;
		fConst5 = 1.0f / ((fConst4 + 1.0f) / fConst3 + 1.0f);
		fConst6 = 1.0f / (fConst4 + 1.0f);
		fConst7 = 1.0f - fConst4;
		fConst8 = std::tan(408.40704f / fConst0);
		fConst9 = 1.0f / fConst8;
		fConst10 = 1.0f / ((fConst9 + 1.0f) / fConst8 + 1.0f);
		fConst11 = 1.0f / DSP_AmpPost_faustpower2_f(fConst8);
		fConst12 = 1.0f / (fConst9 + 1.0f);
		fConst13 = 1.0f - fConst9;
		fConst14 = std::tan(4398.2295f / fConst0);
		fConst15 = 1.0f / fConst14;
		fConst16 = 5497.787f / (fConst0 * std::sin(8796.459f / fConst0));
		fConst17 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fConst14));
		fConst18 = std::tan(1507.9645f / fConst0);
		fConst19 = 1.0f / fConst18;
		fConst20 = 1675.5161f / (fConst0 * std::sin(3015.929f / fConst0));
		fConst21 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fConst18));
		fConst22 = 2.0f * fConst0;
		fConst23 = DSP_AmpPost_faustpower2_f(fConst22);
		fConst24 = 0.441f / fConst0;
		fConst25 = 1.0f - 44.1f / fConst0;
		fConst26 = DSP_AmpPost_faustpower3_f(fConst22);
		fConst27 = 3.0f * fConst26;
		fConst28 = (fConst9 + -1.0f) / fConst8 + 1.0f;
		fConst29 = 2.0f * (1.0f - fConst11);
		fConst30 = (fConst4 + -1.0f) / fConst3 + 1.0f;
		fConst31 = 1.0f / DSP_AmpPost_faustpower2_f(fConst3);
		fConst32 = 2.0f * (1.0f - fConst31);
		fConst33 = std::exp(-(6.6666665f / fConst0));
		fConst34 = std::exp(-(1e+02f / fConst0));
	}
	
	virtual void instanceResetUserInterface() {
		fEntry0 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider1 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider2 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider3 = static_cast<FAUSTFLOAT>(5e+01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec16[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec17[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4; l2 = faust_wrap_add(l2, 1)) {
			fRec15[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec18[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = faust_wrap_add(l4, 1)) {
			fRec14[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 3; l5 = faust_wrap_add(l5, 1)) {
			fRec13[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec12[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = faust_wrap_add(l8, 1)) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec20[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = faust_wrap_add(l10, 1)) {
			fRec19[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = faust_wrap_add(l11, 1)) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fVec1[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = faust_wrap_add(l14, 1)) {
			fRec8[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = faust_wrap_add(l16, 1)) {
			fRec21[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec23[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fVec2[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = faust_wrap_add(l19, 1)) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = faust_wrap_add(l20, 1)) {
			fRec7[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 3; l21 = faust_wrap_add(l21, 1)) {
			fRec6[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 3; l22 = faust_wrap_add(l22, 1)) {
			fRec5[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 3; l23 = faust_wrap_add(l23, 1)) {
			fRec4[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 3; l24 = faust_wrap_add(l24, 1)) {
			fRec3[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 3; l25 = faust_wrap_add(l25, 1)) {
			fRec2[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 3; l26 = faust_wrap_add(l26, 1)) {
			fRec1[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 3; l27 = faust_wrap_add(l27, 1)) {
			fRec0[l27] = 0.0f;
		}
		IOTA0 = 0;
		for (int l28 = 0; l28 < 64; l28 = faust_wrap_add(l28, 1)) {
			fVec3[l28] = 0.0f;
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
	
	virtual DSP_AmpPost* clone() {
		return new DSP_AmpPost(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_post");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("Cab", &fEntry0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("Mid", &fHslider1, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("Presence", &fHslider3, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("Treble", &fHslider2, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("Voice", &fEntry1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fEntry0);
		int iSlow1 = fSlow0 > 2.5f;
		float fSlow2 = std::min<float>(2.0f, fSlow0);
		int iSlow3 = fSlow2 >= 2.0f;
		int iSlow4 = fSlow2 >= 1.0f;
		float fSlow5 = std::tan(fConst1 * static_cast<float>(((iSlow3) ? 5000 : ((iSlow4) ? 6200 : 5600))));
		float fSlow6 = 1.0f / fSlow5;
		float fSlow7 = 1.0f / ((fSlow6 + 0.76536685f) / fSlow5 + 1.0f);
		float fSlow8 = 1.0f / ((fSlow6 + 1.847759f) / fSlow5 + 1.0f);
		float fSlow9 = static_cast<float>(((iSlow3) ? 4900 : ((iSlow4) ? 4600 : 5200)));
		float fSlow10 = std::tan(fConst1 * fSlow9);
		float fSlow11 = 1.0f / fSlow10;
		int iSlow12 = ((iSlow3) ? -10 : ((iSlow4) ? -6 : -8));
		int iSlow13 = iSlow12 > 0;
		float fSlow14 = ((iSlow3) ? 5.0f : ((iSlow4) ? 3.5f : 4.0f)) * std::sin(fConst2 * fSlow9);
		float fSlow15 = fConst1 * (fSlow9 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow12))) / fSlow14);
		float fSlow16 = fConst1 * (fSlow9 / fSlow14);
		float fSlow17 = ((iSlow13) ? fSlow16 : fSlow15);
		float fSlow18 = 1.0f / ((fSlow11 + fSlow17) / fSlow10 + 1.0f);
		float fSlow19 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow10));
		float fSlow20 = static_cast<float>(((iSlow3) ? 3600 : ((iSlow4) ? 3400 : 3800)));
		float fSlow21 = std::tan(fConst1 * fSlow20);
		float fSlow22 = 1.0f / fSlow21;
		int iSlow23 = ((iSlow3) ? 4 : ((iSlow4) ? 3 : 2));
		int iSlow24 = iSlow23 > 0;
		float fSlow25 = ((iSlow3) ? 2.2f : ((iSlow4) ? 2.0f : 2.5f)) * std::sin(fConst2 * fSlow20);
		float fSlow26 = fConst1 * (fSlow20 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow23))) / fSlow25);
		float fSlow27 = fConst1 * (fSlow20 / fSlow25);
		float fSlow28 = ((iSlow24) ? fSlow27 : fSlow26);
		float fSlow29 = 1.0f / ((fSlow22 + fSlow28) / fSlow21 + 1.0f);
		float fSlow30 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow21));
		float fSlow31 = static_cast<float>(((iSlow3) ? 2400 : ((iSlow4) ? 2200 : 2600)));
		float fSlow32 = std::tan(fConst1 * fSlow31);
		float fSlow33 = 1.0f / fSlow32;
		int iSlow34 = ((iSlow3) ? 5 : ((iSlow4) ? 5 : 4));
		int iSlow35 = iSlow34 > 0;
		float fSlow36 = ((iSlow3) ? 1.3f : ((iSlow4) ? 1.2f : 1.4f)) * std::sin(fConst2 * fSlow31);
		float fSlow37 = fConst1 * (fSlow31 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow34))) / fSlow36);
		float fSlow38 = fConst1 * (fSlow31 / fSlow36);
		float fSlow39 = ((iSlow35) ? fSlow38 : fSlow37);
		float fSlow40 = 1.0f / ((fSlow33 + fSlow39) / fSlow32 + 1.0f);
		float fSlow41 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow32));
		float fSlow42 = static_cast<float>(((iSlow3) ? 1500 : ((iSlow4) ? 1100 : 1300)));
		float fSlow43 = std::tan(fConst1 * fSlow42);
		float fSlow44 = 1.0f / fSlow43;
		float fSlow45 = ((iSlow3) ? 1.5f : ((iSlow4) ? 2.5f : 2.0f));
		int iSlow46 = fSlow45 > 0.0f;
		float fSlow47 = ((iSlow3) ? 1.8f : ((iSlow4) ? 1.2f : 1.5f)) * std::sin(fConst2 * fSlow42);
		float fSlow48 = fConst1 * (fSlow42 * std::pow(1e+01f, 0.05f * std::fabs(fSlow45)) / fSlow47);
		float fSlow49 = fConst1 * (fSlow42 / fSlow47);
		float fSlow50 = ((iSlow46) ? fSlow49 : fSlow48);
		float fSlow51 = 1.0f / ((fSlow44 + fSlow50) / fSlow43 + 1.0f);
		float fSlow52 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow43));
		float fSlow53 = static_cast<float>(((iSlow3) ? 380 : ((iSlow4) ? 500 : 450)));
		float fSlow54 = std::tan(fConst1 * fSlow53);
		float fSlow55 = 1.0f / fSlow54;
		float fSlow56 = ((iSlow3) ? -4.0f : ((iSlow4) ? -1.5f : -2.5f));
		int iSlow57 = fSlow56 > 0.0f;
		float fSlow58 = ((iSlow3) ? 1.0f : 0.8f) * std::sin(fConst2 * fSlow53);
		float fSlow59 = fConst1 * (fSlow53 * std::pow(1e+01f, 0.05f * std::fabs(fSlow56)) / fSlow58);
		float fSlow60 = fConst1 * (fSlow53 / fSlow58);
		float fSlow61 = ((iSlow57) ? fSlow60 : fSlow59);
		float fSlow62 = 1.0f / ((fSlow55 + fSlow61) / fSlow54 + 1.0f);
		float fSlow63 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow54));
		float fSlow64 = static_cast<float>(((iSlow3) ? 115 : ((iSlow4) ? 130 : 110)));
		float fSlow65 = std::tan(fConst1 * fSlow64);
		float fSlow66 = 1.0f / fSlow65;
		int iSlow67 = ((iSlow3) ? 4 : ((iSlow4) ? 2 : 3));
		int iSlow68 = iSlow67 > 0;
		float fSlow69 = ((iSlow3) ? 1.6f : ((iSlow4) ? 1.0f : 1.2f)) * std::sin(fConst2 * fSlow64);
		float fSlow70 = fConst1 * (fSlow64 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow67))) / fSlow69);
		float fSlow71 = fConst1 * (fSlow64 / fSlow69);
		float fSlow72 = ((iSlow68) ? fSlow71 : fSlow70);
		float fSlow73 = 1.0f / ((fSlow66 + fSlow72) / fSlow65 + 1.0f);
		float fSlow74 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow65));
		float fSlow75 = static_cast<float>(fEntry1);
		int iSlow76 = fSlow75 >= 3.0f;
		int iSlow77 = fSlow75 >= 2.0f;
		int iSlow78 = fSlow75 >= 1.0f;
		float fSlow79 = ((iSlow76) ? 0.7f : ((iSlow77) ? 0.7f : ((iSlow78) ? 0.7f : 1.0f)));
		int iSlow80 = fSlow75 >= 4.0f;
		float fSlow81 = fConst5 * ((iSlow76) ? ((iSlow80) ? 1.8f : 1.4f) : ((iSlow77) ? 1.6f : ((iSlow78) ? 2.0f : 1.2f)));
		float fSlow82 = std::tan(fConst1 * static_cast<float>(((iSlow76) ? ((iSlow80) ? 8000 : 13000) : 18000)));
		float fSlow83 = 1.0f / fSlow82;
		float fSlow84 = 1.0f / ((fSlow83 + 1.4142135f) / fSlow82 + 1.0f);
		int iSlow85 = ((iSlow76) ? ((iSlow80) ? 3 : 0) : 0);
		int iSlow86 = iSlow85 > 0;
		float fSlow87 = fConst16 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow85)));
		float fSlow88 = ((iSlow86) ? fConst16 : fSlow87);
		float fSlow89 = 1.0f / (fConst15 * (fConst15 + fSlow88) + 1.0f);
		int iSlow90 = ((iSlow76) ? ((iSlow80) ? 1 : -4) : 0);
		int iSlow91 = iSlow90 > 0;
		float fSlow92 = fConst20 * std::pow(1e+01f, 0.05f * static_cast<float>(std::abs(iSlow90)));
		float fSlow93 = ((iSlow91) ? fConst20 : fSlow92);
		float fSlow94 = 1.0f / (fConst19 * (fConst19 + fSlow93) + 1.0f);
		float fSlow95 = std::pow(1e+01f, 0.05f * static_cast<float>(((iSlow76) ? ((iSlow80) ? 7 : 9) : ((iSlow77) ? 8 : ((iSlow78) ? 7 : 14)))));
		float fSlow96 = ((iSlow76) ? ((iSlow80) ? 4.7e-10f : 2.7e-10f) : ((iSlow77) ? 2.5e-10f : ((iSlow78) ? 4.7e-10f : 1.2e-10f)));
		float fSlow97 = ((iSlow76) ? ((iSlow80) ? 4.7e+04f : 6.8e+04f) : ((iSlow77) ? 1e+05f : ((iSlow78) ? 3.3e+04f : 1e+05f)));
		float fSlow98 = ((iSlow76) ? ((iSlow80) ? 2.5e+04f : 2e+04f) : ((iSlow77) ? 2.5e+04f : ((iSlow78) ? 2.2e+04f : 1e+04f)));
		float fSlow99 = ((iSlow80) ? 2e-08f : 2.2e-08f);
		float fSlow100 = ((iSlow76) ? fSlow99 : ((iSlow77) ? 1e-07f : ((iSlow78) ? 2.2e-08f : 1e-07f)));
		float fSlow101 = fSlow98 * fSlow100;
		float fSlow102 = ((iSlow76) ? 2.5e+05f : ((iSlow77) ? 2.5e+05f : ((iSlow78) ? 2.2e+05f : 2.5e+05f)));
		float fSlow103 = ((iSlow76) ? fSlow99 : ((iSlow77) ? 4.7e-08f : ((iSlow78) ? 2.2e-08f : 4.7e-08f)));
		float fSlow104 = fSlow100 + fSlow103;
		float fSlow105 = fSlow98 * fSlow97;
		float fSlow106 = fSlow96 * (fSlow97 * (fSlow101 + fSlow102 * fSlow104) + fSlow101 * fSlow102 + fSlow105 * fSlow103);
		float fSlow107 = ((iSlow76) ? ((iSlow80) ? 1e+06f : 2.5e+05f) : ((iSlow77) ? 2.5e+05f : ((iSlow78) ? 1e+06f : 2.5e+05f)));
		float fSlow108 = fSlow100 * fSlow97;
		float fSlow109 = fSlow97 + fSlow102;
		float fSlow110 = fSlow97 * fSlow103 + fSlow100 * fSlow109;
		float fSlow111 = fSlow107 * (fSlow108 * fSlow103 + fSlow96 * fSlow110);
		float fSlow112 = fConst24 * static_cast<float>(fHslider0);
		float fSlow113 = fSlow98 * fSlow103;
		float fSlow114 = fConst24 * static_cast<float>(fHslider1);
		float fSlow115 = fSlow96 * fSlow102;
		float fSlow116 = fSlow101 + fSlow96 * fSlow98 + (fSlow115 - fSlow108);
		float fSlow117 = fSlow96 + fSlow100;
		float fSlow118 = fSlow107 * fSlow117;
		float fSlow119 = fSlow98 * fSlow117;
		float fSlow120 = fSlow96 * (fSlow98 + fSlow102);
		float fSlow121 = fSlow120 + fSlow100 * (fSlow98 + fSlow97);
		float fSlow122 = fSlow96 * fSlow100 * fSlow103;
		float fSlow123 = fConst26 * fSlow122;
		float fSlow124 = fSlow105 * fSlow102;
		float fSlow125 = fSlow97 * fSlow102;
		float fSlow126 = fSlow98 * fSlow109 - fSlow125;
		float fSlow127 = fSlow97 * fSlow107 * fSlow102;
		float fSlow128 = fSlow120 + fSlow101;
		float fSlow129 = fSlow98 * fSlow110;
		float fSlow130 = fSlow125 * fSlow104;
		float fSlow131 = fConst24 * static_cast<float>(fHslider2);
		float fSlow132 = fSlow107 * fSlow110;
		float fSlow133 = fConst27 * fSlow122;
		float fSlow134 = fConst19 * (fConst19 - fSlow93) + 1.0f;
		float fSlow135 = ((iSlow91) ? fSlow92 : fConst20);
		float fSlow136 = fConst19 * (fConst19 + fSlow135) + 1.0f;
		float fSlow137 = fConst19 * (fConst19 - fSlow135) + 1.0f;
		float fSlow138 = fConst15 * (fConst15 - fSlow88) + 1.0f;
		float fSlow139 = ((iSlow86) ? fSlow87 : fConst16);
		float fSlow140 = fConst15 * (fConst15 + fSlow139) + 1.0f;
		float fSlow141 = fConst15 * (fConst15 - fSlow139) + 1.0f;
		float fSlow142 = std::pow(1e+01f, 0.05f * ((iSlow76) ? ((iSlow80) ? 3.0f : 7.5f) : 0.0f));
		float fSlow143 = (fSlow83 + -1.4142135f) / fSlow82 + 1.0f;
		float fSlow144 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow82));
		float fSlow145 = fConst31 * std::pow(1e+01f, 0.05f * (0.08f * static_cast<float>(fHslider3) + -2.0f));
		float fSlow146 = ((iSlow76) ? ((iSlow80) ? 0.4f : 0.1f) : 0.3f);
		float fSlow147 = 1.0f / ((iSlow3) ? 1.1f : ((iSlow4) ? 0.8f : 0.9f));
		float fSlow148 = std::tan(fConst1 * static_cast<float>(((iSlow3) ? 95 : ((iSlow4) ? 85 : 75))));
		float fSlow149 = 1.0f / fSlow148;
		float fSlow150 = 1.0f / ((fSlow147 + fSlow149) / fSlow148 + 1.0f);
		float fSlow151 = (fSlow149 - fSlow147) / fSlow148 + 1.0f;
		float fSlow152 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow148));
		float fSlow153 = (fSlow66 - fSlow72) / fSlow65 + 1.0f;
		float fSlow154 = ((iSlow68) ? fSlow70 : fSlow71);
		float fSlow155 = (fSlow66 + fSlow154) / fSlow65 + 1.0f;
		float fSlow156 = (fSlow66 - fSlow154) / fSlow65 + 1.0f;
		float fSlow157 = (fSlow55 - fSlow61) / fSlow54 + 1.0f;
		float fSlow158 = ((iSlow57) ? fSlow59 : fSlow60);
		float fSlow159 = (fSlow55 + fSlow158) / fSlow54 + 1.0f;
		float fSlow160 = (fSlow55 - fSlow158) / fSlow54 + 1.0f;
		float fSlow161 = (fSlow44 - fSlow50) / fSlow43 + 1.0f;
		float fSlow162 = ((iSlow46) ? fSlow48 : fSlow49);
		float fSlow163 = (fSlow44 + fSlow162) / fSlow43 + 1.0f;
		float fSlow164 = (fSlow44 - fSlow162) / fSlow43 + 1.0f;
		float fSlow165 = (fSlow33 - fSlow39) / fSlow32 + 1.0f;
		float fSlow166 = ((iSlow35) ? fSlow37 : fSlow38);
		float fSlow167 = (fSlow33 + fSlow166) / fSlow32 + 1.0f;
		float fSlow168 = (fSlow33 - fSlow166) / fSlow32 + 1.0f;
		float fSlow169 = (fSlow22 - fSlow28) / fSlow21 + 1.0f;
		float fSlow170 = ((iSlow24) ? fSlow26 : fSlow27);
		float fSlow171 = (fSlow22 + fSlow170) / fSlow21 + 1.0f;
		float fSlow172 = (fSlow22 - fSlow170) / fSlow21 + 1.0f;
		float fSlow173 = (fSlow11 - fSlow17) / fSlow10 + 1.0f;
		float fSlow174 = ((iSlow13) ? fSlow15 : fSlow16);
		float fSlow175 = (fSlow11 + fSlow174) / fSlow10 + 1.0f;
		float fSlow176 = (fSlow11 - fSlow174) / fSlow10 + 1.0f;
		float fSlow177 = (fSlow6 + -1.847759f) / fSlow5 + 1.0f;
		float fSlow178 = 2.0f * (1.0f - 1.0f / DSP_AmpPost_faustpower2_f(fSlow5));
		float fSlow179 = (fSlow6 + -0.76536685f) / fSlow5 + 1.0f;
		float fSlow180 = ((iSlow3) ? 0.15f : ((iSlow4) ? 0.22f : 0.18f));
		int iSlow181 = std::min<int>(64, std::max<int>(0, ((iSlow3) ? 41 : ((iSlow4) ? 29 : 37))));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec16[0] = fSlow112 + fConst25 * fRec16[1];
			float fTemp0 = std::exp(3.4f * (-1.0f + fRec16[0]));
			fRec17[0] = fSlow114 + fConst25 * fRec17[1];
			float fTemp1 = fSlow118 * fTemp0;
			float fTemp2 = fSlow119 * fRec17[0];
			float fTemp3 = fConst23 * (fSlow106 + fSlow111 * fTemp0 + fSlow113 * (fSlow108 + fRec17[0] * (fSlow116 + fTemp1 - fTemp2)));
			float fTemp4 = fSlow98 * fRec17[0];
			float fTemp5 = fConst22 * (fSlow121 + fSlow103 * (fSlow97 + fTemp4) + fTemp1);
			float fTemp6 = fSlow107 * fTemp0 - fTemp4;
			float fTemp7 = fSlow123 * (fSlow124 + fSlow98 * fRec17[0] * (fSlow126 + fSlow109 * fTemp6) + fSlow127 * fTemp0);
			float fTemp8 = fTemp5 + fTemp3;
			float fTemp9 = -1.0f - (fTemp8 + fTemp7);
			fRec15[0] = static_cast<float>(input0[i0]) - (fRec15[1] * (fTemp3 - (fTemp5 + 3.0f * (1.0f - fTemp7))) + fRec15[2] * (fTemp8 - 3.0f * (1.0f + fTemp7)) + fRec15[3] * (-1.0f - fTemp3 + fTemp5 + fTemp7)) / fTemp9;
			fRec18[0] = fSlow131 + fConst25 * fRec18[1];
			float fTemp10 = fConst23 * (fSlow113 * fRec17[0] * (fTemp1 - (fTemp2 - fSlow128)) + fSlow96 * (fSlow129 + fSlow130 * fRec18[0] + fSlow132 * fTemp0));
			float fTemp11 = fSlow98 * (fSlow109 * fRec17[0] * (fSlow98 + fTemp6) + fSlow125 * fRec18[0] - fSlow125 * fRec17[0] * fRec18[0]) + fSlow127 * fTemp0 * fRec18[0];
			float fTemp12 = fSlow133 * fTemp11;
			float fTemp13 = fConst22 * (fSlow98 * (fSlow117 + fSlow103 * fRec17[0]) + fTemp1 + fSlow115 * fRec18[0]);
			float fTemp14 = fTemp13 + fTemp10;
			float fTemp15 = fSlow123 * fTemp11;
			float fTemp16 = fConst21 * fRec14[1];
			fRec14[0] = fSlow95 * ((fRec15[1] * (fTemp10 + fTemp12 - fTemp13) + fRec15[2] * (fTemp14 - fTemp12) + fRec15[3] * (fTemp13 + fTemp15 - fTemp10) - fRec15[0] * (fTemp14 + fTemp15)) / fTemp9) - fSlow94 * (fSlow134 * fRec14[2] + fTemp16);
			float fTemp17 = fConst17 * fRec13[1];
			fRec13[0] = fSlow94 * (fTemp16 + fSlow136 * fRec14[0] + fSlow137 * fRec14[2]) - fSlow89 * (fSlow138 * fRec13[2] + fTemp17);
			float fTemp18 = fSlow89 * (fTemp17 + fSlow140 * fRec13[0] + fSlow141 * fRec13[2]);
			fVec0[0] = fTemp18;
			fRec12[0] = -(fConst12 * (fConst13 * fRec12[1] - fConst9 * (fTemp18 - fVec0[1])));
			fRec11[0] = fRec12[0] - fConst10 * (fConst28 * fRec11[2] + fConst29 * fRec11[1]);
			fRec20[0] = -(fConst12 * (fConst13 * fRec20[1] - (fTemp18 + fVec0[1])));
			fRec19[0] = fRec20[0] - fConst10 * (fConst28 * fRec19[2] + fConst29 * fRec19[1]);
			fRec10[0] = fConst10 * (fConst11 * (fRec11[2] + (fRec11[0] - 2.0f * fRec11[1])) + fSlow142 * (fRec19[2] + fRec19[0] + 2.0f * fRec19[1])) - fSlow84 * (fSlow143 * fRec10[2] + fSlow144 * fRec10[1]);
			float fTemp19 = fSlow84 * (fRec10[2] + fRec10[0] + 2.0f * fRec10[1]);
			fVec1[0] = fTemp19;
			fRec9[0] = -(fConst6 * (fConst7 * fRec9[1] - (fTemp19 + fVec1[1])));
			fRec8[0] = fRec9[0] - fConst5 * (fConst30 * fRec8[2] + fConst32 * fRec8[1]);
			fRec22[0] = -(fConst6 * (fConst7 * fRec22[1] - fConst4 * (fTemp19 - fVec1[1])));
			fRec21[0] = fRec22[0] - fConst5 * (fConst30 * fRec21[2] + fConst32 * fRec21[1]);
			float fTemp20 = fRec8[2] + fRec8[0] + 2.0f * fRec8[1] + fSlow145 * (fRec21[2] + (fRec21[0] - 2.0f * fRec21[1]));
			float fTemp21 = std::fabs(fSlow81 * fTemp20);
			float fTemp22 = ((fTemp21 > fRec23[1]) ? fConst34 : fConst33);
			fRec23[0] = fTemp21 * (1.0f - fTemp22) + fRec23[1] * fTemp22;
			float fTemp23 = fSlow81 * fTemp20 * (1.0f - fSlow146 * std::min<float>(1.0f, 1.5f * fRec23[0]));
			fVec2[0] = fTemp23;
			float fTemp24 = fTemp23 - fVec2[1];
			float fTemp25 = fTemp23 + fVec2[1];
			float fTemp26 = fSlow79 * ((std::fabs(fTemp24) <= 0.001f) ? 0.5f * (fTemp25 / std::sqrt(1.0f + DSP_AmpPost_faustpower2_f(0.5f * fTemp25))) : (std::sqrt(1.0f + DSP_AmpPost_faustpower2_f(fTemp23)) - std::sqrt(1.0f + DSP_AmpPost_faustpower2_f(fVec2[1]))) / fTemp24);
			fRec24[0] = fTemp26 - fSlow150 * (fSlow151 * fRec24[2] + fSlow152 * fRec24[1]);
			float fTemp27 = fSlow74 * fRec7[1];
			fRec7[0] = fTemp26 - (fSlow150 * (fRec24[2] + fRec24[0] + 2.0f * fRec24[1]) + fSlow73 * (fSlow153 * fRec7[2] + fTemp27));
			float fTemp28 = fSlow63 * fRec6[1];
			fRec6[0] = fSlow73 * (fTemp27 + fSlow155 * fRec7[0] + fSlow156 * fRec7[2]) - fSlow62 * (fSlow157 * fRec6[2] + fTemp28);
			float fTemp29 = fSlow52 * fRec5[1];
			fRec5[0] = fSlow62 * (fTemp28 + fSlow159 * fRec6[0] + fSlow160 * fRec6[2]) - fSlow51 * (fSlow161 * fRec5[2] + fTemp29);
			float fTemp30 = fSlow41 * fRec4[1];
			fRec4[0] = fSlow51 * (fTemp29 + fSlow163 * fRec5[0] + fSlow164 * fRec5[2]) - fSlow40 * (fSlow165 * fRec4[2] + fTemp30);
			float fTemp31 = fSlow30 * fRec3[1];
			fRec3[0] = fSlow40 * (fTemp30 + fSlow167 * fRec4[0] + fSlow168 * fRec4[2]) - fSlow29 * (fSlow169 * fRec3[2] + fTemp31);
			float fTemp32 = fSlow19 * fRec2[1];
			fRec2[0] = fSlow29 * (fTemp31 + fSlow171 * fRec3[0] + fSlow172 * fRec3[2]) - fSlow18 * (fSlow173 * fRec2[2] + fTemp32);
			fRec1[0] = fSlow18 * (fTemp32 + fSlow175 * fRec2[0] + fSlow176 * fRec2[2]) - fSlow8 * (fSlow177 * fRec1[2] + fSlow178 * fRec1[1]);
			fRec0[0] = fSlow8 * (fRec1[2] + fRec1[0] + 2.0f * fRec1[1]) - fSlow7 * (fSlow179 * fRec0[2] + fSlow178 * fRec0[1]);
			float fTemp33 = fSlow7 * (fRec0[2] + fRec0[0] + 2.0f * fRec0[1]);
			fVec3[IOTA0 & 63] = fTemp33;
			output0[i0] = static_cast<FAUSTFLOAT>(((iSlow1) ? fTemp26 : fTemp33 + fSlow180 * fVec3[(faust_wrap_sub(IOTA0, iSlow181)) & 63]));
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			for (int j0 = 3; j0 > 0; j0 = faust_wrap_sub(j0, 1)) {
				fRec15[j0] = fRec15[faust_wrap_sub(j0, 1)];
			}
			fRec18[1] = fRec18[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fVec0[1] = fVec0[0];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec20[1] = fRec20[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec22[1] = fRec22[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec23[1] = fRec23[0];
			fVec2[1] = fVec2[0];
			fRec24[2] = fRec24[1];
			fRec24[1] = fRec24[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
		}
	}

};

#endif
