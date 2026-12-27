/*
The stereo delay's line, inside an allpass. A new time is taken over after a short pause.
*/

#pragma once

#include "VASTDelayRing.h"

class CDelayLineAPF
{
public:
	void allocate(double sampleRate, double maxDelay_ms) { // not on the audio thread
		m_sampleRate = sampleRate;
		m_ring.allocate(int(maxDelay_ms * sampleRate / 1000.0) + 4);
		resetDelay();
	}

	void setAPF_g(float g) { m_g = g; }

	void setDelay_mSec(double delay_ms) {
		if (delay_ms == m_delay_ms)
			return;
		if (m_pause > 0) {
			m_next_ms = delay_ms;
			return;
		}
		if (std::fabs(delay_ms - m_delay_ms) < 15.0) {
			takeOver(); // too little for a change
			return;
		}
		m_delay_ms = delay_ms;
		m_next_ms = 0.0;
		m_fraction = 0.f;
		m_pause = c_pause;
	}

	float readDelay() {
		float value = m_ring.read(m_whole, m_fraction);
		if (! (std::fabs(value) <= 10.f)) {
			value = 0.f; // it got out of hand, or is not a number
			resetDelay();
		}
		if (m_pause > 0) {
			if (--m_pause > 0)
				return 0.f;
			takeOver();
			m_pause = -1;
			if (m_next_ms != 0.0)
				setDelay_mSec(m_next_ms);
		}
		return value;
	}

	float processAudio(float input) {
		const float delayed = readDelay();
		float output = input;
		float stored = input;
		if (m_whole != 0) {
			stored = input + m_g * delayed;
			output = VASTDelayRing::flush(delayed - m_g * stored);
		}
		m_ring.write(stored);
		m_ring.advance();
		return output;
	}

	void resetDelay() {
		m_ring.clear();
		m_whole = 0;
		m_fraction = 0.f;
		m_next_ms = 0.0;
		m_pause = m_delay_ms != 0.0 ? c_pause : 0;
	}

	// Back to a new one's state, with this time at once
	void reset(double delay_ms) {
		m_delay_ms = delay_ms;
		resetDelay();
	}

private:
	void takeOver() {
		const double length = m_delay_ms * (m_sampleRate / 1000.0);
		m_whole = juce::jlimit(0, m_ring.size() - 2, int(length));
		m_fraction = float(length - int(length));
	}

	static constexpr int c_pause = 441; // reads, two for each sample

	VASTDelayRing m_ring;
	double m_sampleRate = 44100.0;
	double m_delay_ms = 0.0;
	double m_next_ms = 0.0;
	float m_g = 0.f;
	float m_fraction = 0.f;
	int m_whole = 0;
	int m_pause = 0;
};
