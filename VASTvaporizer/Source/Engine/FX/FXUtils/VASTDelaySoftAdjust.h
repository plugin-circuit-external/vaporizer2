/*
The delay of the comb filters: it glides to a new length by one sample per step.
*/

#pragma once

#include "VASTDelayRing.h"

class CVASTDelay
{
public:
	void allocate(double sampleRate, double maxDelay_ms) { // not on the audio thread
		m_sampleRate = float(sampleRate);
		m_ring.allocate(int(maxDelay_ms * sampleRate / 1000.0) + 4);
		m_needsReset = true;
	}

	void needsResetBeforUse() { m_needsReset = true; }

	void setDelay_mSec(float delay_ms) {
		m_delay_ms = delay_ms;
		if (m_length == 0.f)
			m_length = delay_ms * (m_sampleRate / 1000.f);
	}

	float getDelay_mSec() const { return m_delay_ms; }

	// Between a reset and the first step there is nothing to read
	bool isEmpty() const { return m_whole == 0; }

	float readDelay() {
		if (m_needsReset) {
			m_needsReset = false;
			clear();
		}

		const double target = double(m_delay_ms) * (double(m_sampleRate) / 1000.0);
		if (m_length != target) {
			m_length += m_length < target ? 1.f : -1.f;
			m_whole = juce::jlimit(0, m_ring.size() - 2, int(m_length));
		}

		const float value = m_ring.read(m_whole, m_length - float(int(m_length)));
		if (std::fabs(value) <= 10.f)
			return value;
		clear(); // it got out of hand, or is not a number
		return 0.f;
	}

	void writeDelayAndInc(float value) {
		m_ring.write(value);
		m_ring.advance();
	}

	// Back to a new one's state
	void reset() {
		clear();
		m_length = m_delay_ms = 0.f;
		m_needsReset = false;
	}

private:
	void clear() {
		m_ring.clear();
		m_whole = 0;
	}

	VASTDelayRing m_ring;
	float m_sampleRate = 44100.f;
	float m_delay_ms = 0.f;
	float m_length = 0.f; // now, in samples
	int m_whole = 0;
	bool m_needsReset = true;
};
