/*
The reverb's room mode: Schroeder's reverb. Delay, two allpasses, a lowpass, then for each side four combs side by side
(their signs alternate), a lowpass for the damping and one more allpass.
*/

#pragma once

#include "VASTDelayRing.h"

class CVASTRoomReverb
{
public:
	void allocate(double sampleRate) { // not on the audio thread
		m_samplesPer_ms = float(int(sampleRate)) / 1000.f;
		m_before.allocate(int(c_longestPredelay_ms * m_samplesPer_ms) + 4);
		for (auto& allpass : m_input)
			allpass.line.allocate(m_samplesPer_ms);
		for (auto& side : m_sides) {
			for (auto& comb : side.combs)
				comb.allocate(m_samplesPer_ms);
			side.output.line.allocate(m_samplesPer_ms);
		}
		reset();
	}

	void reset() {
		m_before.clear();
		m_inputLowpass = 0.f;
		for (auto& allpass : m_input)
			allpass.line.ring.clear();
		for (auto& side : m_sides) {
			for (auto& comb : side.combs)
				comb.ring.clear();
			side.output.line.ring.clear();
			side.lowpass = 0.f;
		}
	}

	// decay_ms: the time in which the combs lose 60 dB
	void set(float predelay_ms, float decay_ms, float damping) {
		const float length = juce::jlimit(0.f, c_longestPredelay_ms, predelay_ms) * m_samplesPer_ms;
		m_beforeWhole = int(length);
		m_beforeFraction = length - float(m_beforeWhole);
		m_damping = damping;
		if (m_decay_ms == decay_ms)
			return;
		m_decay_ms = decay_ms;
		for (auto& side : m_sides)
			for (auto& comb : side.combs)
				comb.gain = std::pow(10.f, -3.f * comb.delay_ms / decay_ms);
	}

	void process(float input, float& left, float& right) {
		m_before.write(input);
		float x = m_before.read(m_beforeWhole, m_beforeFraction);
		m_before.advance();

		for (auto& allpass : m_input)
			x = allpass.process(x);
		m_inputLowpass = VASTDelayRing::flush(0.5f * x + 0.5f * m_inputLowpass);

		float* outputs[] = { &left, &right };
		for (int i = 0; i < 2; i++) {
			auto& side = m_sides[i];
			float sum = 0.f;
			float sign = 0.25f;
			for (auto& comb : side.combs) {
				const float delayed = comb.read();
				comb.push(VASTDelayRing::flush(m_inputLowpass + comb.gain * delayed));
				sum += sign * delayed;
				sign = -sign;
			}
			side.lowpass = VASTDelayRing::flush(sum * (1.f - m_damping) + m_damping * side.lowpass);
			*outputs[i] = side.output.process(side.lowpass);
		}
	}

private:
	struct Line {
		float delay_ms;
		float gain = 0.f;
		int whole = 1;
		float fraction = 0.f;
		VASTDelayRing ring;

		void allocate(float samplesPer_ms) {
			const float length = delay_ms * samplesPer_ms;
			whole = juce::jmax(1, int(length));
			fraction = length - float(int(length));
			ring.allocate(whole + 4);
		}
		float read() const { return ring.read(whole, fraction); }
		void push(float value) {
			ring.write(value);
			ring.advance();
		}
	};

	struct Allpass {
		Line line;

		float process(float input) {
			const float delayed = line.read();
			const float stored = input + line.gain * delayed;
			line.push(stored);
			return VASTDelayRing::flush(delayed - line.gain * stored);
		}
	};

	struct Side {
		Line combs[4];
		Allpass output;
		float lowpass = 0.f;
	};

	static constexpr float c_longestPredelay_ms = 1000.f;

	VASTDelayRing m_before;
	Allpass m_input[2] = { { { 13.28f, 0.7f } }, { { 28.13f, -0.7f } } };
	Side m_sides[2] = { { { { 31.71f }, { 37.11f }, { 40.23f }, { 44.14f } }, { { 9.38f, -0.6f } } },
		{ { { 30.47f }, { 33.98f }, { 41.41f }, { 42.58f } }, { { 11.f, 0.6f } } } };
	float m_inputLowpass = 0.f;
	float m_samplesPer_ms = 44.1f;
	float m_beforeFraction = 0.f;
	int m_beforeWhole = 0;
	float m_damping = 0.f;
	float m_decay_ms = -1.f;
};
