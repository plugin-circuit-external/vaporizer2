/*
VAST Dynamics Audio Software (TM)
*/

#include "VASTVcf.h"
#include "VASTEngineHeader.h"
#include "VASTSettings.h"
#include "Utils/VASTSynthfunctions.h"  //for pow
#include "FX/VASTMultibandCompressor.h" //IIR Filter
#include "Filter/VASTVCFCombFilter.h"
#include "Oversampler/VASTOversampler.h"
#include <math.h>
#include "Filter/VASTQFilter.h"
//#include "Filter/VASTQFilterProcess.h"
//#include "Filter/VASTQFilterStep.h"

#define C_FILTER_BLOCKSIZE 16
#define C_FILTER_OVERSAMPLINGFACTOR 4

CVASTVcf::CVASTVcf(CVASTSettings& set, MYUINT voiceNo, MYUINT filterNo, bool isUI) :
	m_Set(&set), m_Oversampler(set), m_combFilter(set), m_filterCoefficientMaker {{&set}, {&set}, {&set}}
{
	m_voiceNo = voiceNo;
	m_filterNo = filterNo;

	inBufferUp = std::make_unique<AudioSampleBuffer>(2, C_FILTER_BLOCKSIZE * C_FILTER_OVERSAMPLINGFACTOR);
}

/* destructor()
Destroy variables allocated in the contructor()

*/
CVASTVcf::~CVASTVcf(void) {
}

void CVASTVcf::init() { //once

	// init
	m_highpass.reset();

	//TEST
	dsp::ProcessSpec spec;
	//spec.maximumBlockSize = C_MAX_BUFFER_SIZE;
	spec.maximumBlockSize = C_FILTER_BLOCKSIZE * C_FILTER_OVERSAMPLINGFACTOR;
	spec.numChannels = 2;
	spec.sampleRate = m_Set->m_nSampleRate;
	//spec.sampleRate = m_Set->m_nSampleRate * C_FILTER_OVERSAMPLINGFACTOR;

	/*
	m_dspStateVariableFilterL1.reset();
	m_dspStateVariableFilterR1.reset();
	m_dspStateVariableFilterL2.reset();
	m_dspStateVariableFilterR2.reset();
	m_dspStateVariableFilterL3.reset();
	m_dspStateVariableFilterR3.reset();

	//m_dspStateVariableFilterL1.state = new dsp::StateVariableFilter::Parameters<float>;
	//m_dspStateVariableFilterL1.prepare(spec); //not needed when single proc
	//m_dspStateVariableFilterR1.prepare(spec); //not needed when single proc

	//m_iir.state = dsp::IIR::Coefficients<float>::makeLowPass(m_Set->m_nSampleRate, 440.0);
	//m_iir.prepare(spec);
	*/

	m_ladderFilter1.prepare(spec);
	//m_ladderFilter2.prepare(spec);
	m_ladderFilter1.setMode(dsp::LadderFilter<float>::Mode::LPF12);
	//m_ladderFilter2.setMode(dsp::LadderFilter<float>::Mode::LPF12);

	//TEST SIMD
	//m_ladderFilterSimd1->prepare(spec);	
	//m_ladderFilterSimd1->setMode(dsp::LadderFilter<dsp::SIMDRegister<float>>::Mode::LPF12);
	//TEST SIMD

	//COMB
	m_combFilter.needsInitBeforUsed();
	m_Oversampler.init();

	//m_bqFilterL1.setCoefficients(coeff.makeLowPass(m_Set->m_nSampleRate, 100.f));
	//m_bqFilterR1.setCoefficients(coeff.makeLowPass(m_Set->m_nSampleRate, 100.f));

	/*
	if (!isUI) {
		//m_bqEndLowShelfL.setCoefficients(coeff.makeLowShelf(m_Set->m_nSampleRate, 30.f, sqrt2over2, 0.16f));
		//m_bqEndLowShelfR.setCoefficients(coeff.makeLowShelf(m_Set->m_nSampleRate, 30.f, sqrt2over2, 0.16f));
		m_bqEndLowShelfL1.reset();
		m_bqEndLowShelfR1.reset();
		m_bqEndLowShelfL2.reset();
		m_bqEndLowShelfR2.reset();
		m_bqEndLowShelfL1.setCoefficients(coeff.makeHighPass(m_Set->m_nSampleRate, 35.f, sqrt2over2));
		m_bqEndLowShelfR1.setCoefficients(coeff.makeHighPass(m_Set->m_nSampleRate, 35.f, sqrt2over2));
		m_bqEndLowShelfL2.setCoefficients(coeff.makeHighPass(m_Set->m_nSampleRate, 35.f, sqrt2over2));
		m_bqEndLowShelfR2.setCoefficients(coeff.makeHighPass(m_Set->m_nSampleRate, 35.f, sqrt2over2));
	}
	*/

	//Quad filter
	memset(&FBP, 0, sizeof(FBP));
	bfirstRun = true; 
	m_filterCoefficientMaker[0].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load());
	m_filterCoefficientMaker[1].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load());
	m_filterCoefficientMaker[2].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load());
	
	SetQFB(0, 0, 0.f, 0.f, 0.f, 0, 0, 0, 0, 0, 0, 0); // init qfilter 
	   	  
	resetSmoothers();
}

void CVASTVcf::prepareForPlay() { //called on program change
	m_combFilter.prepareToPlay(m_Set->m_nSampleRate * C_FILTER_OVERSAMPLINGFACTOR, m_Set->m_nExpectedSamplesPerBlock * C_FILTER_OVERSAMPLINGFACTOR); //check
	restart();
}

void CVASTVcf::restart() {
	resetSmoothers();

	//HPF
	m_highpass.prepare(m_Set->m_nSampleRate);
	
	//COMB
	m_combFilter.restart();
	m_Oversampler.prepareForPlay();


	//Quad filter
	m_filterCoefficientMaker[0].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load()); //for real samplerate!
	m_filterCoefficientMaker[1].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load()); //for real samplerate!
	m_filterCoefficientMaker[2].prepareForPlay(m_Set->m_nSampleRate, 1, m_Set->m_fMasterTune.load()); //for real samplerate!
	
	SetQFB(0, 0, 0.f, 0.f, 0.f, 0, 0, 0, 0, 0, 0, 0); // init qfilter 

	/*
	m_bqFilterL1.reset();
	m_bqFilterL2.reset();
	m_bqFilterL3.reset();
	m_bqFilterR1.reset();
	m_bqFilterR2.reset();
	m_bqFilterR3.reset();
	*/

	m_paramType = 999;
}

void CVASTVcf::resetSmoothers() {
	//const double smoothTime = 0.03; //initially 0.002
	const double smoothTime = 0.005; //initially 0.002
	m_fCutoff_smoothed.reset(m_Set->m_nSampleRate, smoothTime);
	m_fResonance_smoothed.reset(m_Set->m_nSampleRate, smoothTime);
	m_fDrive_smoothed.reset(m_Set->m_nSampleRate, smoothTime);
	m_fScale_smoothed.reset(m_Set->m_nSampleRate, smoothTime);
	
	m_bSmoothersTakeNextValue = true; //need both?
	bfirstRun = true; //need both?

	m_fGain_smoothed.reset(m_Set->m_nSampleRate, smoothTime * 80.f);

	//memset(&FBP, 0, sizeof(FBP)); //causes clicks when same voice is played repeatedly
	
	//clear registers
	/*
	for (int j = 0; j < 6; j++) {
		for (int i = 0; i < n_filter_registers; i++)
			FBP.FU[j].R[i] = 0.f;
	}
	*/

	m_filterCoefficientMaker[0].Reset(); //reset smoothers
	m_filterCoefficientMaker[1].Reset(); //reset smoothers
	m_filterCoefficientMaker[2].Reset(); //reset smoothers
}

void CVASTVcf::SetQFB(VASTQFilterProcessState* Q, int e, float gain, float drive, float feedback, int ftype, int fsubtype, int ftype2, int fsubtype2, int ftype3, int fsubtype3, int numSamples) // Q == 0 means init(ialise)
{
	fbq = Q;
	fbqi = e;

	float bsize_inv = 1.f / numSamples;

	if (Q) {
		Q->FU[0].active[e] = 0xffffffff;
		Q->FU[1].active[e] = 0xffffffff;
		Q->FU[2].active[e] = 0xffffffff;
		Q->FU[3].active[e] = 0xffffffff;
		Q->FU[4].active[e] = 0xffffffff;
		Q->FU[5].active[e] = 0xffffffff;

		if (bfirstRun) {
			FBP.Gain = gain;
			FBP.Drive = drive;
			FBP.FB = feedback;
			bfirstRun = false;
		}

		set1f(Q->Gain, e, FBP.Gain); 
		set1f(Q->dGain, e, (gain - FBP.Gain) * bsize_inv); 
		set1f(Q->Drive, e, /* FBP.Drive */ drive);
		set1f(Q->dDrive, e, /*(Drive - FBP.Drive) * BLOCK_SIZE_OS_INV*/ (drive - FBP.Drive) * bsize_inv);
		set1f(Q->FB, e, /*FBP.FB*/ feedback);
		set1f(Q->dFB, e, /*(FB - FBP.FB) * BLOCK_SIZE_OS_INV*/ (feedback - FBP.FB) * bsize_inv);
		set1f(Q->Mix1, e, /*FBP.Mix1*/ 1.f);
		set1f(Q->dMix1, e, /*(FMix1 - FBP.Mix1) * BLOCK_SIZE_OS_INV*/ 0.f);
		set1f(Q->Mix2, e, /*FBP.Mix2*/ 1.f);
		set1f(Q->dMix2, e, /*(FMix2 - FBP.Mix2) * BLOCK_SIZE_OS_INV*/ 0.f);

		FBP.Gain = gain;
		FBP.Drive = drive;
		FBP.FB = feedback;

		//FBPMix1 = FMix1;
		//FBPMix2 = FMix2;

		set1f(Q->OutL, e, /*FBP.OutL*/ 1.f);
		set1f(Q->dOutL, e, /*(ampL - FBP.OutL) * */ 0.f);
		set1f(Q->OutR, e, /*FBP.OutR*/ 0.f);
		set1f(Q->dOutR, e, /*(ampR - FBP.OutR) * */ 0.f);

		set1f(Q->Out2L, e, /*FBP.OutL*/ 0.f);
		set1f(Q->dOut2L, e, /*(ampL - FBP.OutL) * */ 0.f);
		set1f(Q->Out2R, e, /*FBP.OutR*/ 1.f);
		set1f(Q->dOut2R, e, /*(ampR - FBP.OutR) * */ 0.f);

		set1f(Q->wsLPF, e, /*FBP.wsLPF*/ FBP.wsLPF); // remember state
		set1f(Q->FBlineL, e, /*FBP.FBlineL*/ FBP.FBlineL);
		set1f(Q->FBlineR, e, /*FBP.FBlineR*/ FBP.FBlineR);

		//Filter A
		if (ftype != fut_none) {
			for (int i = 0; i < n_cm_coeffs; i++)
			{
				set1f(Q->FU[0].C[i], e, m_filterCoefficientMaker[0].C[i]);	//L
				set1f(Q->FU[0].dC[i], e, m_filterCoefficientMaker[0].dC[i]);
				set1f(Q->FU[1].C[i], e, m_filterCoefficientMaker[0].C[i]);	//R
				set1f(Q->FU[1].dC[i], e, m_filterCoefficientMaker[0].dC[i]);
			}
			for (int i = 0; i < n_filter_registers; i++)
			{
				//set1f(Q->FU[0].R[i], e, FBPR[0][i]);
				//set1f(Q->FU[1].R[i], e, FBPR[1][i]);
				set1f(Q->FU[0].R[i], e, FBP.FU[0].R[i]);
				set1f(Q->FU[1].R[i], e, FBP.FU[1].R[i]);
			}
			Q->FU[0].DB[e] = FBP.Delay[0];
			Q->FU[1].DB[e] = FBP.Delay[1];
			Q->FU[0].WP[e] = FBP.FU[0].WP;
			Q->FU[1].WP[e] = FBP.FU[1].WP;
			if (ftype == fut_lpmoog) {
				int poles = 0;
				if (fsubtype == st_moog6)
					poles = 0;
				else if (fsubtype == st_moog12)
					poles = 1;
				else if (fsubtype == st_moog18)
					poles = 2;
				else if (fsubtype == st_moog24)
					poles = 3;
				else vassertfalse;
				Q->FU[0].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
				Q->FU[1].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
			}
		}

		//Filter B
		if (ftype2 != fut_none) {
			for (int i = 0; i < n_cm_coeffs; i++)
			{
				set1f(Q->FU[2].C[i], e, m_filterCoefficientMaker[1].C[i]);	//L
				set1f(Q->FU[2].dC[i], e, m_filterCoefficientMaker[1].dC[i]);
				set1f(Q->FU[3].C[i], e, m_filterCoefficientMaker[1].C[i]);	//R
				set1f(Q->FU[3].dC[i], e, m_filterCoefficientMaker[1].dC[i]);
			}
			for (int i = 0; i < n_filter_registers; i++)
			{
				//set1f(Q->FU[2].R[i], e, FBPR[2][i]);
				//set1f(Q->FU[3].R[i], e, FBPR[3][i]);
				set1f(Q->FU[2].R[i], e, FBP.FU[2].R[i]);
				set1f(Q->FU[3].R[i], e, FBP.FU[3].R[i]);
			}
			Q->FU[2].DB[e] = FBP.Delay[2];
			Q->FU[3].DB[e] = FBP.Delay[3];
			Q->FU[2].WP[e] = FBP.FU[2].WP;
			Q->FU[3].WP[e] = FBP.FU[3].WP;
			if (ftype2 == fut_lpmoog) {		
				int poles = 0;
				if (fsubtype2 == st_moog6)
					poles = 0;
				else if (fsubtype2 == st_moog12)
					poles = 1;
				else if (fsubtype2 == st_moog18)
					poles = 2;
				else if (fsubtype2 == st_moog24)
					poles = 3;
				else vassertfalse;
				Q->FU[2].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
				Q->FU[3].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
			}
		}

		//Filter C
		if (ftype3 != fut_none) {
			for (int i = 0; i < n_cm_coeffs; i++)
			{
				set1f(Q->FU[4].C[i], e, m_filterCoefficientMaker[2].C[i]);	//L
				set1f(Q->FU[4].dC[i], e, m_filterCoefficientMaker[2].dC[i]);
				set1f(Q->FU[5].C[i], e, m_filterCoefficientMaker[2].C[i]);	//R
				set1f(Q->FU[5].dC[i], e, m_filterCoefficientMaker[2].dC[i]);
			}
			for (int i = 0; i < n_filter_registers; i++)
			{
				//set1f(Q->FU[4].R[i], e, FBPR[4][i]);
				//set1f(Q->FU[5].R[i], e, FBPR[5][i]);
				set1f(Q->FU[4].R[i], e, FBP.FU[4].R[i]);
				set1f(Q->FU[5].R[i], e, FBP.FU[5].R[i]);
			}
			Q->FU[4].DB[e] = FBP.Delay[4];
			Q->FU[5].DB[e] = FBP.Delay[5];
			Q->FU[4].WP[e] = FBP.FU[4].WP;
			Q->FU[5].WP[e] = FBP.FU[5].WP;
			if (ftype3 == fut_lpmoog) {
				int poles = 0;
				if (fsubtype3 == st_moog6)
					poles = 0;
				else if (fsubtype3 == st_moog12)
					poles = 1;
				else if (fsubtype3 == st_moog18)
					poles = 2;
				else if (fsubtype3 == st_moog24)
					poles = 3;
				else vassertfalse;
				Q->FU[4].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
				Q->FU[5].WP[0] = poles; // LPMoog's stores number of poles - 0 = 6, 1 = 12, 2 = 18, 3 = 24
			}
		}
	}
}

void CVASTVcf::GetQFB()
{
	jassert(fbq != nullptr);

	//Filter A
	for (int i = 0; i < n_filter_registers; i++)
	{
		FBP.FU[0].R[i] = get1f(fbq->FU[0].R[i], fbqi); //L
		FBP.FU[1].R[i] = get1f(fbq->FU[1].R[i], fbqi); //R
	}
	for (int i = 0; i < n_cm_coeffs; i++)
	{
		m_filterCoefficientMaker[0].C[i] = get1f(fbq->FU[0].C[i], fbqi); //L
		//m_filterCoefficientMaker[0].C[i] = get1f(fbq->FU[1].C[i], fbqi); //R
	}
	FBP.FU[0].WP = fbq->FU[0].WP[fbqi];
	FBP.FU[1].WP = fbq->FU[1].WP[fbqi];

	//Filter B
	for (int i = 0; i < n_filter_registers; i++)
	{
		FBP.FU[2].R[i] = get1f(fbq->FU[2].R[i], fbqi); //L
		FBP.FU[3].R[i] = get1f(fbq->FU[3].R[i], fbqi); //R
	}
	for (int i = 0; i < n_cm_coeffs; i++)
	{
		m_filterCoefficientMaker[1].C[i] = get1f(fbq->FU[2].C[i], fbqi); //L
		//m_filterCoefficientMaker[1].C[i] = get1f(fbq->FU[3].C[i], fbqi); //R
	}
	FBP.FU[2].WP = fbq->FU[2].WP[fbqi];
	FBP.FU[3].WP = fbq->FU[3].WP[fbqi];

	//Filter C
	for (int i = 0; i < n_filter_registers; i++)
	{
		FBP.FU[4].R[i] = get1f(fbq->FU[4].R[i], fbqi); //L
		FBP.FU[5].R[i] = get1f(fbq->FU[5].R[i], fbqi); //R
	}
	for (int i = 0; i < n_cm_coeffs; i++)
	{
		m_filterCoefficientMaker[2].C[i] = get1f(fbq->FU[4].C[i], fbqi); //L
		//m_filterCoefficientMaker[2].C[i] = get1f(fbq->FU[5].C[i], fbqi); //R
	}
	FBP.FU[4].WP = fbq->FU[4].WP[fbqi];
	FBP.FU[5].WP = fbq->FU[5].WP[fbqi];

	FBP.FBlineL = get1f(fbq->FBlineL, fbqi);
	FBP.FBlineR = get1f(fbq->FBlineR, fbqi);
	FBP.wsLPF = get1f(fbq->wsLPF, fbqi);
}
//************************************
