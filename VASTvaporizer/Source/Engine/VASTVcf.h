/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

#include "VASTEnvelope.h"
#include "Filter/VASTBiQuadFilter.h" 
#include "Filter/VASTSallenKeyHighpass.h"
#include "Filter/VASTVCFCombFilter.h"
#include "Oversampler/VASTOversampler.h"
#include "VASTEngineHeader.h"

/**************************/
#ifdef __aarch64__ //arm64
	#include "../sse2neon.h"
#else
	#include "emmintrin.h"
#endif
#include "Filter/VASTQFilterCoefficients.h" 
#include "Utils/VASTSynthfunctions.h" 
#include "Filter/VASTQFilter.h"

struct VASTQFilterProcessState; //forward declaration
class alignas(16) CVASTVcf
{
    
private:
    CVASTSettings* m_Set; //on top due to initializers list
    
public:
	CVASTVcf(CVASTSettings& set, MYUINT voiceNo, MYUINT filterNo, bool isUI);
	virtual ~CVASTVcf();
	void init();
	void prepareForPlay(); //main thread
	void restart(); //for the audio thread too

	//void processBlock(dsp::AudioBlock<float> filterBlock, modMatrixInputState* matrixInputState, sRoutingBuffers& routingBuffers, int startSample, int numSamples, bool isUI);

	//==========================================================================================================================

	//QUAD FILTER ************************************************************
	VASTQFilterCoefficients m_filterCoefficientMaker[3]; //0 filter A, 1 filter B, 2 filter C
	
	void GetQFB();
	void SetQFB(VASTQFilterProcessState* Q, int e, float gain, float drive, float feedback, int ftype, int fsubtype, int ftype2, int fsubtype2, int ftype3, int fsubtype3, int numSamples); // Q == 0 means init(ialise)

	struct
	{
		float Gain, FB, Mix1, Mix2, OutL, OutR, Out2L, Out2R, Drive, wsLPF, FBlineL, FBlineR;
		float Delay[6][MAX_FB_COMB + FIRipol_N];
		struct
		{
			float C[n_cm_coeffs], R[n_filter_registers];
			unsigned int WP;
			int type, subtype; // used for comparison with the last run
		} FU[6]; //0 Filter 1 L, 1 Filter 1 R, 2 Filter 2 L, 3 Filter 2 R, 4 Filter 3 L , 5 Filter 3 R	//was 0 Filter 1 L, 1 Filter 2 L, 1 Filter 2 R, 3 Filter 2 R
	} FBP; //this is allocated immediately because name is at the end

	VASTQFilterProcessState* fbq;
	int fbqi;	
	//QUAD FILTER ************************************************************

	CVASTSallenKeyHighpass m_highpass;

	void resetSmoothers();
	bool m_bSmoothersTakeNextValue = false;
	LinearSmoothedValue<float> m_fCutoff_smoothed;
	LinearSmoothedValue<float> m_fResonance_smoothed;
	LinearSmoothedValue<float> m_fScale_smoothed;

	CVASTVCFCombFilter m_combFilter;
	CVASTOversampler m_Oversampler;
    std::unique_ptr<AudioSampleBuffer> inBufferUp;
	dsp::LadderFilter<float> m_ladderFilter1;

private:
	MYUINT m_voiceNo = 0;
	MYUINT m_filterNo = 0;

	float m_attenuateFactor = 1.f;
	bool m_useOversampling = true;

	LinearSmoothedValue<float> m_fDrive_smoothed; //not per voice?
	LinearSmoothedValue<float> m_fGain_smoothed; //not per voice?

	MYUINT m_paramType = 999;
	String msType = "";
	bool mbFilter2 = false;
	bool mbFilter3 = false;

	bool bfirstRun = true;

	JUCE_LEAK_DETECTOR(CVASTVcf)
};
