/*
    Vaporizer2's editor as ui.wasm.

    The processor is the original's own, never playing: the editor reads and edits it directly. What was edited beside parameters goes
    to the module, and what the module plays comes back (sync.h).
*/

#include <emscripten.h>

#include <JuceHeader.h>

#include "FactoryPresets.h"
#include "Tables.h"
#include "VASTScopeDisplay/VASTOscilloscopeOGL2D.h"
#include "WebFonts.h"
#include "sync.h"

#include <wclap_juce/editor.h>
#include <wclap_juce/editor_bridge.h>

EM_JS (void, wclap_js_send, (const void* data, int size), {
    const host = Module["webclapHost"];
    if (host && host.send) host.send (HEAPU8.slice (data, data + size));
});

namespace
{
using ProcessorBridge = juce::webclap::ProcessorBridge;

void sendToHost (const void* data, size_t size) { wclap_js_send (data, (int) size); }

struct App final : private juce::MidiKeyboardState::Listener
{
    App()
    {
        const auto presets = files.getRoot().getChildFile ("Presets/Factory");
        presets.createDirectory();
        VASTFactoryPresets::forEach ([&] (const juce::String& name) { presets.getChildFile (name).replaceWithText (VASTFactoryPresets::load (name)); });
        vaporizer2_tables::writeAll (files.getRoot());

        processor = std::make_unique<VASTAudioProcessor>();
        processor->setRateAndBufferSizeDetails (44100.0, 128);
        processor->prepareToPlay (44100.0, 128);
        files.setShipped(); // with the settings file the processor has just written

        edits = std::make_unique<vaporizer2_sync::Edits> (*processor);
        assumeSent();

        bridge = std::make_unique<ProcessorBridge> (*processor, sendToHost);
        processor->m_midiKeyboardState.addListener (this);
        bridge->forwardKeyboard (playedHere);
        bridge->sendStateChange = [] { return true; }; // edits and patches have frames of their own
        bridge->onRemoteState = [this] { assumeSent(); };
        bridge->onPluginFrame = [this] (uint8_t type, const uint8_t* payload, size_t size) { receiveFrame (type, payload, size); };

        editor.reset (processor->createEditorIfNeeded());
    }

    void receive (const void* data, size_t size)
    {
        // A parameter's new value also changes the envelopes: here as in the module, so that isn't an edit
        const auto isParameter = size > 0 && *static_cast<const uint8_t*> (data) == juce::webclap::protocol::param;
        if (isParameter)
            sendEdits (true);
        bridge->receive (data, size);
        if (isParameter)
            edits->assumeSequencersSent();
    }

    void tick (double timeMs)
    {
        edits->takeOver();

        if (processor->m_loadedPresetIndexCount != patches)
        {
            juce::MemoryBlock state;
            processor->getStateInformation (state);
            bridge->sendPluginFrame (vaporizer2_sync::kPatch, state.getData(), state.getSize());
            assumeSent();
        }
        else if (timeMs - lastEdits > 60.0)
        {
            lastEdits = timeMs;
            sendEdits (++editRounds % 3 == 0);
        }
        bridge->flush();

        if (processor->m_iNowLearningMidiParameter != learning)
        {
            learning = processor->m_iNowLearningMidiParameter;
            juce::MemoryOutputStream stream;
            stream.writeInt (learning);
            stream << processor->m_iNowLearningMidiParameterVariableName;
            bridge->sendPluginFrame (vaporizer2_sync::kLearn, stream.getData(), stream.getDataSize());
        }

        if (hasUserFiles && timeMs - lastFiles > 250.0)
        {
            lastFiles = timeMs;
            files.sendChanges ([this] (const std::vector<uint8_t>& payload) { bridge->sendPluginFrame (vaporizer2_sync::kFile, payload.data(), payload.size()); }, 4 << 20);
        }
    }

    void showEditor()
    {
        editor->addToDesktop (0);
        editor->setVisible (true);
        editor->grabKeyboardFocus();
    }

    std::unique_ptr<VASTAudioProcessor> processor;
    std::unique_ptr<ProcessorBridge> bridge;
    std::unique_ptr<juce::AudioProcessorEditor> editor;
    int lastWidth = 0, lastHeight = 0;

private:
    // Keys played in the editor go to the module, those the module plays are only shown
    void handleNoteOn (juce::MidiKeyboardState*, int channel, int note, float velocity) override
    {
        if (channel != shownChannel)
            playedHere.noteOn (channel, note, velocity);
    }

    void handleNoteOff (juce::MidiKeyboardState*, int channel, int note, float velocity) override
    {
        if (channel != shownChannel)
            playedHere.noteOff (channel, note, velocity);
    }

    void assumeSent()
    {
        edits->assumeSent();
        settings = processor->getSoundSettings();
        patches = processor->m_loadedPresetIndexCount;
    }

    void sendEdits (bool withTables)
    {
        if (const auto changes = edits->takeChanges (withTables); changes.getNumChildren() > 0)
            sendTree (vaporizer2_sync::kEdits, changes);

        if (auto now = processor->getSoundSettings(); ! now.isEquivalentTo (settings))
        {
            settings = now;
            sendTree (vaporizer2_sync::kSettings, now);
        }
    }

    void sendTree (uint8_t type, const juce::ValueTree& tree)
    {
        const auto block = vaporizer2_sync::toBlock (tree);
        bridge->sendPluginFrame (type, block.getData(), block.getSize());
    }

    void receiveFrame (uint8_t type, const uint8_t* payload, size_t size)
    {
        switch (type)
        {
            case vaporizer2_sync::kDisplay:
                if (size == sizeof (vaporizer2_sync::Display))
                {
                    std::memcpy (&display, payload, sizeof (display));
                    show();
                }
                break;
            case vaporizer2_sync::kSettings:
                processor->setSoundSettings (juce::ValueTree::readFromData (payload, size));
                settings = processor->getSoundSettings();
                learning = -1;
                processor->midiLearnParameter (-1, {});
                processor->requestUIUpdate();
                if (hasUserFiles)
                    processor->writeSettingsToFileAsync();
                break;
            case vaporizer2_sync::kFile:
                files.receive (payload, size);
                filesArrived = true;
                break;
            case vaporizer2_sync::kFilesDone: userFilesArrived(); break;
            default: break;
        }
    }

    void show()
    {
        auto& keys = processor->m_midiKeyboardState;
        if (display.sampleRate >= 8000.0f && display.sampleRate <= 768000.0f && display.sampleRate != (float) processor->getSampleRate())
        {
            processor->setRateAndBufferSizeDetails (display.sampleRate, 128);
            processor->prepareToPlay (display.sampleRate, 128);
        }
        display.write (*processor);
        for (int note = 0; note < 128; ++note)
            if (const auto on = (display.keys[note / 32] >> (note % 32) & 1u) != 0; on != keys.isNoteOn (shownChannel, note))
                on ? keys.noteOn (shownChannel, note, 1.0f) : keys.noteOff (shownChannel, note, 0.0f);
        std::copy (std::begin (display.scope), std::end (display.scope), VASTOscilloscopeOGL2D::getSamples().begin());

        // A block with this peak and this loudness
        juce::AudioBuffer<float> block (2, 64);
        for (int channel = 0; channel < 2; ++channel)
        {
            const auto peak = display.peak[channel], rms = display.rms[channel];
            const auto rest = std::sqrt (juce::jmax (0.0f, (64.0f * rms * rms - peak * peak) / 63.0f));
            juce::FloatVectorOperations::fill (block.getWritePointer (channel), juce::jmin (rest, peak), 64);
            block.setSample (channel, 0, peak);
        }
        processor->getMeterSource()->measureBlock (block, juce::Time::currentTimeMillis());

        if (display.error != shownError)
        {
            shownError = display.error;
            if (shownError != VASTAudioProcessor::noError)
                processor->setErrorState ((VASTAudioProcessor::vastErrorState) shownError);
        }
        if (display.controller != shownController || display.controllerValue != shownControllerValue)
        {
            shownController = display.controller;
            shownControllerValue = display.controllerValue;
            if (juce::isPositiveAndBelow (shownController, 128))
                processor->registerComponentValueUpdate (shownController, shownControllerValue);
        }
    }

    /** The user's settings, presets and tables are here: the editor has read the folder before. */
    void userFilesArrived()
    {
        if (std::exchange (hasUserFiles, true) || ! filesArrived)
            return;

        sendEdits (true);
        processor->editorBeingDeleted (editor.get());
        editor.reset();
        processor->readSettingsFromFile();
        processor->m_presetData.reloadPresetArray();
        settings = processor->getSoundSettings();
        editor.reset (processor->createEditorIfNeeded());
        showEditor();
    }

    static constexpr int shownChannel = 16; // the editor plays on 2
    juce::MidiKeyboardState playedHere;
    wclap_juce::FileSync files { vaporizer2_sync::getUserFolder() };
    std::unique_ptr<vaporizer2_sync::Edits> edits;
    vaporizer2_sync::Display display {};
    juce::ValueTree settings;
    double lastFiles = 0.0, lastEdits = 0.0;
    int patches = 0, learning = -1, editRounds = 0, shownError = 0, shownController = -1;
    float shownControllerValue = 0.0f;
    bool hasUserFiles = false, filesArrived = false;
};

std::unique_ptr<juce::ScopedJuceInitialiser_GUI> juceInitialiser;
App* app = nullptr;
} // namespace

extern "C"
{
EMSCRIPTEN_KEEPALIVE void wclap_ui_set_screen (int width, int height)
{
    juce::webclap::setScreenSize (width, height);
}

EMSCRIPTEN_KEEPALIVE int wclap_ui_init (double pixelRatio)
{
    if (app != nullptr)
        return 1;

    juce::webclap::registerFont (WebFonts::DejaVuSans_ttf, (size_t) WebFonts::DejaVuSans_ttfSize, true);
    juce::webclap::registerFont (WebFonts::DejaVuSansBold_ttf, (size_t) WebFonts::DejaVuSansBold_ttfSize);
    juce::webclap::setDesktop (16, 16, pixelRatio);
    juceInitialiser = std::make_unique<juce::ScopedJuceInitialiser_GUI>();

    app = new App();
    if (app->editor == nullptr)
        return 0;

    app->lastWidth = app->editor->getWidth();
    app->lastHeight = app->editor->getHeight();
    juce::webclap::setDesktop (app->lastWidth, app->lastHeight, pixelRatio);

    app->showEditor();

    app->bridge->sendResize (app->lastWidth, app->lastHeight);
    app->bridge->sendHello();
    return 1;
}

/** Returns the number of dirty rectangles to copy to the canvas. */
EMSCRIPTEN_KEEPALIVE int wclap_ui_frame (double timeMs)
{
    if (app == nullptr)
        return 0;

    const auto changed = juce::webclap::tick (timeMs);
    app->tick (timeMs);

    if (app->editor->getWidth() != app->lastWidth || app->editor->getHeight() != app->lastHeight)
    {
        app->lastWidth = app->editor->getWidth();
        app->lastHeight = app->editor->getHeight();
        app->bridge->sendResize (app->lastWidth, app->lastHeight);
    }

    return changed ? (int) juce::webclap::getDirtyRects().size() : 0;
}

EMSCRIPTEN_KEEPALIVE void wclap_ui_set_desktop (int width, int height, double pixelRatio)
{
    juce::webclap::setDesktop (width, height, pixelRatio);
}

EMSCRIPTEN_KEEPALIVE const uint8_t* wclap_ui_framebuffer() { return juce::webclap::getFramebuffer(); }
EMSCRIPTEN_KEEPALIVE int wclap_ui_framebuffer_width()      { return juce::webclap::getFramebufferWidth(); }
EMSCRIPTEN_KEEPALIVE int wclap_ui_framebuffer_height()     { return juce::webclap::getFramebufferHeight(); }

/** x, y, width, height per rectangle, physical pixels. */
EMSCRIPTEN_KEEPALIVE const int* wclap_ui_dirty_rects()
{
    return reinterpret_cast<const int*> (juce::webclap::getDirtyRects().data());
}

EMSCRIPTEN_KEEPALIVE void wclap_ui_mouse (int type, float x, float y, int buttons, int modifiers)
{
    juce::webclap::mouse ((juce::webclap::MouseEventType) type, x, y, buttons, modifiers);
}

EMSCRIPTEN_KEEPALIVE int wclap_ui_wheel (float x, float y, float deltaX, float deltaY, int isSmooth, int modifiers)
{
    return juce::webclap::wheel (x, y, deltaX, deltaY, isSmooth != 0, modifiers) ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE int wclap_ui_key (int isDown, int keyCode, int textCharacter, int modifiers)
{
    return juce::webclap::key (isDown != 0, keyCode, (juce::juce_wchar) textCharacter, modifiers) ? 1 : 0;
}

EMSCRIPTEN_KEEPALIVE void wclap_ui_focus (int hasFocus) { juce::webclap::focus (hasFocus != 0); }

EMSCRIPTEN_KEEPALIVE void wclap_ui_clipboard (const char* utf8)
{
    juce::webclap::setClipboardText (juce::String::fromUTF8 (utf8));
}

/** A protocol frame from the DSP side (relayed by the host). */
EMSCRIPTEN_KEEPALIVE void wclap_ui_receive (const uint8_t* data, int size)
{
    if (app != nullptr)
        app->receive (data, (size_t) size);
}

/** Parameter list as JSON, for test hosts that have no DSP module to ask. Not part of the protocol. */
EMSCRIPTEN_KEEPALIVE const char* wclap_ui_describe()
{
    static std::string json;

    if (app == nullptr)
        return "[]";

    juce::Array<juce::var> list;

    for (auto* parameter : app->processor->getParameters())
    {
        auto* object = new juce::DynamicObject();
        object->setProperty ("id", (juce::int64) juce::webclap::ProcessorBridge::clapIdFor (*parameter));
        object->setProperty ("name", parameter->getName (64));
        object->setProperty ("value", parameter->getValue());
        object->setProperty ("text", parameter->getCurrentValueAsText());
        list.add (juce::var (object));
    }

    json = juce::JSON::toString (juce::var (list), true).toStdString();
    return json.c_str();
}

/** Display text for a normalised value, for the same test hosts. */
EMSCRIPTEN_KEEPALIVE const char* wclap_ui_value_text (uint32_t clapId, double value)
{
    static std::string text;

    if (app == nullptr)
        return "";

    if (auto* parameter = app->bridge->findParameter (clapId))
        text = parameter->getText ((float) value, 32).toStdString();
    else
        text.clear();

    return text.c_str();
}
}
