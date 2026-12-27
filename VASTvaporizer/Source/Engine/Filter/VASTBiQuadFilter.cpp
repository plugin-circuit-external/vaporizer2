/*
VAST Dynamics Audio Software (TM)
*/

#include "VASTBiQuadFilter.h"

// Each type is a fraction of polynomials in s, n2 s^2 + n1 s + n0 over d2 s^2 + d1 s + d0, with its frequency at s = 1.
// s = (1 - z^-1) / (k (1 + z^-1)) then puts that frequency where the sample rate wants it.
void CVASTBiQuad::calcBiquad(MYUINT type, double frequency, double sampleRate, double q, double peakGain_dB)
{
	double n2 = 0.0, n1 = 0.0, n0 = 0.0;
	double d2 = 1.0, d1 = 1.0 / q, d0 = 1.0;
	const double gain = std::pow(10.f, float(std::fabs(peakGain_dB)) / 20.f);
	const double root2 = std::sqrt(2.0);

	switch (type) {
	case LOWPASS:
		n0 = 1.0;
		break;
	case HIGHPASS:
		n2 = 1.0;
		break;
	case BANDPASS:
		n1 = d1;
		break;
	case NOTCH:
		n2 = n0 = 1.0;
		break;
	case PEAK:
		n2 = n0 = 1.0;
		n1 = gain / q;
		break;
	case LOWSHELF:
		d1 = root2;
		n2 = 1.0;
		n1 = std::sqrt(2.0 * gain);
		n0 = gain;
		break;
	case HIGHSHELF:
		d1 = root2;
		n2 = gain;
		n1 = std::sqrt(2.0 * gain);
		n0 = 1.0;
		break;
	}
	if (type >= PEAK && peakGain_dB < 0.0) { // a cut undoes the boost
		std::swap(n2, d2);
		std::swap(n1, d1);
		std::swap(n0, d0);
	}

	const double k = std::tan(juce::MathConstants<double>::pi * frequency / sampleRate);
	const double scale = 1.0 / (d2 + d1 * k + d0 * k * k);
	m_b0 = (n2 + n1 * k + n0 * k * k) * scale;
	m_b1 = 2.0 * (n0 * k * k - n2) * scale;
	m_b2 = (n2 - n1 * k + n0 * k * k) * scale;
	m_a1 = 2.0 * (d0 * k * k - d2) * scale;
	m_a2 = (d2 - d1 * k + d0 * k * k) * scale;
}

void CVASTBiQuad::copySettingsFrom(const CVASTBiQuad* source)
{
	m_b0 = source->m_b0;
	m_b1 = source->m_b1;
	m_b2 = source->m_b2;
	m_a1 = source->m_a1;
	m_a2 = source->m_a2;
}
