/*
Keeps the audio thread and the thread of the host and the editor (below: main thread) apart. The original suspends the processing with
flags and waits for it in detached threads; here the audio thread never waits for longer than a few microseconds:

- VASTEngineGate: whoever holds it may change the engine. The main thread takes it for each change and for copying what it saves, the
  audio thread for a block. If the audio thread doesn't get it, that block stays silent and its MIDI is played with the next one.
- VASTParameterRelay: a parameter that changes on the main thread changes the engine at the start of the next block.
*/

#pragma once

#include "../Engine/VASTEngineHeader.h"
#include <atomic>
#include <thread>

class VASTAudioProcessor; //forward declaration

class VASTEngineGate {
public:
	void enter() { //main thread, can be nested
		if (!isMine())
			while (!take())
				std::this_thread::yield();
		depth++;
	}

	bool tryEnter() { //audio thread
		if (!isMine()) {
			int attempts = 0;
			while (!take())
				if (++attempts > 4000) return false;
		}
		depth++;
		return true;
	}

	void leave() {
		if (--depth == 0)
			owner.store(nullptr, std::memory_order_release);
	}

	bool isMine() const { return owner.load(std::memory_order_acquire) == thisThread(); }
	bool isOutermost() const { return depth == 1; } //only for who holds it

private:
	static const void* thisThread() {
		static thread_local char here;
		return &here;
	}

	bool take() {
		const void* nobody = nullptr;
		return owner.compare_exchange_weak(nobody, thisThread(), std::memory_order_acquire, std::memory_order_relaxed);
	}

	std::atomic<const void*> owner{ nullptr };
	int depth = 0;
};

class VASTParameterRelay : public AudioProcessorValueTreeState::Listener {
public:
	VASTParameterRelay(VASTAudioProcessor& p, AudioProcessorValueTreeState::Listener& l, const String& id) : processor(p), listener(l), paramID(id) {}

	void parameterChanged(const String&, float newValue) override;

	void apply() {
		if (pending.exchange(false, std::memory_order_acquire))
			listener.parameterChanged(paramID, value.load(std::memory_order_relaxed));
	}

private:
	VASTAudioProcessor& processor;
	AudioProcessorValueTreeState::Listener& listener;
	const String paramID;
	std::atomic<float> value{ 0.f };
	std::atomic<bool> pending{ false };
};

/** Main thread: for changes that take microseconds. */
class VASTEngineScope {
public:
	explicit VASTEngineScope(VASTAudioProcessor& p);
	~VASTEngineScope();

private:
	VASTAudioProcessor& processor;

	JUCE_DECLARE_NON_COPYABLE(VASTEngineScope)
};

/** Main thread: for loading, preparing and other changes that take milliseconds. With the callback lock the host's side knows that
	there are silent blocks. */
class VASTEngineLoadScope {
public:
	explicit VASTEngineLoadScope(VASTAudioProcessor& p);
	~VASTEngineLoadScope();

private:
	const ScopedLock callbackLock;
	const VASTEngineScope scope;
	VASTAudioProcessor& processor;
	const bool wasLoading;

	JUCE_DECLARE_NON_COPYABLE(VASTEngineLoadScope)
};
