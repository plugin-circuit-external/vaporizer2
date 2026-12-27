/*
    The presets that come with the port: Presets/*.vvp in one zip file, embedded in both halves (CMakeLists.txt). The page writes them
    into the user's folder in memory, where the editor lists them. The module reads them from here, for MIDI program changes.
*/

#pragma once

#include <JuceHeader.h>

namespace VASTFactoryPresets
{
inline juce::ZipFile& getZip()
{
    static juce::ZipFile zip (new juce::MemoryInputStream (BinaryData::FactoryPresets_zip, (size_t) BinaryData::FactoryPresets_zipSize, false), true);
    return zip;
}

/** The contents of one of them, empty if there is none of that name. */
inline juce::String load (const juce::String& name)
{
    auto& zip = getZip();
    if (const auto index = zip.getIndexOfFileName (name); index >= 0)
        if (const std::unique_ptr<juce::InputStream> stream { zip.createStreamForEntry (index) })
            return stream->readEntireStreamAsString();
    return {};
}

/** Calls function (name) for each of them. */
template <typename Function>
void forEach (Function&& function)
{
    auto& zip = getZip();
    for (int i = 0; i < zip.getNumEntries(); ++i)
        function (zip.getEntry (i)->filename);
}
} // namespace VASTFactoryPresets
