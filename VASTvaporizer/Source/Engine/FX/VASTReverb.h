/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

#include "../Filter/VASTBiQuadFilter.h"
#include "../VASTSettings.h"
#include "FXUtils/VASTMVerb.h"
#include "FXUtils/VASTRoomReverb.h"
#include "VASTEffect.h"

class CVASTReverb : public CVASTEffect
{
public:

	//==============================================================================

	CVASTReverb(VASTAudioProcessor* processor, CVASTSettings& set, int busnr);
	~CVASTReverb();

	//==============================================================================

	void init() override;
	void initParameters(); //must not add parameters here anymore - will change sequence
	void initCompatibilityParameters() override; //new parameters go here
	void initCompatibilityParameters5() override {}; //new parameters go here
	void allocate(int samplesPerBlock) override;
	void restart() override;
	void reset(); //called when switch toggled
	void releaseResources() override;
	void processBlock(AudioSampleBuffer& audioSampleBuffer, MidiBuffer& midiBuffer, const int numSamples) override;
	void updateTiming() override {};

	//==============================================================================

	void getStateInformation(MemoryBlock& destData) override;
	void setStateInformation(const void* data, int sizeInBytes) override;

	//==============================================================================

	void parameterChanged(const String& parameterID, float newValue) override;

	//==============================================================================

	void updateVariables();
	bool processAudioFrame(float* pInputFrame, float* pOutputFrame, MYUINT uNumInputChannels, MYUINT uNumOutputChannels, int currentFrameOSAdjusted, float dryWet);

private:
	std::atomic<float>* m_bReverbOnOff = nullptr;
	std::atomic<float>* m_uReverbMode = nullptr;
	std::atomic<float>* m_fReverbDryWet = nullptr;
	std::atomic<float>* m_fReverbSize = nullptr;
	std::atomic<float>* m_fReverbPredelay = nullptr;
	std::atomic<float>* m_fReverbFeedback = nullptr;
	std::atomic<float>* m_fReverbLowcut = nullptr;
	std::atomic<float>* m_fReverbHighcut = nullptr;
	std::atomic<float>* m_fReverbGain = nullptr;
	std::atomic<float>* m_fReverbDamping = nullptr;

	LinearSmoothedValue<float> m_fReverbGain_smoothed;
	LinearSmoothedValue<float> m_fReverbDryWet_smoothed;
	LinearSmoothedValue<float> m_fReverbFeedback_smoothed;
	LinearSmoothedValue<float> m_fReverbSize_smoothed;
	LinearSmoothedValue<float> m_fReverbPredelay_smoothed;
	LinearSmoothedValue<float> m_fReverbLowcut_smoothed;
	LinearSmoothedValue<float> m_fReverbHighcut_smoothed;
	LinearSmoothedValue<float> m_fReverbDamping_smoothed;

	float m_fSizeMod = 1.f;
	float m_fFeedbackMod = 1.f;
	float m_fDampingMod = 1.f;
	float m_fPredelayMod = 1.f;

	CVASTSettings* m_Set;

	CVASTRoomReverb m_room;

	//Lowcut biquad
	CVASTBiQuad m_lowCutBiquad1;
	CVASTBiQuad m_lowCutBiquadL;
	CVASTBiQuad m_lowCutBiquadR;

	//Lowcut biquad
	CVASTBiQuad m_highCutBiquad1;
	CVASTBiQuad m_highCutBiquadL;
	CVASTBiQuad m_highCutBiquadR;

	MVerb<float> m_plateReverb;
	JUCE_LEAK_DETECTOR(CVASTReverb)
};




