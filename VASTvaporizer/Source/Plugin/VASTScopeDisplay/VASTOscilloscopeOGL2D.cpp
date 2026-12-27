/*
VAST Dynamics
*/

#include "../../Engine/VASTEngineHeader.h"
#include "VASTOscilloscopeOGL2D.h"
#include "../VASTAudioProcessorEditor.h"

VASTOscilloscopeOGL2D::VASTOscilloscopeOGL2D(VASTAudioProcessorEditor *editor) : myEditor(editor) {
	setOpaque(true);
	startTimerHz(30);
}

std::array<float, OGL2D_VISUAL_SIZE>& VASTOscilloscopeOGL2D::getSamples() {
	static std::array<float, OGL2D_VISUAL_SIZE> samples{};
	return samples;
}

void VASTOscilloscopeOGL2D::lookAndFeelChanged() {
	repaint();
}

void VASTOscilloscopeOGL2D::timerCallback() {
	if (isShowing() && m_drawn != getSamples()) {
		m_drawn = getSamples();
		repaint();
	}
}

void VASTOscilloscopeOGL2D::paint(Graphics& g) {
	auto* lookAndFeel = myEditor->getCurrentVASTLookAndFeel();
	g.fillAll(lookAndFeel->findVASTColour(VASTColours::colOscilloscopeBackground));

	const float height = float(getHeight());
	const float step = float(getWidth()) / float(OGL2D_VISUAL_SIZE - 1);
	Path line;
	for (int i = 0; i < OGL2D_VISUAL_SIZE; i++) {
		const float y = (1.f - jlimit(-1.1f, 1.1f, m_drawn[i])) * 0.5f * height;
		if (i == 0) line.startNewSubPath(0.f, y);
		else line.lineTo(i * step, y);
	}
	g.setColour(lookAndFeel->findVASTColour(VASTColours::colOscilloscopeLine).withMultipliedAlpha(0.5f));
	g.strokePath(line, PathStrokeType(1.5f));
}
