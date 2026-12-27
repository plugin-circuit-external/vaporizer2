/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

#include "../VASTEngineHeader.h"
#include "VASTEffect.h"
#include "../VASTSettings.h"
#include "../Filter/VASTIIRFilter.h"
#include <math.h>

//==============================================================================

class CVASTMultibandCompressor : public CVASTEffect
{
public:
    //==============================================================================

	CVASTMultibandCompressor(VASTAudioProcessor* processor, CVASTSettings& set, int busnr);
	~CVASTMultibandCompressor();

    //==============================================================================

	void init() override;
	void initParameters();
	void initCompatibilityParameters() override; //new parameters go here
	void initCompatibilityParameters5() override {}; //new parameters go here
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
	void reset();
    void releaseResources() override;
    void processBlock(AudioSampleBuffer& audioSampleBuffer, MidiBuffer& midiBuffer, const int numSamples) override;
	void updateTiming() override {};

    //==============================================================================

    void getStateInformation (MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================

	void parameterChanged(const String& parameterID, float newValue) override;

	//==============================================================================

	
    //======================================


private:
	// One of the three frequency bands
	struct Band {
		std::atomic<float>** threshold_dB;
		std::atomic<float>** ratio;
		std::atomic<float>** attack_ms;
		std::atomic<float>** release_ms;
		std::atomic<float>** gain_dB;
		int thresholdDestination, ratioDestination, gainDestination;
		LinearSmoothedValue<float> threshold, ratioNow, gain;
		float reduction_dB = 0.f; // what the band is turned down by now
		float attack = 0.f, release = 0.f; // of the reduction, for each sample

		void prepare(double sampleRate);
		void beginBlock(double sampleRate);
		float process(float level, CVASTSettings& settings, modMatrixInputState& inputState);
	};

	enum { low, middle, high };

	// Two filters in a row at each edge, for each channel. Low: only [0]. High: only [0]. Middle: a highpass, then a lowpass
	struct Edges {
		CVASTIIRFilter low[2], middle[4], high[2];
	};

	void adjustLowband();
	void adjustHighband();

    //==============================================================================	
	//parameters
	std::atomic<float>* m_bMBCompOffOn = nullptr;
	std::atomic<float>* m_fMBCompFcLow = nullptr;;
	std::atomic<float>* m_fMBCompFcHigh = nullptr;
	std::atomic<float>* m_fMBCompThresholdLB = nullptr;
	std::atomic<float>* m_fMBCompThresholdMB = nullptr;
	std::atomic<float>* m_fMBCompThresholdHB = nullptr;
	std::atomic<float>* m_fMBCompAttackLB = nullptr;
	std::atomic<float>* m_fMBCompAttackMB = nullptr;
	std::atomic<float>* m_fMBCompAttackHB = nullptr;
	std::atomic<float>* m_fMBCompReleaseLB = nullptr;
	std::atomic<float>* m_fMBCompReleaseMB = nullptr;
	std::atomic<float>* m_fMBCompReleaseHB = nullptr;
	std::atomic<float>* m_fMBCompRatioLB = nullptr;
	std::atomic<float>* m_fMBCompRatioMB = nullptr;
	std::atomic<float>* m_fMBCompRatioHB = nullptr;
	std::atomic<float>* m_fMBCompGainLB = nullptr;
	std::atomic<float>* m_fMBCompGainMB = nullptr;
	std::atomic<float>* m_fMBCompGainHB = nullptr;
	
	LinearSmoothedValue<float> m_fMBCompFcLow_smoothed;
	LinearSmoothedValue<float> m_fMBCompFcHigh_smoothed;
	
	Edges m_edges[2];
	Band m_bands[3] = {
		{ &m_fMBCompThresholdLB, &m_fMBCompRatioLB, &m_fMBCompAttackLB, &m_fMBCompReleaseLB, &m_fMBCompGainLB,
			MODMATDEST::CompressorThresholdLowBand, MODMATDEST::CompressorRatioLowBand, MODMATDEST::CompressorLowGain },
		{ &m_fMBCompThresholdMB, &m_fMBCompRatioMB, &m_fMBCompAttackMB, &m_fMBCompReleaseMB, &m_fMBCompGainMB,
			MODMATDEST::CompressorThresholdMidBand, MODMATDEST::CompressorRatioMidBand, MODMATDEST::CompressorMidGain },
		{ &m_fMBCompThresholdHB, &m_fMBCompRatioHB, &m_fMBCompAttackHB, &m_fMBCompReleaseHB, &m_fMBCompGainHB,
			MODMATDEST::CompressorThresholdHighBand, MODMATDEST::CompressorRatioHighBand, MODMATDEST::CompressorHighGain },
	};

	CVASTSettings* m_Set;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CVASTMultibandCompressor)
};
