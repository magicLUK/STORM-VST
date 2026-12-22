#include "PluginProcessor.h"
#include "PluginEditor.h"

void StormVoice::prepare(double sampleRate, int, int)
{
    sr = sampleRate;
    filter.reset();
    juce::dsp::ProcessSpec spec { sampleRate, 512, 1 };
    filter.prepare(spec);
    filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    amp.setSampleRate(sampleRate);
}

void StormVoice::setParameters(float a, float d, float s, float r,
                               float c, float q, float shape, float level)
{
    env.attack = a; env.decay = d; env.sustain = s; env.release = r;
    amp.setParameters(env);
    cutoffHz = c; resonanceValue = q; shapeValue = shape; levelValue = level;
}

bool StormVoice::canPlaySound(juce::SynthesiserSound* sound)
{
    return dynamic_cast<StormSound*>(sound) != nullptr;
}

void StormVoice::startNote(int note, float velocity, juce::SynthesiserSound*,
                           int)
{
    increment = juce::MidiMessage::getMidiNoteInHertz(note) / sr;
    velocityGain = velocity;
    phase = 0.0;
    amp.noteOn();
}

void StormVoice::stopNote(float, bool allowTailOff)
{
    if (allowTailOff) amp.noteOff();
    else { amp.reset(); clearCurrentNote(); }
}

void StormVoice::renderNextBlock(juce::AudioBuffer<float>& buffer, int start, int count)
{
    if (!isVoiceActive()) return;
    filter.setCutoffFrequency(juce::jlimit(20.0f, 20000.0f, cutoffHz));
    filter.setResonance(juce::jlimit(0.1f, 1.0f, resonanceValue));
    for (int i = 0; i < count; ++i)
    {
        const auto saw = static_cast<float>(2.0 * phase - 1.0);
        const auto sine = static_cast<float>(std::sin(phase * juce::MathConstants<double>::twoPi));
        const auto pulse = phase < 0.5 ? 1.0f : -1.0f;
        const auto tri = static_cast<float>(1.0 - 4.0 * std::abs(phase - 0.5));
        const float wave = shapeValue < 0.33f ? sine :
                           shapeValue < 0.66f ? saw : (shapeValue < 0.85f ? pulse : tri);
        const float sample = filter.processSample(0, wave * velocityGain * levelValue * amp.getNextSample());
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.addSample(ch, start + i, sample);
        phase += increment;
        if (phase >= 1.0) phase -= 1.0;
    }
    if (!amp.isActive()) clearCurrentNote();
}

StormAudioProcessor::StormAudioProcessor()
 : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
   parameters(*this, nullptr, "STORM_STATE", createParameterLayout())
{
    for (int i = 0; i < 16; ++i) synth.addVoice(new StormVoice());
    synth.addSound(new StormSound());
}

juce::AudioProcessorValueTreeState::ParameterLayout StormAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back(std::make_unique<AudioParameterFloat>("attack", "Attack", NormalisableRange<float>(0.001f, 5.0f, 0.001f), 0.01f));
    p.push_back(std::make_unique<AudioParameterFloat>("decay", "Decay", NormalisableRange<float>(0.005f, 5.0f, 0.001f), 0.18f));
    p.push_back(std::make_unique<AudioParameterFloat>("sustain", "Sustain", NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.8f));
    p.push_back(std::make_unique<AudioParameterFloat>("release", "Release", NormalisableRange<float>(0.005f, 8.0f, 0.001f), 0.25f));
    p.push_back(std::make_unique<AudioParameterFloat>("cutoff", "Cutoff", NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.35f), 12000.0f));
    p.push_back(std::make_unique<AudioParameterFloat>("resonance", "Resonance", NormalisableRange<float>(0.1f, 1.0f, 0.001f), 0.15f));
    p.push_back(std::make_unique<AudioParameterFloat>("wave", "Wave", NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    p.push_back(std::make_unique<AudioParameterFloat>("level", "Level", NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.7f));
    return { p.begin(), p.end() };
}

void StormAudioProcessor::prepareToPlay(double sr, int block)
{
    synth.setCurrentPlaybackSampleRate(sr);
    for (int i = 0; i < synth.getNumVoices(); ++i)
        if (auto* v = dynamic_cast<StormVoice*>(synth.getVoice(i)))
            v->prepare(sr, block, getTotalNumOutputChannels());
}

void StormAudioProcessor::releaseResources() {}

bool StormAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void StormAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    const float a = parameters.getRawParameterValue("attack")->load();
    const float d = parameters.getRawParameterValue("decay")->load();
    const float s = parameters.getRawParameterValue("sustain")->load();
    const float r = parameters.getRawParameterValue("release")->load();
    const float c = parameters.getRawParameterValue("cutoff")->load();
    const float q = parameters.getRawParameterValue("resonance")->load();
    const float w = parameters.getRawParameterValue("wave")->load();
    const float l = parameters.getRawParameterValue("level")->load();
    for (int i = 0; i < synth.getNumVoices(); ++i)
        if (auto* v = dynamic_cast<StormVoice*>(synth.getVoice(i)))
            v->setParameters(a, d, s, r, c, q, w, l);
    synth.renderNextBlock(buffer, midi, 0, buffer.getNumSamples());
}

juce::AudioProcessorEditor* StormAudioProcessor::createEditor()
{
    return new StormAudioProcessorEditor(*this);
}

void StormAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void StormAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

bool StormAudioProcessor::savePreset(const juce::File& file)
{
    auto xml = parameters.copyState().createXml();
    if (!xml) return false;
    xml->setTagName("STORM_PRESET");
    xml->setAttribute("formatVersion", 1);
    return xml->writeTo(file);
}

bool StormAudioProcessor::loadPreset(const juce::File& file)
{
    juce::XmlDocument doc(file);
    std::unique_ptr<juce::XmlElement> xml(doc.getDocumentElement());
    if (!xml || !xml->hasTagName("STORM_PRESET")) return false;
    parameters.replaceState(juce::ValueTree::fromXml(*xml));
    return true;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new StormAudioProcessor();
}
