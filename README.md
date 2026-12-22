# STORM – Professional Interface Build 01

STORM is a JUCE-based VST3 synthesizer project. This package updates the existing project with a multi-page emerald-green and metallic-gold interface inspired by modern wavetable synthesizers.

## Included in this build

- Resizable, custom-painted STORM interface.
- Five navigation pages: Synth, Modulation, Effects, PUMP IT, Presets.
- Emerald, deep-green and metallic-gold visual system with subtle glow effects.
- Custom rotary controls and waveform/LFO visualisations.
- Existing eight audio parameters remain connected to the existing audio processor.
- Existing `.rlt` preset save/load remains available on the Presets page.
- GitHub Actions workflow for Windows x64 VST3 builds.

## Important implementation status

This is an **interface-first build**, as requested. The Synth page's eight controls are connected to the existing prototype audio engine. The second and third oscillator displays, Modulation page, Effects page and PUMP IT generator page are currently visual/interface layouts only. They do not yet implement their full audio engines. The PUMP IT button is intentionally disabled until the category-aware sound-generation engine is implemented. The Presets page uses the existing `.rlt` parameter-state save/load system; the visible factory-library entries are layout examples, not bundled factory presets.

The current audio engine remains the earlier prototype (one oscillator voice architecture, ADSR, low-pass filter and eight parameters). Do not interpret this interface build as the completed STORM synthesizer.

## Build with GitHub Actions

1. Extract this ZIP.
2. Upload the **contents** of the extracted folder to the root of your GitHub repository. The `.github` folder must be at the repository root, alongside `CMakeLists.txt` and `Source`.
3. Open the repository's **Actions** tab.
4. Select **Build STORM VST3** and run the workflow, or push a commit to `main`/`master`.
5. Download the `STORM-Windows-x64` artifact from a successful run.

## Build locally (optional)

```bash
cmake -S . -B build -A x64
cmake --build build --config Release --target STORM_VST3
```

JUCE 8.0.12 is fetched by CMake from the official JUCE repository.

## Licensing

The project uses JUCE under its applicable licensing terms. See `LICENSE` and the JUCE project for details. This project does not include Vital source code or third-party commercial sound libraries.
