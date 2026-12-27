/*
    The wavetables and samples that come with this port. All are computed here: the original's come from other people's collections.
*/

#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>

namespace vaporizer2_tables
{
juce::StringArray getNames();

/** Waves of 2048 samples one after the other, false if there is no such table. */
bool render (const juce::String& name, int numFrames, juce::AudioBuffer<float>&);

/** The files for the editor's menus, in Tables/Factory and Noises/Factory. */
void writeAll (const juce::File& folder);
} // namespace vaporizer2_tables
