# STORM

STORM is an original VST3 synthesizer project. This repository currently contains the first functional foundation: polyphonic MIDI playback, four basic oscillator wave shapes, amplitude ADSR, low-pass filter, parameter automation, host state recall, and native `.rlt` preset save/load.

## Build on GitHub
1. Create a new GitHub repository.
2. Upload the complete contents of this ZIP to the repository root.
3. Open **Actions** and run **Build STORM VST3**, or push to `main`.
4. Download the `STORM-Windows-x64-VST3` artifact from the workflow run.

The workflow uses CMake and fetches JUCE 8.0.12 during the build. A network connection is required for the GitHub runner to fetch JUCE.

## Presets
STORM presets use the `.rlt` extension. The current format is XML-based and stores the plugin's parameter state. It is intentionally versioned using `formatVersion`.

## Current implementation scope
This is a working first milestone, not the finished “Ultimate Synth” feature set. It does **not** yet implement the full Vital engine, multi-oscillator wavetable editor, granular engine, multisampling, FM matrix, spectral/additive/physical modelling engines, modulation matrix, sequencer, effects rack, AI features, or factory library. Those require separate implementation and validation phases. No third-party commercial synth code or sample libraries are included.

## Branding
The product/interface name is only **STORM**. The interface uses gold, emerald green, and near-black.

## Licensing
This project uses JUCE under its applicable licensing terms. Review JUCE's current licence before distributing binaries. If this project is combined with GPL-licensed Vital source code, comply with GPLv3 and preserve all required notices and source availability. This initial foundation does not bundle Vital source code.
