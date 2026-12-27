/*
VAST Dynamics
*/
#ifndef VASTOSCILLOSCOPEOGL2D_H_INCLUDED
#define VASTOSCILLOSCOPEOGL2D_H_INCLUDED

#include "../../Engine/VASTEngineHeader.h"
#include "../../Engine/VASTSingleNote.h"

#define OGL2D_VISUAL_SIZE 512

/** The last quarter of a second of the output as a line. The original draws it with OpenGL; for one line JUCE's own graphics do, and the
    audio comes from the other half of the plugin (wclap/sync.h). */

class VASTAudioProcessorEditor; //forward declaration
class VASTOscilloscopeOGL2D : public Component, private Timer
{
public:
	explicit VASTOscilloscopeOGL2D(VASTAudioProcessorEditor *editor);

	void lookAndFeelChanged() override;
	void paint(Graphics& g) override;

	static std::array<float, OGL2D_VISUAL_SIZE>& getSamples(); //what is drawn

private:
	void timerCallback() override;

	VASTAudioProcessorEditor* myEditor = nullptr;
	std::array<float, OGL2D_VISUAL_SIZE> m_drawn{};

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VASTOscilloscopeOGL2D)
};
#endif
