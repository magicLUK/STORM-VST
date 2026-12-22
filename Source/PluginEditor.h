#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class StormAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit StormAudioProcessorEditor(StormAudioProcessor&);
    ~StormAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    enum class Page { synth, modulation, effects, pumpIt, presets };

    class StormLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        void drawRotarySlider(juce::Graphics&, int, int, int, int,
                              float, float, float, juce::Slider&) override;
        void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                                  bool, bool) override;
    };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    StormAudioProcessor& processor;
    StormLookAndFeel lookAndFeel;
    Page currentPage = Page::synth;

    juce::Label brandLabel, taglineLabel, pageTitleLabel, pageSubtitleLabel;
    juce::TextButton synthTab { "SYNTH" }, modulationTab { "MODULATION" },
                     effectsTab { "EFFECTS" }, pumpTab { "PUMP IT" },
                     presetsTab { "PRESETS" };

    juce::Slider attack, decay, sustain, release, cutoff, resonance, wave, level;
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel,
                cutoffLabel, resonanceLabel, waveLabel, levelLabel;
    std::unique_ptr<SliderAttachment> aAttach, dAttach, sAttach, rAttach,
                                     cAttach, qAttach, wAttach, lAttach;

    juce::ComboBox pumpCategory;
    juce::TextButton pumpGenerate { "PUMP IT" };
    juce::Label pumpStatus;
    juce::TextButton saveButton { "SAVE PRESET" }, loadButton { "LOAD PRESET" };

    void styleSlider(juce::Slider&, juce::Label&, const juce::String&);
    void styleTab(juce::TextButton&);
    void setPage(Page);
    void updatePageVisibility();
    void savePreset();
    void loadPreset();
    void drawPanel(juce::Graphics&, juce::Rectangle<float>, const juce::String&,
                   const juce::String& = {}) const;
    void drawWaveform(juce::Graphics&, juce::Rectangle<float>, int mode) const;
    void drawLfo(juce::Graphics&, juce::Rectangle<float>) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StormAudioProcessorEditor)
};
