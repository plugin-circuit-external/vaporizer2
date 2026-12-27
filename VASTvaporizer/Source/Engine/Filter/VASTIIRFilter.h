/*
A second order section in transposed direct form for JUCE's coefficients: juce::IIRFilter without its lock.
*/

#pragma once

#include "../VASTEngineHeader.h"

class CVASTIIRFilter
{
public:
	void setCoefficients(const juce::IIRCoefficients& coefficients) {
		std::copy(std::begin(coefficients.coefficients), std::end(coefficients.coefficients), m_c);
	}

	void reset() { m_v1 = m_v2 = 0.f; }

	float process(float input) {
		float output = m_c[0] * input + m_v1;
		if (! std::isfinite(output)) {
			output = 0.f;
			reset();
			return output;
		}
		m_v1 = m_c[1] * input - m_c[3] * output + m_v2;
		m_v2 = m_c[2] * input - m_c[4] * output;
		return output;
	}

	// After each block: the memory of a filter without input doesn't become a very small number
	void snapToZero() {
		if (std::fabs(m_v1) < 1.0e-8f) m_v1 = 0.f;
		if (std::fabs(m_v2) < 1.0e-8f) m_v2 = 0.f;
	}

private:
	float m_c[5] = {};
	float m_v1 = 0.f;
	float m_v2 = 0.f;
};
