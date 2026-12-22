#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class StormAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit StormAudioProcessorEditor(StormAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    StormAudioProcessor& processor;
    juce::Label title, subtitle;
    juce::Slider attack, decay, sustain, release, cutoff, resonance, wave, level;
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel,
                cutoffLabel, resonanceLabel, waveLabel, levelLabel;
    std::unique_ptr<SliderAttachment> aAttach, dAttach, sAttach, rAttach,
                                     cAttach, qAttach, wAttach, lAttach;
    juce::TextButton saveButton { "SAVE .RLT" }, loadButton { "LOAD .RLT" };
    void styleSlider(juce::Slider&, juce::Label&, const juce::String&);
    void savePreset();
    void loadPreset();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StormAudioProcessorEditor)
};
