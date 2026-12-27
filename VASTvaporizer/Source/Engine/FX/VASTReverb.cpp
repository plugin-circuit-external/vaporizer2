/*
VAST Dynamics Audio Software (TM)

All modulators tested: OK
*/

#include "VASTReverb.h"
#include "../VASTSettings.h"
#include "../VASTEngineHeader.h"
#include "../../Plugin/VASTAudioProcessor.h"
#include "VASTEffect.h"

CVASTReverb::CVASTReverb(VASTAudioProcessor* processor, CVASTSettings& set, int busnr) : m_Set(&set) {
	my_processor = processor;
	myBusnr = busnr;

	m_bIsOff = true;
	m_bShallBeOff = true;
	m_iSoftFade = 0;

	setEffectName("REVERB");
}

void CVASTReverb::initParameters() {
	AudioProcessorValueTreeState& parameters = my_processor->getParameterTree();
	createAndAddParameter(&m_bReverbOnOff, parameters, 1, "m_bReverbOnOff", "Reverb on / off", "On", 0,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.0f, 1.0f, 1.0f), 0.0f,
		CVASTParamState::toggleButtonValueToTextFunction,
		CVASTParamState::toggleButtonTextToValueFunction,
		false, true, true, true,
		true);
	createAndAddParameter(&m_fReverbDryWet, parameters, 1, "m_fReverbDryWet", "Reverb dry / wet (no effect - full effect)", "DryWet", 1,
		MODMATDEST::ReverbDryWet,
		NormalisableRange<float>(0, 100), 10.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true); 
	
	createAndAddParameter(&m_uReverbMode, parameters, 1, "m_uReverbMode", "Mode", "Mode", 2,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.0f, 1.0f, 1.0f), 1.0f,
		[](float value) { return StringArray("Room", "Plate")[int(value)]; },
		[](String text) { return StringArray("Room", "Plate").indexOf(StringRef(text), true); },
		false, true, true, false,
		true);	
	createAndAddParameter(&m_fReverbLowcut, parameters, 1, "m_fReverbLowcut", "Reverb lowcut frequency", "Lowcut", 3,
		MODMATDEST::ReverbLowcut,
		NormalisableRange<float>(50.f, 18000.f, 0.001f, 0.3f, false), 100.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fReverbPredelay, parameters, 1, "m_fReverbPredelay", "Reverb predelay (ms)", "Predelay", 5,
		MODMATDEST::ReverbPredelay,
		NormalisableRange<float>(0.f, 1000.f), 100.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fReverbSize, parameters, 1, "m_fReverbSize", "Reverb size - 0 is small room , 100 is plate / cathedral", "Size", 6,
		MODMATDEST::ReverbSize,
		NormalisableRange<float>(0, 100), 100.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fReverbDamping, parameters, 1, "m_fReverbDamping", "Reverb damping", "Damping", 7,
		MODMATDEST::ReverbDamping,
		NormalisableRange<float>(0, 100), 10.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fReverbFeedback, parameters, 1, "m_fReverbFeedback", "Reverb feedback", "Feedback", 8,
		MODMATDEST::ReverbFeedback,
		NormalisableRange<float>(0, 5000), 2000.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fReverbGain, parameters, 1, "m_fReverbGain", "Reverb output gain", "Gain", 9,
		MODMATDEST::ReverbGain,
		NormalisableRange<float>(0, 200), 100,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
}

void CVASTReverb::initCompatibilityParameters() {
	// all new parameters go here
	AudioProcessorValueTreeState& parameters = my_processor->getParameterTree();
	createAndAddParameter(&m_fReverbHighcut, parameters, 1, "m_fReverbHighcut", "Reverb highcut frequency", "Highcut", 4,
		MODMATDEST::ReverbHighcut,
		NormalisableRange<float>(50.f, 18000.f, 0.001f, 0.3f, false), 18000.f,
		CVASTParamState::floatSliderValueToTextFunction,
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
}

void CVASTReverb::parameterChanged(const String& parameterID, float newValue) {
	if (parameterID.startsWith("m_bReverbOnOff")) {
		if (newValue == static_cast<int>(SWITCH::SWITCH_ON)) {
			reset();
			switchOn();
		}
		else
			switchOff();
	}
	// reverb only effects reverb
	else if (parameterID.startsWith("m_uReverbMode")) {
		updateVariables();
	}
	else if (parameterID.startsWith("m_fReverbDamping")) {
		m_fReverbDamping_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbSize")) {
		m_fReverbSize_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbPredelay")) {
		m_fReverbPredelay_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbLowcut")) {
		m_fReverbLowcut_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbHighcut")) {
		m_fReverbHighcut_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbFeedback")) {
		m_fReverbFeedback_smoothed.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fReverbGain")) {
		m_fReverbGain_smoothed.setTargetValue(newValue);
	}
}


CVASTReverb::~CVASTReverb(void) {
	AudioProcessorValueTreeState& parameters = ((VASTAudioProcessor*)my_processor)->getParameterTree();
	Array<AudioProcessorParameterWithID*> params = getParameters();
	for (int i = 0; i < params.size(); i++) {
		parameters.removeParameterListener(params[i]->paramID, (AudioProcessorValueTreeState::Listener*)this);
	}
}

void CVASTReverb::releaseResources() {

}

void CVASTReverb::init() {
	initParameters();
	reset();
}

void CVASTReverb::prepareToPlay(double , int samplesPerBlock) {
	m_iExpectedSamplesPerBlock = samplesPerBlock;
	//m_iSampleRate is set in useOversampling
	// up to 2 seconds predelay

	const double smoothTime = 0.02;  //check 1e-3?
	m_fReverbGain_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbDryWet_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbFeedback_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbSize_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbPredelay_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbLowcut_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbHighcut_smoothed.reset(m_iSampleRate, smoothTime);
	m_fReverbDamping_smoothed.reset(m_iSampleRate, smoothTime);

	float fQ = 0.707f;
	m_lowCutBiquadL.calcBiquad(CVASTBiQuad::HIGHPASS, *m_fReverbLowcut, m_iSampleRate, fQ, -18.0f);
	m_lowCutBiquadR.copySettingsFrom(&m_lowCutBiquadL);
	m_lowCutBiquad1.copySettingsFrom(&m_lowCutBiquadL);

	m_highCutBiquadL.calcBiquad(CVASTBiQuad::LOWPASS, *m_fReverbHighcut, m_iSampleRate, fQ, -18.0f);
	m_highCutBiquadR.copySettingsFrom(&m_highCutBiquadL);
	m_highCutBiquad1.copySettingsFrom(&m_highCutBiquadL);

	m_fReverbSize_smoothed.setTargetValue(*m_fReverbSize);
	m_fSizeMod = *m_fReverbSize;
	m_fReverbPredelay_smoothed.setTargetValue(*m_fReverbPredelay);
	m_fPredelayMod = *m_fReverbPredelay;
	m_fReverbDamping_smoothed.setTargetValue(*m_fReverbDamping);
	m_fDampingMod = *m_fReverbDamping;
	m_fReverbFeedback_smoothed.setTargetValue(*m_fReverbFeedback);
	m_fFeedbackMod = *m_fReverbFeedback;

	m_room.allocate(m_iSampleRate);

	reset(); //CHECK NEW
	m_plateReverb.setSampleRate(m_iSampleRate);

	m_plateReverb.setParameter(MVerb<float>::BANDWIDTHFREQ, 1.0f);
	m_plateReverb.setParameter(MVerb<float>::DAMPINGFREQ, 0.9f);
//	m_plateReverb.setParameter(MVerb<float>::DECAY, 0.8f);
//	m_plateReverb.setParameter(MVerb<float>::MIX, 0.7f);
	m_plateReverb.setParameter(MVerb<float>::EARLYMIX, 1.0f);
	m_plateReverb.setParameter(MVerb<float>::GAIN, 1.0f);
//	m_plateReverb.setParameter(MVerb<float>::SIZE, 1.0f);
	m_plateReverb.setParameter(MVerb<float>::DENSITY, 1.0f);
	m_plateReverb.setParameter(MVerb<float>::PREDELAY, 0.1f);  
	
	// --- do the flush
	updateVariables();
	
}

void CVASTReverb::reset() {
	m_room.reset();
	m_plateReverb.reset();
	m_plateReverb.setParameter(MVerb<float>::SIZE, 1.0f);

	m_lowCutBiquad1.flushDelays();
	m_lowCutBiquadL.flushDelays();
	m_lowCutBiquadR.flushDelays();

	m_highCutBiquad1.flushDelays();
	m_highCutBiquadL.flushDelays();
	m_highCutBiquadR.flushDelays();

	if ((m_bIsOff == false) && (m_bShallBeOff == false)) {
		m_iSoftFade = 0;
		m_bShallBeOff = false; //refade in
		m_bIsOff = true;
	}
}

void CVASTReverb::updateVariables() {
	m_room.set(m_fPredelayMod, m_fFeedbackMod, m_fDampingMod * 0.01f);
	m_plateReverb.setParameter(MVerb<float>::DAMPINGFREQ, (m_fDampingMod * 0.01f));
	m_plateReverb.setParameter(MVerb<float>::PREDELAY, (m_fPredelayMod / 200.f)); //200?? why??
	m_plateReverb.setParameter(MVerb<float>::MIX, (m_fSizeMod * 0.01f));
	m_plateReverb.setParameter(MVerb<float>::DECAY, ((m_fFeedbackMod / 5000.0f) * 0.76f));  // <0.86 otherwise endless feedback!
}

void CVASTReverb::processBlock(AudioSampleBuffer& buffer, MidiBuffer& , const int numSamples) {
	
	if (isOffAndShallBeOff() == true) return;

	modMatrixInputState inputState;
	float* bufferWritePointerL = buffer.getWritePointer(0);
	float* bufferWritePointerR = buffer.getWritePointer(1);

	//for (int currentFrameOSAdjusted = 0; currentFrameOSAdjusted < buffer.getNumSamples() * m_Set->m_nOversamplingRatio; currentFrameOSAdjusted += m_Set->m_nOversamplingRatio) {
	for (int currentFrame = 0; currentFrame < numSamples ; currentFrame += 1) {
		checkSoftFade();

		int currentFrameOSAdjusted = currentFrame;
		if (m_bOversampling) currentFrameOSAdjusted /= C_OVERSAMPLING_RATIO;

		inputState = ((VASTAudioProcessor*)my_processor)->m_pVASTXperience.m_Poly.getOldestNotePlayedInputState(currentFrameOSAdjusted); // make parameter oldest or newest

		m_fReverbGain_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbGain, MODMATDEST::ReverbGain, &inputState));
		float lReverbGain = m_fReverbGain_smoothed.getNextValue();

		m_fReverbDryWet_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbDryWet, MODMATDEST::ReverbDryWet, &inputState));
		float lReverbDryWet = m_fReverbDryWet_smoothed.getNextValue();

		m_fReverbLowcut_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbLowcut, MODMATDEST::ReverbLowcut, &inputState));
		if (m_fReverbLowcut_smoothed.isSmoothing()) {
			float lReverbLowcut = m_fReverbLowcut_smoothed.getNextValue();
			float fQ = 0.707f;
			m_lowCutBiquadL.calcBiquad(CVASTBiQuad::HIGHPASS, lReverbLowcut, m_iSampleRate, fQ, -18.0f);
			m_lowCutBiquadR.copySettingsFrom(&m_lowCutBiquadL);
			m_lowCutBiquad1.copySettingsFrom(&m_lowCutBiquadL);
		}

		m_fReverbHighcut_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbHighcut, MODMATDEST::ReverbHighcut, &inputState));
		if (m_fReverbHighcut_smoothed.isSmoothing()) {
			float lReverbHighcut = m_fReverbHighcut_smoothed.getNextValue();
			float fQ = 0.707f;
			m_highCutBiquadL.calcBiquad(CVASTBiQuad::LOWPASS, lReverbHighcut, m_iSampleRate, fQ, -18.0f);
			m_highCutBiquadR.copySettingsFrom(&m_highCutBiquadL);
			m_highCutBiquad1.copySettingsFrom(&m_highCutBiquadL);
		}

		m_fReverbFeedback_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbFeedback, MODMATDEST::ReverbFeedback, &inputState));
		m_fFeedbackMod = m_fReverbFeedback_smoothed.getNextValue();

		m_fReverbSize_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbSize, MODMATDEST::ReverbSize, &inputState));
		m_fSizeMod = m_fReverbSize_smoothed.getNextValue();

		m_fReverbPredelay_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbPredelay, MODMATDEST::ReverbPredelay, &inputState));
		m_fPredelayMod = m_fReverbPredelay_smoothed.getNextValue();

		m_fReverbDamping_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fReverbDamping, MODMATDEST::ReverbDamping, &inputState));
		m_fDampingMod = m_fReverbDamping_smoothed.getNextValue();

		if (m_fReverbFeedback_smoothed.isSmoothing() || m_fReverbSize_smoothed.isSmoothing() || m_fReverbPredelay_smoothed.isSmoothing() || m_fReverbDamping_smoothed.isSmoothing())
			updateVariables();		

		//DryWet Mod
		float fIn[2];
		float fReverbOut[2];
		fIn[0] = bufferWritePointerL[currentFrame];
		fIn[1] = bufferWritePointerR[currentFrame];

		if (*m_uReverbMode == 0.f) {//room
			//pre filter and drywet is done inside
			processAudioFrame(fIn, fReverbOut, 2, 2, currentFrame, lReverbDryWet); //room reverb

		}
		else { //plate
			fIn[0] = m_lowCutBiquadL.doBiQuad(fIn[0]); //do pre filter
			fIn[1] = m_lowCutBiquadR.doBiQuad(fIn[1]); //do pre filter

			fIn[0] = m_highCutBiquadL.doBiQuad(fIn[0]); //do pre filter
			fIn[1] = m_highCutBiquadR.doBiQuad(fIn[1]); //do pre filter

			m_plateReverb.process(fIn, fReverbOut); //plate reverb

			fReverbOut[0] = bufferWritePointerL[currentFrame] + (float(m_iSoftFade) / float(C_MAX_SOFTFADE)) * (lReverbDryWet / 100.0) * (m_fSizeMod * 0.01f) * fReverbOut[0];
			fReverbOut[1] = bufferWritePointerR[currentFrame] + (float(m_iSoftFade) / float(C_MAX_SOFTFADE)) * (lReverbDryWet / 100.0) * (m_fSizeMod * 0.01f) * fReverbOut[1];
		}
		
		bufferWritePointerL[currentFrame] = fReverbOut[0] * lReverbGain * 0.01f;
		bufferWritePointerR[currentFrame] = fReverbOut[1] * lReverbGain * 0.01f;
	}
}

bool CVASTReverb::processAudioFrame(float* pInputBuffer, float* pOutputBuffer, MYUINT, MYUINT, int , float dryWet) {
	float input = 0.5f * (pInputBuffer[0] + pInputBuffer[1]);
	input = m_lowCutBiquad1.doBiQuad(input);
	input = m_highCutBiquad1.doBiQuad(input);

	float left = 0.f;
	float right = 0.f;
	if (! m_bIsOff)
		m_room.process(input, left, right);

	const float wet = (float(m_iSoftFade) / float(C_MAX_SOFTFADE)) * (dryWet * 0.01f) * (m_fSizeMod * 0.01f);
	pOutputBuffer[0] = pInputBuffer[0] + wet * left;
	pOutputBuffer[1] = pInputBuffer[1] + wet * right;
	return true;
}

//==============================================================================

void CVASTReverb::getStateInformation(MemoryBlock& )
{
	//std::unique_ptr<XmlElement> xml (parameters.valueTreeState.state.createXml());
	//copyXmlToBinary (*xml, destData);
}

void CVASTReverb::setStateInformation(const void* , int )
{
	//std::unique_ptr<XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
	//if (xmlState != nullptr)
	//  if (xmlState->hasTagName (parameters.valueTreeState.state.getType()))
	//    parameters.valueTreeState.state = ValueTree::fromXml (*xmlState);
}
