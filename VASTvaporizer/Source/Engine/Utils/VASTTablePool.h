/*
VAST Dynamics Audio Software (TM)

Memory for the band limited tables that the audio thread calculates while it plays. The original
kept every table it ever made in a vector of its own, which allocated and freed on the audio thread.
Here a fixed number of tables is shared by all wavetables of a plugin instance: a new one takes the
place of the one that was not used for the longest time. Who held that one sees it by the serial
number and calculates it again.
Only the thread that has the engine (see VASTEngineGate.h) uses the pool.
*/
#pragma once

#include <vector>
#include <cstdint>

struct VASTTableHandle {
	int slot = -1; //-1 nothing, -2 silence
	uint32_t serial = 0;
};

class VASTTablePool {
public:
	static constexpr int tableLen = 2048;

	explicit VASTTablePool(int numTables) : m_samples(size_t(numTables) * tableLen, 0.f), m_silence(tableLen, 0.f), m_slots(size_t(numTables)) {
		for (int i = 0; i < numTables; i++) {
			m_slots[size_t(i)].older = i - 1;
			m_slots[size_t(i)].newer = i + 1 < numTables ? i + 1 : -1;
		}
		m_oldest = 0;
		m_newest = numTables - 1;
	}

	static VASTTableHandle silence() { return { -2, 0 }; }

	//nullptr when there is nothing or another table took the place
	const float* get(VASTTableHandle h) {
		if (h.slot == -2) return m_silence.data();
		if (h.slot < 0 || m_slots[size_t(h.slot)].serial != h.serial) return nullptr;
		use(h.slot);
		return m_samples.data() + size_t(h.slot) * tableLen;
	}

	float* take(VASTTableHandle& h) {
		h.slot = m_oldest;
		h.serial = ++m_slots[size_t(m_oldest)].serial;
		use(h.slot);
		return m_samples.data() + size_t(h.slot) * tableLen;
	}

private:
	struct Slot { uint32_t serial = 0; int older = -1, newer = -1; };

	void use(int i) { //to the newest end
		if (i == m_newest) return;
		Slot& s = m_slots[size_t(i)];
		if (s.older >= 0) m_slots[size_t(s.older)].newer = s.newer; else m_oldest = s.newer;
		m_slots[size_t(s.newer)].older = s.older;
		s.older = m_newest;
		s.newer = -1;
		m_slots[size_t(m_newest)].newer = i;
		m_newest = i;
	}

	std::vector<float> m_samples, m_silence;
	std::vector<Slot> m_slots;
	int m_oldest = 0, m_newest = 0;
};
