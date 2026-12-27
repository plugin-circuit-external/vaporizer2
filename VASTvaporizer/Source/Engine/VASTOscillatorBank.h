/*
VAST Dynamics Audio Software (TM)
*/

#pragma once

#include "VASTEngineHeader.h"
#include "VASTSettings.h"
#include "VASTSettings.h"
#include "Oscillator/VASTWaveTable.h"

class VASTAudioProcessor; //forward declaration
struct sWaveTableFreq; //forward declaration
struct sWaveTablePosition; //forward declaration
struct sWaveTableHeader; //forward declaration
class CVASTOscillatorBank : public Timer {

public:
	CVASTOscillatorBank(CVASTSettings* set, VASTAudioProcessor* processor, int bankno);
	~CVASTOscillatorBank();
	void init();
	void setWavetable(std::shared_ptr<CVASTWaveTable> wavetable);
	
	void setWavetableSoftFade(std::shared_ptr<CVASTWaveTable> wavetable);
	void beginSoftFade();
	bool endSoftFade(); //returns if done

	std::shared_ptr<CVASTWaveTable> getNewSharedWavetable() const;
	const std::shared_ptr<CVASTWaveTable>& getWavetablePointer()  const;

	std::shared_ptr<CVASTWaveTable> getNewSharedSoftFadeWavetable()  const;
	const std::shared_ptr<CVASTWaveTable>& getSoftFadeWavetablePointer()  const;

	std::shared_ptr<CVASTWaveTable> getNewSharedSoftFadeWavetableNext()  const;
	const std::shared_ptr<CVASTWaveTable>& getSoftFadeWavetablePointerNext()  const;

	std::shared_ptr<CVASTWaveTable> getNewestWavetable() const; //what an edit has set, whether it is playing already or not

	void recalcWavetable();

	void prepareForPlay(int expectedSamplesPerBlock); //main thread
	void silence(); //ends the fade from one wavetable to the next, for the audio thread too
	void freeUnusedWavetables(); //main thread

	int getBankno() const;
	
	void setChangedFlagOsc();
	void setChangedFlag();
	bool isChanged() const;
	bool getAndClearSoftChangedFlagStructure();
	bool getAndClearSoftChangedFlagFdv();
	bool getAndClearSoftChangedFlagOsc();
	bool getAndClearSoftChangedFlagOscEditor();
	bool getAndClearSoftChangedFlagPos();
	
	void setSoloMode(bool solo);
	bool getSoloMode() const;

	std::shared_ptr<CVASTWaveTable> getSoftOrCopyWavetable(bool getCopy = false, bool copyAlsoFreqs = false); //returns a reference of an exisiting shared_ptr - not a new one - has to be ensured that SFNext is not used

	//https://stackoverflow.com/questions/11666610/how-to-give-priority-to-privileged-thread-in-mutex-locking
	void addSoftFadeEditor();
	void removeSoftFadeEditor();

	std::atomic<int> m_numEditingSoftFadeNext = 0;
	
	void timerCallback() override;
	int lastWTchangeCounter = -1;
	bool needsUndo() const;
	void undoLastWTChange();
	
	void addSingleNoteSoftFadeCycle(int voiceNo);
	void removeSingleNoteSoftFadeCycle(int voiceNo);
	bool isInSingleNoteSoftFadeCycle() const;
	void clearSingleNoteSoftFadeCycle();
    std::atomic<bool> m_iSingleNoteSoftFadeCycle[C_MAX_POLY] {};

	std::atomic<bool> m_bWavetableSoftfadeStillRendered = false;
	std::atomic<bool> m_bWavetableSoftfadePickedUp = false;

    std::atomic<int> m_iSingleNoteSoftFadeID = 0;
	void startRecording(int wtPos);
	void stopRecording();

private:
	std::shared_ptr<CVASTWaveTable> m_wavetable; // wavetable reference to buffer
	std::shared_ptr<CVASTWaveTable> m_wavetable_soft_fade; // wavetable reference to buffer
	std::shared_ptr<CVASTWaveTable> m_wavetable_soft_fade_next; // wavetable reference to buffer
	std::shared_ptr<CVASTWaveTable> m_wavetable_undo_buffered; 
	std::shared_ptr<CVASTWaveTable> m_wavetable_undo_buffered_before;

	void finishSoftFade(); //whoever holds the engine
	void keep(const std::shared_ptr<CVASTWaveTable>& wavetable);
	std::vector<std::shared_ptr<CVASTWaveTable>> m_kept; //only the main thread uses this: it holds every table until nobody else does, so the audio thread never frees one
	int m_expectedSamplesPerBlock = 0;
public:
	std::atomic<int> m_numKept = 0;
private:

	VASTAudioProcessor* myProcessor;
	CVASTSettings* m_Set; 
	int m_bankno = 0;

    atomic<bool> m_bWtSoftChangedFdv = true;
    atomic<bool> m_bWtSoftChangedOsc = true;
    atomic<bool> m_bWtSoftChangedOscEditor = true;
    atomic<bool> m_bWtSoftChangedStructure = true;
    atomic<bool> m_bWtSoftChangedPos = true;
    atomic<bool> m_bIsRecording = false;
    std::atomic<int> m_iRecordingPos = -1;

    atomic<bool> m_soloMode = false;
    atomic<bool> m_bSoftFadeSinceLastUndoCheck = true;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CVASTOscillatorBank)
};
