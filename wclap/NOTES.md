# Vaporizer2

WCLAP port of [Vaporizer2](https://github.com/VASTDynamics/Vaporizer2) 3.5.0 by VAST Dynamics (GPL-3.0), with the later fix 8164c695 for the
preset list. It is not an official build.

Build: `scripts/build-port.sh ../vaporizer2` in `circuit-forge`.

## The editor

The original's own. It works on a second processor without audio. Parameters go through the kit; oscillator waves, sampler, envelopes, step
sequencers, arpeggiator, effect order, preset and tuning go through frames of their own (`sync.h`). The module sends back what moves:
voices, levels, modulation and envelope positions. The user's presets, wavetables, noises and tunings are kept by the module and shared
between its instances.

## Content

The original's 459 presets, its wavetables, noises and impulse responses don't state where they come from, many carry the names of other
makers' instruments. They are left out. Instead there are 24 own presets (`Presets`), 28 computed wavetables and 4 computed noises
(`Tables.cpp`). Presets of the original load through "Import preset files ..." in the menu; what they contain is in the file.

The 48 icons came from a set without a licence and are drawn anew (`VASTIcons.h`). San Francisco, Trade Gothic and Alte Haas Grotesk may not be
passed on: Inter, Libre Franklin and Arimo take their places, Open Sans stays. The logos are the maker's.

## What was written anew

These parts followed textbooks or tutorials without a licence. They are written from the known method and compared with the original's sound:
multiband compressor, delay lines of chorus, flanger, phaser, delay and comb filter, one-pole and state variable filters, 4x over- and
downsampling, choice of the wavetable's octave. The outputs are the same up to rounding.

The pink noise filter in `VASTWaveTableOscillator.cpp` uses the coefficients Paul Kellet published for his 'instrumentation grade' pink noise filter.

## What was changed

- No locks, allocations or files on the audio thread. Presets, wavetables, samples and tunings are built on the main thread and swapped in.
- Damaged sessions and presets are refused or limited: wavetables, samples, step counts, effect order. The original crashed or wrote past its
  buffers. A wave of a damaged session stays below ±10 (+20 dBFS).
- Notes hung after "all notes off", a preset change and with the sustain pedal on several channels.
- The last preset was missing in the preset browser.
- Off, the arpeggiator still collected every note.
- The sampler's ping-pong loop and slow grains with random detune read before the start of the sample.
- LFO 4 and LFO 5 were started as LFO 2.
- A limiter with ratio 0 muted the output for good.
- Two effects at 4x oversampling were tuned for the normal rate until audio was started a second time.
- LFOs and envelopes count samples instead of the computer's clock: a bounce sounds like playback.
- Wavetable mode, MPE, mod wheel link, bend range, tuning, MIDI learn and the presets for program changes are saved with the session. The
  original keeps them in one settings file for all instances.
- Old presets keep their compatibility mode when saved again.
- A reset by the host ends the notes and clears filters, delays, envelopes and grains, without allocating or changing the size of a buffer.
  The same happens when an output isn't finite.
- A wavetable whose fade ended between two blocks, by a reset for example, was lost and the next note crashed. It is taken over now.
- A tuning file whose formula refers to a note outside 0 to 127, or ends too early, is rejected like one with another syntax error.

## What differs from the original

- No drag and drop of files, no own folders for presets and wavetables: files are opened and downloaded through the browser.
- "Save preset" asks for a name in the editor. "Download" gives the file to the computer.
- Samples may have 4 million values (95 seconds in mono, 47 in stereo at 44.1 kHz): they are part of the session.
- The oscilloscope is drawn without OpenGL. No update check.
- Undo with Ctrl/Cmd+Z belongs to the host.

As in the original: filters at full resonance or drive can sound on after the release, the arpeggiator takes one step per block at most, changes of the delay time below 15 ms are ignored, a second note-on of a
held key is ignored, and the distortion's right channel runs through the left one's tone filters.

Heavy patches can't be played at every rate: eight keys of "CH Fifth and Octave" need about 30 % of a core of an Apple M-series Mac at 48 kHz
and more than a whole one at 192 kHz.
