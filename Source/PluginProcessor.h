#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>

class StormSound final : public juce::SynthesiserSound
{
public:
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class StormVoice final : public juce::SynthesiserVoice
{
public:
    void prepare(double sampleRate, int samplesPerBlock, int outputChannels);
    void setParameters(float attack, float decay, float sustain, float release,
                       float cutoff, float resonance, float shape, float level);
    bool canPlaySound(juce::SynthesiserSound* sound) override;
    void startNote(int midiNoteNumber, float velocity, juce:: SynthesiserSound* sound,
                   int currentPitchWheelPosition) override;
    void stopNote(float velocity, bool allowTailOff) override;
    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}
    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample,
                         int numSamples) override;
private:
    double sr = 44100.0;
    double phase = 0.0;
    double increment = 0.0;
    float velocityGain = 0.0f;
    float cutoffHz = 12000.0f, resonanceValue = 0.15f;
    float shapeValue = 0.0f, levelValue = 0.7f;
    juce::ADSR amp;
    juce::ADSR::Parameters env { 0.01f, 0.18f, 0.8f, 0.25f };
    juce::dsp::StateVariableTPTFilter<float> filter;
};

class StormAudioProcessor final : public juce::AudioProcessor
{
public:
    StormAudioProcessor();
    ~StormAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "STORM"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    bool savePreset(const juce::File& file);
    bool loadPreset(const juce::File& file);
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
private:
    juce::Synthesiser synth;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StormAudioProcessor)
};
