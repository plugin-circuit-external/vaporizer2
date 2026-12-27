/*
    What the editor (ui.wasm) and the engine (module.wasm) exchange beside parameters and whole states. Both sides hold a complete
    VASTAudioProcessor. The editor's never plays: it is what the editor edits and reads.

        edits      UI -> module   what changed in the patch beside parameters, a ValueTree: see Edits
        patch      UI -> module   the state after a patch was loaded
        learn      UI -> module   int32: the parameter for the next MIDI controller, -1 for none
        settings   both           a ValueTree with the settings that change the sound: VASTAudioProcessor::getSoundSettings()
        display    module -> UI   what plays, see Display: only when it has changed
        file       both           a file of the user's folder (settings, presets, wavetables, samples), see wclap_juce/file_sync.h
        filesDone  module -> UI   all of the user's files were sent
*/

#pragma once

#include <JuceHeader.h>

#include "VASTAudioProcessor.h"

#include <wclap_juce/file_sync.h>
#include <wclap_juce/protocol.h>

#include <cstring>

namespace vaporizer2_sync
{
enum Frame : uint8_t
{
    kEdits = juce::webclap::protocol::firstPluginType,
    kPatch,
    kLearn,
    kSettings,
    kDisplay,
    kFile,
    kFilesDone
};

inline juce::File getUserFolder() { return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Vaporizer2"); }

inline juce::MemoryBlock toBlock (const juce::ValueTree& tree)
{
    juce::MemoryOutputStream stream;
    tree.writeToStream (stream);
    return stream.getMemoryBlock();
}

//======================================================================================================================
/** The page's side: finds out what the module doesn't have yet. */
class Edits
{
public:
    explicit Edits (VASTAudioProcessor& p) : processor (p) { assumeSent(); }

    /** The editor writes into copies that the engine takes over at the start of a block: here there are none. */
    void takeOver()
    {
        processor.m_pVASTXperience.beginSoftFade();
        processor.m_pVASTXperience.applyEdits();
    }

    /** The module has what is here now. */
    void assumeSent()
    {
        takeOver();
        sequencers = getSequencers();
        info = getInfo();
        for (int bank = 0; bank < 4; ++bank)
            tables[bank] = describeTable (bank);
        sample = processor.m_pVASTXperience.m_Poly.getSamplerSound();
    }

    /** The same for what a parameter also changes. */
    void assumeSequencersSent()
    {
        takeOver();
        sequencers = getSequencers();
    }

    /** What changed since the last call: a tree without children if nothing did. Wavetables are large: only withTables. */
    juce::ValueTree takeChanges (bool withTables)
    {
        takeOver();
        juce::ValueTree edits ("edits");

        const auto now = getSequencers();
        for (const auto part : now)
            if (! part.isEquivalentTo (sequencers.getChildWithName (part.getType())))
                edits.appendChild (part.createCopy(), nullptr);
        sequencers = now;

        if (const auto text = getInfo(); ! text.isEquivalentTo (info))
        {
            info = text;
            edits.appendChild (text.createCopy(), nullptr);
        }

        if (! withTables)
            return edits;

        for (int bank = 0; bank < 4; ++bank)
        {
            const auto table = describeTable (bank);
            if (table == tables[bank])
                continue;
            tables[bank] = table;
            juce::ValueTree tree ("oscBank" + juce::String (bank));
            table.wavetable->getValueTreeState (&tree, nullptr);
            edits.appendChild (tree, nullptr);
        }

        if (auto* sound = processor.m_pVASTXperience.m_Poly.getSamplerSound(); sound != sample) // every change makes a new one
        {
            sample = sound;
            juce::ValueTree tree ("sampleData");
            if (sound != nullptr)
                static_cast<VASTSamplerSound*> (sound)->getValueTreeState (&tree, nullptr);
            edits.appendChild (tree, nullptr);
        }
        return edits;
    }

private:
    struct Table
    {
        std::shared_ptr<CVASTWaveTable> wavetable;
        int changes = 0;
        juce::String name;
        bool operator== (const Table& other) const { return wavetable == other.wavetable && changes == other.changes && name == other.name; }
    };

    Table describeTable (int bank) const
    {
        const auto wavetable = processor.m_pVASTXperience.m_Poly.m_OscBank[bank].getNewestWavetable();
        return { wavetable, (int) wavetable->getChangeCounter(), wavetable->getWaveTableName() };
    }

    juce::ValueTree getSequencers() const
    {
        juce::ValueTree tree ("tree");
        processor.addChunkTreeState (&tree, false);
        return tree.getChild (0);
    }

    juce::ValueTree getInfo() const
    {
        const auto& patch = processor.m_presetData.getCurPatchData();
        juce::ValueTree tree ("info");
        tree.setProperty ("oldSkew", processor.m_pVASTXperience.m_Set.m_bBeforeV22CompatibilityMode, nullptr);
        tree.setProperty ("name", patch.presetname, nullptr);
        tree.setProperty ("category", patch.category, nullptr);
        tree.setProperty ("tags", patch.freetag, nullptr);
        tree.setProperty ("mpe", patch.mpepreset, nullptr);
        tree.setProperty ("bendRange", patch.mpebendrange, nullptr);
        tree.setProperty ("author", patch.authorname, nullptr);
        tree.setProperty ("comments", patch.comments, nullptr);
        tree.setProperty ("text1", patch.customModulator1Text, nullptr);
        tree.setProperty ("text2", patch.customModulator2Text, nullptr);
        tree.setProperty ("text3", patch.customModulator3Text, nullptr);
        tree.setProperty ("text4", patch.customModulator4Text, nullptr);
        return tree;
    }

    VASTAudioProcessor& processor;
    juce::ValueTree sequencers, info;
    Table tables[4];
    const void* sample = nullptr;
};

/** The module's side, main thread. */
inline void applyEdits (VASTAudioProcessor& processor, const juce::ValueTree& edits)
{
    auto& engine = processor.m_pVASTXperience;
    auto& set = engine.m_Set;

    for (auto part : edits)
    {
        const auto name = part.getType().toString();
        const auto index = juce::jmax (0, name.getTrailingIntValue());

        if (name.startsWith ("oscBank") && index < 4)
        {
            auto table = std::make_shared<CVASTWaveTable> (set);
            if (table->setValueTreeState (&part, processor.getWTmode()))
                engine.m_Poly.m_OscBank[index].setWavetableSoftFade (table);
            continue;
        }

        if (name == "sampleData")
        {
            std::unique_ptr<VASTSamplerSound> sound (part.getNumProperties() > 0 ? VASTSamplerSound::getSoundFromTree (&part) : nullptr);
            const VASTEngineScope scope (processor);
            if (sound != nullptr)
                engine.m_Poly.getSynthSound()->addSamplerSoundChanged (sound.release());
            else
                engine.m_Poly.clearSamplerSoundChanged();
            engine.m_Poly.softFadeExchangeSample();
            continue;
        }

        if (name == "info")
        {
            auto patch = processor.m_presetData.getCurPatchData();
            patch.presetname = part["name"].toString();
            patch.category = part["category"].toString();
            patch.freetag = part["tags"].toString();
            patch.mpepreset = part["mpe"];
            patch.mpebendrange = part["bendRange"];
            patch.authorname = part["author"].toString();
            patch.comments = part["comments"].toString();
            patch.customModulator1Text = part["text1"].toString();
            patch.customModulator2Text = part["text2"].toString();
            patch.customModulator3Text = part["text3"].toString();
            patch.customModulator4Text = part["text4"].toString();
            const VASTEngineScope scope (processor);
            set.m_bBeforeV22CompatibilityMode = part["oldSkew"];
            processor.m_presetData.exchangeCurPatchData (patch);
            continue;
        }

        const VASTEngineScope scope (processor);
        if (name.startsWith ("msegData") && index < 5)
        {
            set.m_MSEGData_changed[index].setValueTreeState (&part, true, &set);
            set.m_MSEGData[index].setValueTreeState (&part, true, &set);
        }
        else if (name.startsWith ("stepSeqData") && index < 3)
        {
            set.m_StepSeqData_changed[index].setValueTreeState (&part, false, &set);
            set.m_StepSeqData[index].setValueTreeState (&part, false, &set);
        }
        else if (name == "arpData0")
        {
            set.m_ARPData_changed.setValueTreeState (&part);
            set.m_ARPData.setValueTreeState (&part);
        }
        else if (name.startsWith ("fxBusData") && index >= 1 && index <= 3)
        {
            CVASTFXBus* const busses[] = { &engine.m_fxBus1, &engine.m_fxBus2, &engine.m_fxBus3 };
            busses[index - 1]->setValueTreeState (&part);
        }
    }
}

//======================================================================================================================
/** What the editor shows of the engine at work. */
struct Display
{
    static constexpr int numScope = 512;

    struct Envelope
    {
        int32_t segment, samples, length, playing;
    };

    float sampleRate, bpm;
    int32_t voices, oscillators, newestVoice, error;
    uint32_t playing;
    float pitchWheel, modWheel;
    int32_t arpStep, controller;
    float controllerValue;
    float tablePosition[4][C_MAX_POLY], phase[4][C_MAX_POLY], lfo[5][C_MAX_POLY], globalLfo[5];
    float grains[C_MAX_SAMPLER_VIEWPORT_MARKERS];
    float sources[M_MODMATRIX_MAX_SLOTS][C_MAX_POLY];
    Envelope envelopes[8][C_MAX_POLY]; // 5 MSEGs, 3 step sequencers
    float scope[numScope];

    // since the last frame: not part of what decides whether it has changed
    float peak[2], rms[2];
    uint32_t keys[4]; // held

    static VASTMSEGData& getEnvelope (VASTAudioProcessor& p, int i)
    {
        auto& set = p.m_pVASTXperience.m_Set;
        return i < 5 ? set.m_MSEGData[i] : set.m_StepSeqData[i - 5];
    }

    static VASTMSEGData& getEditedEnvelope (VASTAudioProcessor& p, int i)
    {
        auto& set = p.m_pVASTXperience.m_Set;
        return i < 5 ? set.m_MSEGData_changed[i] : set.m_StepSeqData_changed[i - 5];
    }

    static int getSource (VASTAudioProcessor& p, int slot)
    {
        return juce::jlimit (0, M_MODMATRIX_MAX_SOURCES - 1, (int) *p.m_pVASTXperience.m_Set.modMatrixValueLookupTable[slot].source);
    }

    void read (VASTAudioProcessor& p)
    {
        auto& engine = p.m_pVASTXperience;
        auto& poly = engine.m_Poly;
        auto& synth = *poly.getSynthesizer();

        sampleRate = (float) p.getSampleRate();
        bpm = (float) engine.m_Set.m_dPpqBpm;
        voices = poly.numNotesPlaying();
        oscillators = poly.numOscsPlaying();
        newestVoice = poly.getLastNotePlayed();
        error = (int32_t) p.getErrorState();
        playing = 0;
        pitchWheel = (float) synth.lastPitchWheelUIValue.load();
        modWheel = synth.m_fModWheel_smoothed[0].getTargetValue();
        arpStep = engine.m_Set.m_ARPData.m_dispActiveStep.load();
        controller = p.m_shallComponentUpdateController.load();
        controllerValue = p.m_shallComponentUpdateValue.load();

        for (int voice = 0; voice < C_MAX_POLY; ++voice)
        {
            if (poly.isVoicePlaying (voice))
                playing |= 1u << voice;
            for (int bank = 0; bank < 4; ++bank)
            {
                tablePosition[bank][voice] = poly.m_currentWTPosFloatPercentage[bank][voice].load();
                phase[bank][voice] = poly.m_safePhaseFloat[bank][voice].load();
            }
            for (int i = 0; i < 5; ++i)
                lfo[i][voice] = poly.m_fLastLFOOscValue[i][voice].load();
            for (int slot = 0; slot < M_MODMATRIX_MAX_SLOTS; ++slot)
                sources[slot][voice] = engine.m_Set.lastModMatrixSourceVal[slot][getSource (p, slot)][voice].load();
            for (int i = 0; i < 8; ++i)
            {
                auto& data = getEnvelope (p, i);
                envelopes[i][voice] = { data.getDispActiveSegment (voice), data.getDispSamplesSinceSegmentStart (voice), data.getDispSegmentLengthInSamples (voice), data.dispVoicePlaying (voice) ? 1 : 0 };
            }
        }
        for (int i = 0; i < 5; ++i)
            globalLfo[i] = poly.m_fLastGlobalLFOOscValue[i].load();
        for (int i = 0; i < C_MAX_SAMPLER_VIEWPORT_MARKERS; ++i)
            grains[i] = (float) poly.m_samplerViewportPosMarker[i].load();
    }

    /** Into the editor's processor. */
    void write (VASTAudioProcessor& p) const
    {
        auto& engine = p.m_pVASTXperience;
        auto& poly = engine.m_Poly;
        auto& synth = *poly.getSynthesizer();

        engine.m_Set.m_dPpqBpm = bpm;
        synth.m_numVoicesPlaying.store (voices);
        synth.m_numOscsPlaying.store (oscillators);
        synth.setLastPlayedVoiceNo (juce::jlimit (-1, C_MAX_POLY - 1, (int) newestVoice));
        synth.lastPitchWheelUIValue.store ((int) pitchWheel);
        synth.m_fModWheel_smoothed[0].setCurrentAndTargetValue (modWheel);
        engine.m_Set.m_ARPData.m_dispActiveStep.store (arpStep);

        for (int voice = 0; voice < C_MAX_POLY; ++voice)
        {
            synth.m_voicePlaying[voice].store ((playing >> voice) & 1u);
            for (int bank = 0; bank < 4; ++bank)
            {
                poly.m_currentWTPosFloatPercentage[bank][voice].store (juce::jlimit (0.0f, 1.0f, tablePosition[bank][voice]));
                poly.m_safePhaseFloat[bank][voice].store (juce::jlimit (0.0f, 1.0f, phase[bank][voice]));
            }
            for (int i = 0; i < 5; ++i)
                poly.m_fLastLFOOscValue[i][voice].store (lfo[i][voice]);
            for (int slot = 0; slot < M_MODMATRIX_MAX_SLOTS; ++slot)
                engine.m_Set.lastModMatrixSourceVal[slot][getSource (p, slot)][voice].store (sources[slot][voice]);
            for (int i = 0; i < 8; ++i)
            {
                const auto& e = envelopes[i][voice];
                getEnvelope (p, i).setUIDisplay (e.segment, e.samples, e.length, voice, e.playing != 0);
                getEditedEnvelope (p, i).setUIDisplay (e.segment, e.samples, e.length, voice, e.playing != 0);
            }
        }
        for (int i = 0; i < 5; ++i)
            poly.m_fLastGlobalLFOOscValue[i].store (globalLfo[i]);
        for (int i = 0; i < C_MAX_SAMPLER_VIEWPORT_MARKERS; ++i)
            poly.m_samplerViewportPosMarker[i].store (grains[i]);
    }
};
} // namespace vaporizer2_sync
