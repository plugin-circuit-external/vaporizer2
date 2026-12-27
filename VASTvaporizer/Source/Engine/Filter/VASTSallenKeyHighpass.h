/*
The highpass with a clipper inside its loop: a Sallen-Key filter, with zero delay feedback.

Its input goes through a highpass. Then a gain k and the clipper follow, and from there a highpass and a lowpass in a row
lead back to the input of the gain. All three have one pole, are made of trapezoidal integrators and share one frequency.
*/

#pragma once

#include <cmath>

class CVASTSallenKeyHighpass
{
public:
	void prepare(double sampleRate) {
		m_sampleRate = sampleRate;
		m_cutoff = m_gain = -1.0;
		reset();
	}

	void reset() {
		for (auto& channel : m_channels)
			channel = {};
	}

	// gain: 0 to 2, where 2 is resonance on its own. drive: into the clipper
	void set(double cutoff, double gain, double drive) {
		m_drive = drive;
		if (cutoff == m_cutoff && gain == m_gain)
			return;
		m_cutoff = cutoff;
		m_gain = gain;
		const double g = std::tan(3.14159265358979323846 * cutoff / m_sampleRate);
		m_share = g / (1.0 + g);
		m_rest = 1.0 / (1.0 + g);
		// The loop as a whole passes k (G - G^2) of a value at once; the rest of it comes from the integrators
		m_solve = 1.0 / (1.0 - gain * m_share + gain * m_share * m_share);
	}

	float process(int channel, float input) {
		auto& c = m_channels[channel];
		const double fed = input - lowpass(c.input, input);
		const double remembered = (c.backLowpass - m_share * c.backHighpass) * m_rest;
		const double output = std::tanh(m_drive * m_gain * m_solve * (fed + remembered));
		lowpass(c.backLowpass, output - lowpass(c.backHighpass, output));
		return float(m_gain > 0.0 ? output / m_gain : output);
	}

private:
	struct Channel {
		double input = 0.0;
		double backHighpass = 0.0;
		double backLowpass = 0.0;
	};

	double lowpass(double& integrator, double input) const {
		const double step = (input - integrator) * m_share;
		const double output = integrator + step;
		integrator = output + step;
		return output;
	}

	Channel m_channels[2];
	double m_sampleRate = 44100.0;
	double m_cutoff = -1.0;
	double m_gain = -1.0;
	double m_drive = 1.0;
	double m_share = 0.0;
	double m_rest = 1.0;
	double m_solve = 1.0;
};
