#include "PluginEditor.h"
#include <memory>

StormAudioProcessorEditor::StormAudioProcessorEditor(StormAudioProcessor& p)
 : AudioProcessorEditor(&p), processor(p)
{
    setSize(900, 560);
    title.setText("STORM", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centred);
    title.setFont(juce::Font(juce::FontOptions(42.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffe3bd59));
    addAndMakeVisible(title);
    subtitle.setText("ULTIMATE SYNTH  •  WAVETABLE / ANALOG", juce::dontSendNotification);
    subtitle.setJustificationType(juce::Justification::centred);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff39b982));
    addAndMakeVisible(subtitle);

    styleSlider(attack, attackLabel, "ATTACK");
    styleSlider(decay, decayLabel, "DECAY");
    styleSlider(sustain, sustainLabel, "SUSTAIN");
    styleSlider(release, releaseLabel, "RELEASE");
    styleSlider(cutoff, cutoffLabel, "CUTOFF");
    styleSlider(resonance, resonanceLabel, "RESONANCE");
    styleSlider(wave, waveLabel, "WAVE SHAPE");
    styleSlider(level, levelLabel, "LEVEL");

    auto& state = processor.parameters;
    aAttach = std::make_unique<SliderAttachment>(state, "attack", attack);
    dAttach = std::make_unique<SliderAttachment>(state, "decay", decay);
    sAttach = std::make_unique<SliderAttachment>(state, "sustain", sustain);
    rAttach = std::make_unique<SliderAttachment>(state, "release", release);
    cAttach = std::make_unique<SliderAttachment>(state, "cutoff", cutoff);
    qAttach = std::make_unique<SliderAttachment>(state, "resonance", resonance);
    wAttach = std::make_unique<SliderAttachment>(state, "wave", wave);
    lAttach = std::make_unique<SliderAttachment>(state, "level", level);

    for (auto* b : { &saveButton, &loadButton })
    {
        b->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff126b49));
        b->setColour(juce::TextButton::textColourOffId, juce::Colour(0xffffd878));
        b->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff239b68));
        addAndMakeVisible(*b);
    }
    saveButton.onClick = [this] { savePreset(); };
    loadButton.onClick = [this] { loadPreset(); };
}

void StormAudioProcessorEditor::styleSlider(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 78, 22);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffd8ae45));
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff254b3a));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xff55d49a));
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff101a15));
    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setColour(juce::Label::textColourId, juce::Colour(0xffd9b85e));
    addAndMakeVisible(s);
    addAndMakeVisible(l);
}

void StormAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff080d0a));
    g.setColour(juce::Colour(0xff123c2b));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(12), 18.0f);
    g.setColour(juce::Colour(0xffd5ad48));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12), 18.0f, 1.5f);
    g.setColour(juce::Colour(0xff0a1711));
    g.fillRoundedRectangle(juce::Rectangle<float>(28, 128, 844, 360), 14.0f);
    g.setColour(juce::Colour(0xff267a55));
    g.drawRoundedRectangle(juce::Rectangle<float>(28, 128, 844, 360), 14.0f, 1.0f);
}

void StormAudioProcessorEditor::resized()
{
    title.setBounds(30, 20, 840, 55);
    subtitle.setBounds(30, 76, 840, 25);
    const int x0 = 48, y0 = 150, w = 195, gap = 12;
    juce::Slider* sliders[] = { &attack, &decay, &sustain, &release,
                                &cutoff, &resonance, &wave, &level };
    juce::Label* labels[] = { &attackLabel, &decayLabel, &sustainLabel, &releaseLabel,
                              &cutoffLabel, &resonanceLabel, &waveLabel, &levelLabel };
    for (int i = 0; i < 8; ++i)
    {
        const int col = i % 4, row = i / 4;
        const int x = x0 + col * (w + gap);
        const int y = y0 + row * 165;
        labels[i]->setBounds(x, y, w, 22);
        sliders[i]->setBounds(x + 24, y + 22, w - 48, 130);
    }
    saveButton.setBounds(560, 500, 140, 34);
    loadButton.setBounds(710, 500, 140, 34);
}

void StormAudioProcessorEditor::savePreset()
{
    // FileChooser must remain alive until its asynchronous callback completes.
    auto chooser = std::make_shared<juce::FileChooser>(
        "Save STORM preset",
        juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
        "*.rlt");

    chooser->launchAsync(
        juce::FileBrowserComponent::saveMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fileChooser)
        {
            auto file = fileChooser.getResult();
            if (file != juce::File{})
                processor.savePreset(file.withFileExtension("rlt"));
        });
}

void StormAudioProcessorEditor::loadPreset()
{
    // Keep the chooser alive until the user selects a file or cancels.
    auto chooser = std::make_shared<juce::FileChooser>(
        "Load STORM preset",
        juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
        "*.rlt");

    chooser->launchAsync(
        juce::FileBrowserComponent::openMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fileChooser)
        {
            const auto file = fileChooser.getResult();
            if (file.existsAsFile())
                processor.loadPreset(file);
        });
}
