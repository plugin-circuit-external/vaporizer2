/*
    Vaporizer2 as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. VAST_HEADLESS leaves out the editor, which
    is ui.wasm (editor.cpp).
*/

#include <JuceHeader.h>

#include "sync.h"

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

#include <atomic>
#include <cmath>

namespace
{
/** The original's processor with a guard on its output: what isn't a finite number becomes 0 and the rest stays within 100 (+40 dBFS),
    below that nothing changes. After a number that isn't one the engine is cleared. plugin.cpp creates this one, see CMakeLists.txt. */
struct GuardedPlugin final : VASTAudioProcessor
{
    using VASTAudioProcessor::processBlock;

    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override
    {
        for (const auto event : midi)
        {
            const auto status = event.data[0] & 0xf0;
            if (event.numBytes < 3)
                continue;
            if (status == 0xb0 && (event.data[1] == 120 || event.data[1] == 123))
                clearKeys();
            else if (status == 0x90 || status == 0x80)
            {
                const auto note = event.data[1] & 0x7f;
                const auto bit = 1u << (note % 32);
                status == 0x90 && event.data[2] > 0 ? keys[note / 32].fetch_or (bit) : keys[note / 32].fetch_and (~bit);
            }
        }

        VASTAudioProcessor::processBlock (buffer, midi);

        constexpr auto limit = 99.99999f; // +40 dB. Bridges take 100 and more for a fault and set it to 0
        auto broken = false;
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto* samples = buffer.getWritePointer (channel);
            for (int i = 0; i < buffer.getNumSamples(); ++i)
            {
                if (std::abs (samples[i]) <= limit)
                    continue;
                broken = broken || ! (std::abs (samples[i]) < 1.0e6f); // so loud only on the way to infinity
                samples[i] = std::isfinite (samples[i]) ? std::copysign (limit, samples[i]) : 0.0f;
            }
        }
        if (broken)
            reset();

        for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
        {
            const auto rms = buffer.getRMSLevel (channel, 0, buffer.getNumSamples());
            peak[channel].store (juce::jmax (peak[channel].load(), buffer.getMagnitude (channel, 0, buffer.getNumSamples())));
            loudness[channel].store (juce::jmax (loudness[channel].load(), rms));
        }
    }

    void reset() override
    {
        VASTAudioProcessor::reset();
        clearKeys();
    }

    void clearKeys()
    {
        for (auto& word : keys)
            word.store (0);
    }

    // for the editor's keyboard and meter: the keys held, and the most since it last asked
    std::atomic<uint32_t> keys[4] {};
    std::atomic<float> peak[2] {}, loudness[2] {};
};

struct Page final : wclap_juce::PageExtension
{
    void opened() override
    {
        sentDisplay.reset();
        sentSettings = {};
        files.forget();
        sendingFiles = true;
    }

    void receive (juce::AudioProcessor& p, uint8_t type, const void* payload, size_t size) override
    {
        auto& processor = static_cast<GuardedPlugin&> (p);

        switch (type)
        {
            case vaporizer2_sync::kFile:
                newPresets = files.receive (payload, size).endsWithIgnoreCase (".vvp") || newPresets;
                return;
            case vaporizer2_sync::kLearn:
                if (int32_t parameter; size >= sizeof (parameter))
                {
                    std::memcpy (&parameter, payload, sizeof (parameter));
                    processor.midiLearnParameter (parameter == 9999 || juce::isPositiveAndBelow (parameter, processor.getParameters().size()) ? parameter : -1,
                                                  juce::String::fromUTF8 (static_cast<const char*> (payload) + sizeof (parameter), (int) (size - sizeof (parameter))));
                }
                return;
            case vaporizer2_sync::kEdits:
                vaporizer2_sync::applyEdits (processor, juce::ValueTree::readFromData (payload, size));
                break;
            case vaporizer2_sync::kSettings:
                processor.setSoundSettings (juce::ValueTree::readFromData (payload, size));
                sentSettings = processor.getSoundSettings();
                break;
            case vaporizer2_sync::kPatch:
                processor.setStateInformation (payload, (int) size);
                sentSettings = processor.getSoundSettings();
                break;
            default:
                return;
        }
        pageEditedState = true;
    }

    void update (juce::AudioProcessor& p, const Sender& send) override
    {
        auto& processor = static_cast<GuardedPlugin&> (p);

        if (std::exchange (newPresets, false))
            processor.m_presetData.reloadPresetArray();

        // MIDI learn and a loaded state change them here
        if (auto settings = processor.getSoundSettings(); ! settings.isEquivalentTo (sentSettings))
        {
            sentSettings = settings;
            const auto block = vaporizer2_sync::toBlock (settings);
            send (vaporizer2_sync::kSettings, block.getData(), block.getSize());
        }

        display.read (processor);
        for (int i = 0; i < 4; ++i)
            display.keys[i] = processor.keys[i].load();
        for (int channel = 0; channel < 2; ++channel)
        {
            display.peak[channel] = processor.peak[channel].exchange (0.0f);
            display.rms[channel] = processor.loudness[channel].exchange (0.0f);
        }
        if (const auto length = juce::jmin (OGL2D_RING_BUFFER_SIZE, (int) (processor.getSampleRate() * 0.25)); length > vaporizer2_sync::Display::numScope)
        {
            samples.setSize (1, length, false, false, true);
            processor.m_pVASTXperience.oscilloscopeRingBuffer->readSamples (samples, length);
            for (int i = 0; i < vaporizer2_sync::Display::numScope; ++i)
                display.scope[i] = samples.getSample (0, (int) ((juce::int64) i * length / vaporizer2_sync::Display::numScope));
        }
        if (sentDisplay == nullptr || std::memcmp (sentDisplay.get(), &display, sizeof (display)) != 0)
        {
            sentDisplay = std::make_unique<vaporizer2_sync::Display> (display);
            send (vaporizer2_sync::kDisplay, &display, sizeof (display));
        }

        if (sendingFiles && files.sendChanges ([&] (const std::vector<uint8_t>& payload) { send (vaporizer2_sync::kFile, payload.data(), payload.size()); }, 1 << 20))
        {
            sendingFiles = false;
            send (vaporizer2_sync::kFilesDone, nullptr, 0);
        }
    }

    void runMainThread (juce::AudioProcessor& processor) override { static_cast<VASTAudioProcessor&> (processor).runMainThread(); }

    bool needsMainThread (juce::AudioProcessor& processor) const noexcept override
    {
        return static_cast<VASTAudioProcessor&> (processor).needsMainThread();
    }

private:
    vaporizer2_sync::Display display {};
    std::unique_ptr<vaporizer2_sync::Display> sentDisplay;
    juce::AudioBuffer<float> samples;
    juce::ValueTree sentSettings;
    bool sendingFiles = false, newPresets = false;
    wclap_juce::FileSync files { vaporizer2_sync::getUserFolder() };
};
} // namespace

juce::AudioProcessor* createGuardedPlugin() { return new GuardedPlugin(); }

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<Page>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_INSTRUMENT, CLAP_PLUGIN_FEATURE_SYNTHESIZER, CLAP_PLUGIN_FEATURE_STEREO, nullptr };

    static const PluginInfo info {
        "com.vastdynamics.VAST2",
        JucePlugin_Name,
        JucePlugin_Manufacturer,
        "https://github.com/VASTDynamics/Vaporizer2",
        JucePlugin_VersionString,
        "Wavetable synthesizer with four oscillator banks, sampler, filters, modulation matrix, sequencers and three effect busses",
        features,
        "/ui/index.html",
        1420,
        820
    };

    return info;
}
