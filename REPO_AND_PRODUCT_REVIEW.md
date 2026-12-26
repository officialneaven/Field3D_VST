# Audio plugin repository review and product direction

Reviewed: 2026-11-15

## Product intent

Build two VST3 plugins for FL Studio:

1. **Audio-to-patch hybrid synthesizer** — drag a WAV into the plugin or use Browse, run a deep offline analysis, then generate an editable synth patch with oscillator layers, ADSR, filters, modulation, and effects. The target is a Serum + Harmless style workflow. The WAV is the analysis reference, not simply the sound played back as a sampler.
2. **3D sound-field editor** — visualize and edit the position, spread, level, pan, and stereo width of sources in the mix.

The analysis result should report a *best-fit patch*, including its estimated oscillator count and per-layer ADSR. A rendered WAV does not uniquely reveal the original synth or its internal patch, so the plugin cannot promise recovery of the exact original oscillator count or settings. It can optimize a patch to sound close and let the user refine it.

## Repository findings

### Surge Synthesizer

- [Surge](https://github.com/surge-synthesizer/surge) is a mature hybrid instrument with VST3 support and substantial oscillator, filter, envelope, and effect code. It is GPL-3.0-or-later.
- Its wavetable format is a sequence of short waves, with a shape control that moves between them. The project documents a WAV-to-wavetable workflow, but that is not an automatic audio-to-patch analyzer and does not infer ADSR or the source's true oscillator count. See [Surge's wavetable guide](https://github.com/surge-synthesizer/surge/blob/main/doc/Wavetables.md).
- **Recommendation:** use Surge as an architecture and sound-design reference. Only adopt its source as the engine if this project is intended to be GPL-compatible; otherwise keep the implementation independent.

### Vital

- [Vital](https://github.com/mtytel/vital) is a spectral-warping wavetable synthesizer with a sizeable synth codebase, but its source is GPL-3.0. The maintainer says proprietary/closed-source use needs a separate licensing arrangement; the bundled free presets have separate terms and cannot be redistributed, and Vital branding is not granted by the source license.
- **Recommendation:** reference its spectral-warping ideas. Do not make it the default code base unless GPL-3.0 or a separate license is acceptable.

### FigBug/Wavetable

- [Wavetable](https://github.com/FigBug/Wavetable) is the closest existing synth engine in the reviewed repositories: two wavetable oscillators, unison, sub/noise sources, filter ADSR, modulation envelopes/LFOs, and effects including chorus and reverb. It builds as VST3 and its current root license file is BSD-3-Clause.
- It can load WAV files as custom wavetables (specific short cycle sizes). That is useful for oscillator creation, but it does not analyze a long reference recording or infer its ADSR/oscillator layers. The project also notes that JUCE has its own license and that wavetable assets have separate terms. The changelog documents FL Studio fixes, including crashes and ADSR behavior.
- **Recommendation:** strongest candidate to prototype the editable synth/playback engine, subject to pinning the exact revision and auditing JUCE and any bundled assets. Add the analysis-and-patch-generation layer as new original code.

### Neural Wavetable Synthesizer

- [Neural_Wavetable_Synthesizer](https://github.com/RichardYang40148/Neural_Wavetable_Synthesizer) is a 2018 academic JUCE VST prototype. Its WaveNet model interpolates between latent embeddings of basic wavetables; it is not an analyzer that takes an arbitrary WAV and produces a Serum-style editable patch. The repository root listing does not show a license file, so do not reuse its code without permission/clarification.

### AnySynth demo

- [AnySynth](https://anysynth-demo.github.io/) is a research demo for generating a target MIDI performance with the timbre of a reference audio/MIDI pair. Its paper describes conditioning on aligned reference audio and MIDI plus target MIDI, then generating a spectrogram and decoding it with a vocoder. This is relevant research for timbre cloning, but it generates audio rather than an editable oscillator/ADSR patch; it also requires MIDI alignment, which the requested drag-WAV flow cannot assume.
- **Recommendation:** treat AnySynth as a research reference, not the current plugin engine. Its goal differs from editable synth parameter estimation.

### ZL-Audio

- [ZLTemplate](https://github.com/ZL-Audio/ZLTemplate) is a JUCE/CMake plugin template, licensed MIT. It supports VST3 and is a useful build-layout reference. Its JUCE dependency is supplied as the `ZL-Audio/JUCE` submodule, so that framework's own license and version must be evaluated separately.
- [zldsp_fft](https://github.com/ZL-Audio/zldsp_fft) is an Apache-2.0 header-only FFT library that requires C++20 and Google Highway. It is a candidate for spectral analysis after checking and recording the Highway dependency terms.
- [ZLSpectrumEqualizer](https://github.com/ZL-Audio/ZLSpectrumEqualizer) and [ZLCompressor](https://github.com/ZL-Audio/ZLCompressor) provide useful examples of plugin structure and DSP/UI workflows, but are AGPL-3.0. [ZLDSP](https://github.com/ZL-Audio/ZLDSP) is also AGPL-3.0.
- The organization lists equalizers, compressors, a limiter, a splitter, and DSP utilities; it does not list an audio-to-patch instrument or a 3D mix spatializer.
- **Recommendation:** use ZLTemplate as a starting-point reference, consider zldsp_fft for analysis, and do not copy AGPL plugin/DSP source into a closed-source product.

## Proposed architecture

### Plugin 1 — PatchLab (working name)

- **Import:** accept a WAV by dropping it on the plugin's reference panel or selecting it with Browse. Show the filename, waveform, duration, sample rate, channels, and trim handles. Keep Browse available if the DAW intercepts a drag operation.
- **Preflight:** detect silence/clipping and classify the input as one-shot, sustained note, phrase, or full mix. Let the user set/confirm root pitch, note-on/off points, and mono/stereo. Phrase/polyphonic transcription should be a separate mode, not silently treated as one note. For a full Suno song, offer stem separation first; a single editable synth patch is best fitted from an isolated sound or instrument stem.
- **Deep analysis:** run off the real-time audio thread with progress and cancel. Estimate pitch/note events, attack/sustain/release envelopes, time-varying harmonic spectra, candidate oscillator/layer count, noise/transient content, stereo width/phase, and likely modulation. Keep confidence values visible and editable.
- **Generate patch:** create a proposed patch with individually editable oscillators/layers, wavetable or spectral source, level, tuning, phase, unison, filter, and per-layer ADSR. Let the user change the number of layers and see which analysis evidence supports each layer.
- **Fit and compare:** render the candidate synth and show reference/candidate A/B plus difference views for waveform envelope, spectral balance, pitch, and loudness. Run optional offline refinement against time-frequency and envelope errors; retain normal synth controls after fitting.
- Signal chain: per-layer synth → EQ → modulation → reverb → output. Add external kick sidechain input for FL Studio routing, plus an optional kick WAV detector/trigger mode.
- Keep a residual/noise layer as a later option for attacks or textures that the oscillator model cannot reproduce well.

### Plugin 2 — Field3D (working name)

- Each source has editable X/Y/Z, spread, level, pan, and stereo width; the display shows live activity and the configured source position.
- A plugin instance cannot automatically inspect every other mixer track in an FL Studio session. For a whole-mix overview, build a multichannel mixer instance with named sidechain inputs, and route each FL Mixer track to one input. FL Studio documents multi-input plugin mapping and sidechain-only routing in its [Plugin Wrapper guide](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/plugins/wrapper.htm).
- Start with stereo output and clear monitor modes (position map, spread, and center level). More realistic binaural rendering can follow after the mixer/routing workflow is proven.

## Build recommendation

For a quick synth-engine prototype, FigBug/Wavetable is the strongest reviewed starting point because it already provides a two-oscillator VST3 synth with editable envelopes, modulation, and effects under a BSD-3-Clause root license. Its WAV import is wavetable-cycle loading only; the deep analyzer and patch generator remain new work. Audit the bundled JUCE version and wavetable assets before reuse. A clean-room JUCE project based on the MIT ZLTemplate remains the fallback if modifying an existing synth is undesirable. Keep Surge and Vital as GPL references unless GPL-3.0 distribution or a separate commercial license is intended. Pin dependencies and record every license.

The first useful milestone is the **WAV-to-patch flow**: drag/drop and Browse import, preflight/trim, pitch and ADSR analysis, editable layer-count proposal, generated synth patch, and A/B comparison. Then deepen polyphonic analysis and fitting, complete the synth effects/sidechain, and build the multichannel Field3D mixer view.
