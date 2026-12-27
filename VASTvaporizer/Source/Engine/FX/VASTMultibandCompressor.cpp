/*
VAST Dynamics Audio Software (TM)

All modulators tested: OK
*/

#include "VASTMultibandCompressor.h"
#include "../VASTEngineHeader.h"
#include "../../Plugin/VASTAudioProcessor.h"
#include "VASTEffect.h"
#include "../VASTSettings.h"

//==============================================================================


CVASTMultibandCompressor::CVASTMultibandCompressor(VASTAudioProcessor* processor, CVASTSettings& set, int busnr) : m_Set(&set) {
	my_processor = processor;
	myBusnr = busnr;
	setEffectName("COMPRESSOR");

	m_bIsOff = true;
	m_bShallBeOff = true;
	m_iSoftFade = 0;
}

void CVASTMultibandCompressor::initParameters() {
	AudioProcessorValueTreeState& parameters = my_processor->getParameterTree();

	createAndAddParameter(&m_bMBCompOffOn, parameters, 1, "m_bMBCompOffOn", "Compressor on / off", "On", 0,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.0f, 1.0f, 1.0f), 0.0f,
		CVASTParamState::toggleButtonValueToTextFunction,
		CVASTParamState::toggleButtonTextToValueFunction,
		false, true, true, true,
		true);

	createAndAddParameter(&m_fMBCompFcLow, parameters, 1, "m_fMBCompFcLow", "Compressor low band cut frequency (hz)", "Lo(Hz)", 1,
		MODMATDEST::CompressorLowFreq,
		NormalisableRange<float>(50.0f, 4000.0f), 1500.0f,
		[](float value) {return String(value) + " Hz"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fMBCompFcHigh, parameters, 1, "m_fMBCompFcHigh", "Compressor high band cut frequency (hz)", "Hi(Hz)", 2,
		MODMATDEST::CompressorHighFreq,
		NormalisableRange<float>(5000.0f, 10000.0f), 6700.0f,
		[](float value) {return String(value) + " Hz"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);

	//low band
	createAndAddParameter(&m_fMBCompThresholdLB, parameters, 1, "m_fMBCompThresholdLB", "Compressor threshold low band (dB)", "Thres", 3,
		MODMATDEST::CompressorThresholdLowBand,
		NormalisableRange<float>(-60.0f, -0.0001f), -40.0f,
		[](float value) {return String(value) + " dB" ; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fMBCompRatioLB, parameters, 1, "m_fMBCompRatioLB", "Compressor ratio low band (:1)", "Ratio", 4,
		MODMATDEST::CompressorRatioLowBand,
		NormalisableRange<float>(1.f, 100.f, 0.000001f, 0.3f, false), 40.0f,
		[](float value) {return String(value) + " :1"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);

	createAndAddParameter(&m_fMBCompAttackLB, parameters, 1, "m_fMBCompAttackLB", "Attack low band (ms)", "Atk", 5,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 80.0f), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);
	createAndAddParameter(&m_fMBCompReleaseLB, parameters, 1, "m_fMBCompReleaseLB", "Release low band (ms)", "Rel", 6,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 1000.0f), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);

	createAndAddParameter(&m_fMBCompGainLB, parameters, 1, "m_fMBCompGainLB", "Compressor gain low band (dB)", "LowGain", 7,
		MODMATDEST::CompressorLowGain,
		NormalisableRange<float>(0.0f, 40.f), 14.0f,
		[](float value) {return String(value) + " dB"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);

	//mid band
	createAndAddParameter(&m_fMBCompThresholdMB, parameters, 1, "m_fMBCompThresholdMB", "Compressor threshold mid band (dB)", "Thres", 8,
		MODMATDEST::CompressorThresholdMidBand,
		NormalisableRange<float>(-60.0f, -0.0001f), -10.0f,
		[](float value) {return String(value) + " dB"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fMBCompRatioMB, parameters, 1, "m_fMBCompRatioMB", "Compressor ratio mid band (:1)", "Ratio", 9,
		MODMATDEST::CompressorRatioMidBand,
		NormalisableRange<float>(1.f, 100.f, 0.000001f, 0.3f, false), 25.0f,
		[](float value) {return String(value) + " :1"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fMBCompAttackMB, parameters, 1, "m_fMBCompAttackMB", "Attack mid band (ms)", "Atk", 10,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 80.0), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);
	createAndAddParameter(&m_fMBCompReleaseMB, parameters, 1, "m_fMBCompReleaseMB", "Release mid band (ms)", "Rel", 11,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 1000.0f), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);
	
	createAndAddParameter(&m_fMBCompGainMB, parameters, 1, "m_fMBCompGainMB", "Compressor gain mid band (dB)", "MidGain", 12,
		MODMATDEST::CompressorMidGain,
		NormalisableRange<float>(0.0f, 40.f), 8.0f,
		[](float value) {return String(value) + " dB"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);

	//high band	
	createAndAddParameter(&m_fMBCompThresholdHB, parameters, 1, "m_fMBCompThresholdHB", "Compressor threshold high band (dB)", "Thres", 13,
		MODMATDEST::CompressorThresholdHighBand,
		NormalisableRange<float>(-60.0f, -0.0001f), -40.0f,
		[](float value) {return String(value) + " dB"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	createAndAddParameter(&m_fMBCompRatioHB, parameters, 1, "m_fMBCompRatioHB", "Compressor ratio high band (:1)", "Ratio", 14,
		MODMATDEST::CompressorRatioHighBand,
		NormalisableRange<float>(1.f, 100.f, 0.000001f, 0.3f, false), 55.0f,
		[](float value) {return String(value) + " :1"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
	
	createAndAddParameter(&m_fMBCompAttackHB, parameters, 1, "m_fMBCompAttackHB", "Attack high band (ms)", "Atk", 15,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 80.0), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);
	createAndAddParameter(&m_fMBCompReleaseHB, parameters, 1, "m_fMBCompReleaseHB", "Release high band (ms)", "Rel", 16,
		MODMATDEST::NoDestination,
		NormalisableRange<float>(0.1f, 1000.0f), 4.0f,
		[](float value) {return String(value) + " ms"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false);
	
	createAndAddParameter(&m_fMBCompGainHB, parameters, 1, "m_fMBCompGainHB", "Compressor gain high band (dB)", "HighGain", 17,
		MODMATDEST::CompressorHighGain,
		NormalisableRange<float>(0.0f, 40.f), 10.0f,
		[](float value) {return String(value) + " dB"; },
		CVASTParamState::floatSliderTextToValueFunction,
		false, true, false, false,
		true);
}

void CVASTMultibandCompressor::initCompatibilityParameters() {
	// all new parameters go here
}

CVASTMultibandCompressor::~CVASTMultibandCompressor() {
	AudioProcessorValueTreeState& parameters = ((VASTAudioProcessor*)my_processor)->getParameterTree();
	Array<AudioProcessorParameterWithID*> params = getParameters();
	for (int i = 0; i < params.size(); i++) {
		parameters.removeParameterListener(params[i]->paramID, (AudioProcessorValueTreeState::Listener*)this);
	}
}

void CVASTMultibandCompressor::parameterChanged(const String& parameterID, float newValue) {
	if (parameterID.startsWith("m_bMBCompOffOn")) {
		if (newValue == static_cast<int>(SWITCH::SWITCH_ON))
			switchOn();
		else
			switchOff();
	}
	else if (parameterID.startsWith("m_fMBCompFcLow")) {	
		m_fMBCompFcLow_smoothed.setTargetValue(*m_fMBCompFcLow);
		adjustLowband();
	}
	else if (parameterID.startsWith("m_fMBCompFcHigh")) {
		m_fMBCompFcHigh_smoothed.setTargetValue(*m_fMBCompFcHigh);
		adjustHighband();
	}
	else if (parameterID.startsWith("m_fMBCompThresholdLB")) {
		m_bands[low].threshold.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompThresholdHB")) {
		m_bands[high].threshold.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompThresholdMB")) {
		m_bands[middle].threshold.setTargetValue(newValue);
	}

	else if (parameterID.startsWith("m_fMBCompRatioLB")) {
		m_bands[low].ratioNow.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompRatioHB")) {
		m_bands[high].ratioNow.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompRatioMB")) {
		m_bands[middle].ratioNow.setTargetValue(newValue);
	}

	else if (parameterID.startsWith("m_fMBCompGainLB")) {
		m_bands[low].gain.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompGainHB")) {
		m_bands[high].gain.setTargetValue(newValue);
	}
	else if (parameterID.startsWith("m_fMBCompGainMB")) {
		m_bands[middle].gain.setTargetValue(newValue);
	}
}

void CVASTMultibandCompressor::init() {
	initParameters();
}

void CVASTMultibandCompressor::reset() {
	for (auto& band : m_bands)
		band.reduction_dB = 0.f;
	for (auto& edges : m_edges) {
		for (auto& filter : edges.low) filter.reset();
		for (auto& filter : edges.middle) filter.reset();
		for (auto& filter : edges.high) filter.reset();
	}

	if ((m_bIsOff == false) && (m_bShallBeOff == false)) {
		m_iSoftFade = 0;
		m_bShallBeOff = false; //refade in
		m_bIsOff = true;
	}
}

//==============================================================================

void CVASTMultibandCompressor::prepareToPlay(double, int samplesPerBlock) {
	//m_iSampleRate is set in userOversampling
	m_iExpectedSamplesPerBlock = samplesPerBlock;
	for (auto& band : m_bands)
		band.prepare(m_iSampleRate);
	m_fMBCompFcLow_smoothed.reset(m_iSampleRate, 0.02);
	m_fMBCompFcHigh_smoothed.reset(m_iSampleRate, 0.02);
	reset();

	m_fMBCompFcLow_smoothed.setTargetValue(*m_fMBCompFcLow);
	m_fMBCompFcHigh_smoothed.setTargetValue(*m_fMBCompFcHigh);
	adjustLowband();
	adjustHighband();
}

void CVASTMultibandCompressor::releaseResources() {
}

void CVASTMultibandCompressor::adjustLowband() {
	const double frequency = jmin(double(m_fMBCompFcLow_smoothed.getNextValue()), m_iSampleRate * 0.5);
	const auto below = IIRCoefficients::makeLowPass(m_iSampleRate, frequency);
	const auto above = IIRCoefficients::makeHighPass(m_iSampleRate, frequency);
	for (auto& edges : m_edges)
		for (int i = 0; i < 2; i++) {
			edges.low[i].setCoefficients(below);
			edges.middle[i].setCoefficients(above);
		}
}

void CVASTMultibandCompressor::adjustHighband() {
	const double frequency = jmin(double(m_fMBCompFcHigh_smoothed.getNextValue()), m_iSampleRate * 0.5);
	const auto below = IIRCoefficients::makeLowPass(m_iSampleRate, frequency);
	const auto above = IIRCoefficients::makeHighPass(m_iSampleRate, frequency);
	for (auto& edges : m_edges)
		for (int i = 0; i < 2; i++) {
			edges.middle[2 + i].setCoefficients(below);
			edges.high[i].setCoefficients(above);
		}
}

//==============================================================================

void CVASTMultibandCompressor::Band::prepare(double sampleRate) {
	for (auto* value : { &threshold, &ratioNow, &gain })
		value->reset(sampleRate, 0.02);
}

void CVASTMultibandCompressor::Band::beginBlock(double sampleRate) {
	attack = float(std::exp(-1000.0 / (sampleRate * attack_ms[0]->load())));
	release = float(std::exp(-1000.0 / (sampleRate * release_ms[0]->load())));
}

// Gives the factor for the band from the level of what it listens to
float CVASTMultibandCompressor::Band::process(float level, CVASTSettings& settings, modMatrixInputState& inputState) {
	const auto follow = [&](LinearSmoothedValue<float>& value, std::atomic<float>* parameter, int destination) {
		if (settings.modMatrixDestinationSetFast(destination))
			value.setTargetValue(settings.getParameterValueWithMatrixModulation(parameter, destination, &inputState));
		return value.getNextValue();
	};
	const float threshold_dBNow = follow(threshold, *threshold_dB, thresholdDestination);
	const float ratioValue = follow(ratioNow, *ratio, ratioDestination);
	const float gain_dBNow = follow(gain, *gain_dB, gainDestination);

	const float magnitude = std::fabs(level);
	const float level_dB = magnitude < 0.000001f ? -120.f : 20.f * std::log10(magnitude);
	const float over_dB = level_dB - threshold_dBNow;
	const float wanted_dB = over_dB >= 0.f ? over_dB - over_dB / ratioValue : 0.f;
	const float stay = wanted_dB > reduction_dB ? attack : release;
	reduction_dB = stay * reduction_dB + (1.f - stay) * wanted_dB;
	return std::pow(10.f, (gain_dBNow - reduction_dB) / 20.f);
}

void CVASTMultibandCompressor::processBlock(AudioSampleBuffer& buffer, MidiBuffer&, const int numSamples) {
	if (isOffAndShallBeOff() == true) return;

	ScopedNoDenormals noDenormals;

	modMatrixInputState inputState = ((VASTAudioProcessor*)my_processor)->m_pVASTXperience.m_Poly.getOldestNotePlayedInputState(0); // make parameter oldest or newest
	if (m_Set->modMatrixDestinationSetFast(MODMATDEST::CompressorLowFreq))
		m_fMBCompFcLow_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fMBCompFcLow, MODMATDEST::CompressorLowFreq, &inputState));
	if (m_fMBCompFcLow_smoothed.isSmoothing())
		adjustLowband();
	m_fMBCompFcLow_smoothed.skip(numSamples);
	if (m_Set->modMatrixDestinationSetFast(MODMATDEST::CompressorHighFreq))
		m_fMBCompFcHigh_smoothed.setTargetValue(m_Set->getParameterValueWithMatrixModulation(m_fMBCompFcHigh, MODMATDEST::CompressorHighFreq, &inputState));
	if (m_fMBCompFcHigh_smoothed.isSmoothing())
		adjustHighband();
	m_fMBCompFcHigh_smoothed.skip(numSamples);

	const bool isOn = *m_bMBCompOffOn == static_cast<int>(SWITCH::SWITCH_ON);
	for (auto& band : m_bands)
		band.beginBlock(m_iSampleRate);

	float* channels[] = { buffer.getWritePointer(0), buffer.getWritePointer(1) };
	for (int i = 0; i < numSamples; ++i) {
		float split[3][2];
		for (int c = 0; c < 2; c++) {
			auto& edges = m_edges[c];
			const float input = channels[c][i];
			split[low][c] = edges.low[1].process(edges.low[0].process(input));
			split[middle][c] = input;
			for (auto& filter : edges.middle)
				split[middle][c] = filter.process(split[middle][c]);
			split[high][c] = edges.high[1].process(edges.high[0].process(input));
		}
		if (! isOn) // the filters go on
			continue;

		inputState.currentFrame = i;
		float mixed[2] = {};
		for (int b = 0; b < 3; b++) {
			// the low band listens to the left input before the filters
			const float level = b == low ? channels[0][i] : 0.5f * split[b][0] + 0.5f * split[b][1];
			const float factor = m_bands[b].process(level, *m_Set, inputState);
			mixed[0] += factor * split[b][0];
			mixed[1] += factor * split[b][1];
		}
		channels[0][i] = mixed[0];
		channels[1][i] = mixed[1];
	}
	for (auto& edges : m_edges) {
		for (auto& filter : edges.low) filter.snapToZero();
		for (auto& filter : edges.middle) filter.snapToZero();
		for (auto& filter : edges.high) filter.snapToZero();
	}

	if (isOn) {
		const float fadeStart = float(m_iSoftFade) / float(C_MAX_SOFTFADE);
		for (int i = 0; i < numSamples; ++i)
			checkSoftFade();
		buffer.applyGainRamp(0, numSamples, fadeStart, float(m_iSoftFade) / float(C_MAX_SOFTFADE));
	}
}

//==============================================================================

void CVASTMultibandCompressor::getStateInformation (MemoryBlock& )
{
    //std::unique_ptr<XmlElement> xml (parameters.valueTreeState.state.createXml());
    //copyXmlToBinary (*xml, destData);
}

void CVASTMultibandCompressor::setStateInformation (const void* , int )
{
    //std::unique_ptr<XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    //if (xmlState != nullptr)
      //  if (xmlState->hasTagName (parameters.valueTreeState.state.getType()))
        //    parameters.valueTreeState.state = ValueTree::fromXml (*xmlState);
}
