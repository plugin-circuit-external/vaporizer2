/*
Delay memory for the delay effects: one ring of samples, read between two neighbours.
*/

#pragma once

#include "../../VASTEngineHeader.h"
#include <algorithm>
#include <cmath>
#include <vector>

class VASTDelayRing
{
public:
	void allocate(int numSamples) { // not on the audio thread
		m_samples.assign(size_t(numSamples < 4 ? 4 : numSamples), 0.f);
		m_head = 0;
	}

	void clear() {
		std::fill(m_samples.begin(), m_samples.end(), 0.f);
		m_head = 0;
	}

	int size() const { return int(m_samples.size()); }

	// The sample that was written `whole` steps ago, on the way to the one before it. 0 is the oldest one, until this step is written
	float read(int whole, float fraction) const {
		return fraction * at(whole + 1) + (1.f - fraction) * at(whole);
	}

	float at(int age) const {
		int index = (m_head - age) % size();
		return m_samples[size_t(index < 0 ? index + size() : index)];
	}

	void write(float value) { m_samples[size_t(m_head)] = value; }

	void advance() {
		if (++m_head == size())
			m_head = 0;
	}

	// Numbers too small for a normal float only cost time
	static float flush(float value) { return std::fabs(value) < 1.175494351e-38f ? 0.f : value; }

private:
	std::vector<float> m_samples = std::vector<float>(4);
	int m_head = 0;
};
