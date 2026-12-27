/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

#include "../VASTEngineHeader.h"
#include "../VASTPluginConstants.h"

// A second order section in direct form, designed by the bilinear transform
class CVASTBiQuad
{
public:
	enum { LOWPASS, HIGHPASS, BANDPASS, NOTCH, PEAK, LOWSHELF, HIGHSHELF };
	void calcBiquad(MYUINT type, double frequency, double sampleRate, double q, double peakGain_dB);
	void copySettingsFrom(const CVASTBiQuad* source);

	void flushDelays() { m_x1 = m_x2 = m_y1 = m_y2 = 0.0; }

	float doBiQuad(double input) {
		double output = m_b0 * input + m_b1 * m_x1 + m_b2 * m_x2 - m_a1 * m_y1 - m_a2 * m_y2;
		if (! (std::fabs(output) >= 1.0e-8)) // also if it is not a number
			output = 0.0;
		output = juce::jlimit(-2.0, 2.0, output);
		m_x2 = m_x1;
		m_x1 = input;
		m_y2 = m_y1;
		m_y1 = output;
		return float(output);
	}

private:
	double m_b0 = 0.0, m_b1 = 0.0, m_b2 = 0.0, m_a1 = 0.0, m_a2 = 0.0;
	double m_x1 = 0.0, m_x2 = 0.0, m_y1 = 0.0, m_y2 = 0.0;
};
