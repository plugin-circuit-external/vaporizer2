/*
One voice of the chorus: a delay of 5 to 30 ms, moved by a triangle, with feedback.
*/

#pragma once

#include "VASTDelayRing.h"
#include "../../Oscillator/VASTWaveTableOscillator.h"

class CVASTChorusLine
{
public:
	CVASTChorusLine(CVASTSettings& set) : m_LFO(set, nullptr) {}

	void init() {
		m_LFO.init();
		m_LFO.m_uPolarity = 0; // 0 to 1
		m_LFO.updateMainVariables(m_sampleRate, WAVE::tri, 1, 1.f, 0, 0.f);
		m_LFO.startLFOFrequency(1.f, -1);
	}

	void allocate(int sampleRate) { // not on the audio thread
		m_sampleRate = sampleRate;
		m_ring.allocate(int((c_shortest_ms + c_range_ms) * sampleRate / 1000.f) + 4);
		reset();
	}

	void reset() {
		m_ring.clear();
		m_LFO.reset(0);
		m_LFO.m_bNoteOn = true;
		m_LFO.updateMainVariables(m_sampleRate, WAVE::tri, 1, 1.f, 0, 0.f);
		m_LFO.setFrequency(0, true);
	}

	// The triangle from its beginning
	void restart() { m_LFO.restartPhase(); }

	void set(float frequency_hz, float depth_percent, float feedback_percent) {
		m_depth = depth_percent / 100.f;
		m_feedback = feedback_percent / 100.f;
		m_LFO.startLFOFrequency(frequency_hz, -1);
	}

	void setInverted(bool inverted) { m_LFO.m_bInvert = inverted; }

	float process(float input) {
		float position = 0.f;
		m_LFO.getOscillation(&position);
		const float length = (m_depth * (position * c_range_ms) + c_shortest_ms) * (float(m_sampleRate) / 1000.f);
		const int whole = juce::jlimit(1, m_ring.size() - 2, int(length));

		float delayed = m_ring.read(whole, length - float(int(length)));
		if (! (std::fabs(delayed) <= 10.f)) {
			delayed = 0.f; // it got out of hand, or is not a number
			m_ring.clear();
		}
		m_ring.write(input + m_feedback * delayed);
		m_ring.advance();
		return input + 0.5f * delayed;
	}

private:
	static constexpr float c_shortest_ms = 5.f;
	static constexpr float c_range_ms = 25.f;

	CVASTWaveTableOscillator m_LFO;
	VASTDelayRing m_ring;
	int m_sampleRate = 44100;
	float m_depth = 0.f;
	float m_feedback = 0.f;
};
