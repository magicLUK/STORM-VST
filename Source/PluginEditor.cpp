#include "PluginEditor.h"
#include <cmath>
#include <memory>

namespace
{
constexpr juce::uint32 bg0       = 0xff06130e;
constexpr juce::uint32 bg1       = 0xff0a2117;
constexpr juce::uint32 panel     = 0xff0d2b1e;
constexpr juce::uint32 panelHi   = 0xff123a29;
constexpr juce::uint32 emerald   = 0xff1d9b68;
constexpr juce::uint32 mint      = 0xff66e0aa;
constexpr juce::uint32 gold      = 0xffd9b34d;
constexpr juce::uint32 goldLight = 0xffffe5a0;
constexpr juce::uint32 textMain  = 0xfff3f5ef;
constexpr juce::uint32 textMute  = 0xff8fa99a;

juce::Colour c(juce::uint32 value) { return juce::Colour(value); }

void drawGlow(juce::Graphics& g, juce::Rectangle<float> area, juce::Colour colour, float alpha)
{
    auto centre = area.getCentre();
    juce::ColourGradient glow(colour.withAlpha(alpha), centre,
                              colour.withAlpha(0.0f), { area.getRight(), area.getBottom() }, true);
    g.setGradientFill(glow);
    g.fillEllipse(area);
}
}

void StormAudioProcessorEditor::StormLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float rotaryStartAngle, float rotaryEndAngle, juce::Slider&)
{
    const float side = static_cast<float>(juce::jmin(width, height));
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.47f;
    const float radius = side * 0.34f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    auto bounds = juce::Rectangle<float>(cx - radius - 9.0f, cy - radius - 9.0f,
                                         (radius + 9.0f) * 2.0f, (radius + 9.0f) * 2.0f);
    drawGlow(g, bounds.expanded(8.0f), c(gold), 0.12f);

    juce::Path track;
    track.addCentredArc(cx, cy, radius + 5.0f, radius + 5.0f, 0.0f,
                        rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(c(0xff244b38));
    g.strokePath(track, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));
    juce::Path value;
    value.addCentredArc(cx, cy, radius + 5.0f, radius + 5.0f, 0.0f,
                        rotaryStartAngle, angle, true);
    g.setColour(c(gold));
    g.strokePath(value, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));

    juce::ColourGradient face(c(0xff24543a), cx - radius, cy - radius,
                              c(0xff07170f), cx + radius, cy + radius, false);
    g.setGradientFill(face);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour(c(0xffb68b36));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.3f);
    g.setColour(c(0xff397c57));
    g.drawEllipse(cx - radius + 5.0f, cy - radius + 5.0f,
                  (radius - 5.0f) * 2.0f, (radius - 5.0f) * 2.0f, 1.0f);

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.7f, -radius + 8.0f, 3.4f, radius * 0.42f, 1.5f);
    g.setColour(c(goldLight));
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));
    g.setColour(c(0xffe9c76b));
    g.fillEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
}

void StormAudioProcessorEditor::StormLookAndFeel::drawButtonBackground(
    juce::Graphics& g, juce::Button& button, const juce::Colour&, bool highlighted, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced(1.5f);
    const bool active = button.getToggleState();
    const bool enabled = button.isEnabled();
    auto top = !enabled ? c(0xff10271b) : (active || highlighted ? c(0xff1a704b) : c(0xff123c2a));
    auto bottom = down ? c(0xff07180f) : c(0xff0a281b);
    juce::ColourGradient gradient(top, r.getTopLeft(), bottom, r.getBottomRight(), false);
    g.setGradientFill(gradient);
    g.fillRoundedRectangle(r, 8.0f);
    g.setColour((active || highlighted) ? c(goldLight) : c(0xff8b783e));
    g.drawRoundedRectangle(r, 8.0f, active ? 1.6f : 1.0f);
    if (active || highlighted)
        drawGlow(g, r.reduced(r.getWidth() * 0.18f), c(gold), 0.07f);
}

StormAudioProcessorEditor::StormAudioProcessorEditor(StormAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&lookAndFeel);
    setSize(1440, 900);
    setResizable(true, true);
    setResizeLimits(1080, 700, 1920, 1200);

    brandLabel.setText("STORM", juce::dontSendNotification);
    brandLabel.setFont(juce::Font(juce::FontOptions(34.0f, juce::Font::bold)));
    brandLabel.setColour(juce::Label::textColourId, c(goldLight));
    addAndMakeVisible(brandLabel);

    taglineLabel.setText("WAVETABLE  /  SYNTHESIS  /  SOUND DESIGN", juce::dontSendNotification);
    taglineLabel.setFont(juce::Font(juce::FontOptions(10.5f, juce::Font::bold)));
    taglineLabel.setColour(juce::Label::textColourId, c(mint));
    addAndMakeVisible(taglineLabel);

    pageTitleLabel.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    pageTitleLabel.setColour(juce::Label::textColourId, c(textMain));
    addAndMakeVisible(pageTitleLabel);
    pageSubtitleLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    pageSubtitleLabel.setColour(juce::Label::textColourId, c(textMute));
    addAndMakeVisible(pageSubtitleLabel);

    for (auto* tab : { &synthTab, &modulationTab, &effectsTab, &pumpTab, &presetsTab })
    {
        styleTab(*tab);
        addAndMakeVisible(*tab);
    }
    synthTab.onClick = [this] { setPage(Page::synth); };
    modulationTab.onClick = [this] { setPage(Page::modulation); };
    effectsTab.onClick = [this] { setPage(Page::effects); };
    pumpTab.onClick = [this] { setPage(Page::pumpIt); };
    presetsTab.onClick = [this] { setPage(Page::presets); };

    styleSlider(attack, attackLabel, "ATTACK");
    styleSlider(decay, decayLabel, "DECAY");
    styleSlider(sustain, sustainLabel, "SUSTAIN");
    styleSlider(release, releaseLabel, "RELEASE");
    styleSlider(cutoff, cutoffLabel, "CUTOFF");
    styleSlider(resonance, resonanceLabel, "RESONANCE");
    styleSlider(wave, waveLabel, "WAVE POSITION");
    styleSlider(level, levelLabel, "OUTPUT LEVEL");

    auto& state = processor.parameters;
    aAttach = std::make_unique<SliderAttachment>(state, "attack", attack);
    dAttach = std::make_unique<SliderAttachment>(state, "decay", decay);
    sAttach = std::make_unique<SliderAttachment>(state, "sustain", sustain);
    rAttach = std::make_unique<SliderAttachment>(state, "release", release);
    cAttach = std::make_unique<SliderAttachment>(state, "cutoff", cutoff);
    qAttach = std::make_unique<SliderAttachment>(state, "resonance", resonance);
    wAttach = std::make_unique<SliderAttachment>(state, "wave", wave);
    lAttach = std::make_unique<SliderAttachment>(state, "level", level);

    const juce::StringArray categories { "Surprise Me", "Lead", "Pad", "Bass", "Bell", "Pluck",
                                         "Kick", "Snare", "Keys", "Atmosphere", "Arpeggio", "FX" };
    for (int i = 0; i < categories.size(); ++i)
        pumpCategory.addItem(categories[i], i + 1);
    pumpCategory.setSelectedId(1);
    pumpCategory.setColour(juce::ComboBox::backgroundColourId, c(0xff092116));
    pumpCategory.setColour(juce::ComboBox::textColourId, c(textMain));
    pumpCategory.setColour(juce::ComboBox::outlineColourId, c(0xff8d7133));
    pumpCategory.setColour(juce::ComboBox::arrowColourId, c(gold));
    addAndMakeVisible(pumpCategory);

    pumpGenerate.setColour(juce::TextButton::textColourOffId, c(goldLight));
    pumpGenerate.setColour(juce::TextButton::textColourOnId, c(goldLight));
    pumpGenerate.setEnabled(false); // UI preview only; intelligent sound engine is a later phase.
    pumpGenerate.setTooltip("PUMP IT sound-generation engine will be implemented in the next development phase.");
    addAndMakeVisible(pumpGenerate);
    pumpStatus.setText("INTELLIGENT GENERATOR ENGINE  ·  NEXT DEVELOPMENT PHASE",
                       juce::dontSendNotification);
    pumpStatus.setJustificationType(juce::Justification::centred);
    pumpStatus.setColour(juce::Label::textColourId, c(mint));
    pumpStatus.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    addAndMakeVisible(pumpStatus);

    for (auto* b : { &saveButton, &loadButton })
    {
        b->setColour(juce::TextButton::textColourOffId, c(goldLight));
        b->setColour(juce::TextButton::textColourOnId, c(goldLight));
        addAndMakeVisible(*b);
    }
    saveButton.onClick = [this] { savePreset(); };
    loadButton.onClick = [this] { loadPreset(); };

    setPage(Page::synth);
}

StormAudioProcessorEditor::~StormAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
    attack.setLookAndFeel(nullptr); decay.setLookAndFeel(nullptr);
    sustain.setLookAndFeel(nullptr); release.setLookAndFeel(nullptr);
    cutoff.setLookAndFeel(nullptr); resonance.setLookAndFeel(nullptr);
    wave.setLookAndFeel(nullptr); level.setLookAndFeel(nullptr);
}

void StormAudioProcessorEditor::styleTab(juce::TextButton& button)
{
    button.setClickingTogglesState(true);
    button.setColour(juce::TextButton::textColourOffId, c(textMute));
    button.setColour(juce::TextButton::textColourOnId, c(goldLight));
}

void StormAudioProcessorEditor::styleSlider(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 82, 21);
    s.setColour(juce::Slider::textBoxTextColourId, c(textMain));
    s.setColour(juce::Slider::textBoxBackgroundColourId, c(0xff07170f));
    s.setColour(juce::Slider::textBoxOutlineColourId, c(0xff315b43));
    s.setLookAndFeel(&lookAndFeel);
    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    l.setColour(juce::Label::textColourId, c(gold));
    addAndMakeVisible(s);
    addAndMakeVisible(l);
}

void StormAudioProcessorEditor::setPage(Page page)
{
    currentPage = page;
    synthTab.setToggleState(page == Page::synth, juce::dontSendNotification);
    modulationTab.setToggleState(page == Page::modulation, juce::dontSendNotification);
    effectsTab.setToggleState(page == Page::effects, juce::dontSendNotification);
    pumpTab.setToggleState(page == Page::pumpIt, juce::dontSendNotification);
    presetsTab.setToggleState(page == Page::presets, juce::dontSendNotification);

    switch (page)
    {
        case Page::synth:
            pageTitleLabel.setText("SYNTH ENGINE", juce::dontSendNotification);
            pageSubtitleLabel.setText("Oscillators, tone shaping and amplifier envelope", juce::dontSendNotification); break;
        case Page::modulation:
            pageTitleLabel.setText("MODULATION", juce::dontSendNotification);
            pageSubtitleLabel.setText("LFOs, envelopes and modulation routing  ·  visual layout preview", juce::dontSendNotification); break;
        case Page::effects:
            pageTitleLabel.setText("EFFECTS RACK", juce::dontSendNotification);
            pageSubtitleLabel.setText("A creative signal chain for shaping the STORM sound  ·  visual layout preview", juce::dontSendNotification); break;
        case Page::pumpIt:
            pageTitleLabel.setText("PUMP IT", juce::dontSendNotification);
            pageSubtitleLabel.setText("Intelligent sound generation  ·  category-aware generator layout", juce::dontSendNotification); break;
        case Page::presets:
            pageTitleLabel.setText("PRESET LIBRARY", juce::dontSendNotification);
            pageSubtitleLabel.setText("Save and load STORM presets in the .rlt format", juce::dontSendNotification); break;
    }
    updatePageVisibility();
    repaint();
}

void StormAudioProcessorEditor::updatePageVisibility()
{
    const bool synthPage = currentPage == Page::synth;
    juce::Component* synthControls[] = { &attack, &decay, &sustain, &release,
        &cutoff, &resonance, &wave, &level, &attackLabel, &decayLabel, &sustainLabel,
        &releaseLabel, &cutoffLabel, &resonanceLabel, &waveLabel, &levelLabel };
    for (auto* component : synthControls)
        component->setVisible(synthPage);

    const bool pumpPage = currentPage == Page::pumpIt;
    pumpCategory.setVisible(pumpPage);
    pumpGenerate.setVisible(pumpPage);
    pumpStatus.setVisible(pumpPage);
    const bool presetPage = currentPage == Page::presets;
    saveButton.setVisible(presetPage);
    loadButton.setVisible(presetPage);
}

void StormAudioProcessorEditor::drawPanel(juce::Graphics& g, juce::Rectangle<float> area,
                                           const juce::String& heading, const juce::String& sub) const
{
    juce::ColourGradient fill(c(panelHi), area.getTopLeft(), c(0xff091b12), area.getBottomRight(), false);
    g.setGradientFill(fill);
    g.fillRoundedRectangle(area, 13.0f);
    g.setColour(c(0x5537a875));
    g.drawRoundedRectangle(area, 13.0f, 1.0f);
    g.setColour(c(gold));
    g.fillRoundedRectangle(area.getX() + 17.0f, area.getY() + 17.0f, 3.0f, 17.0f, 1.5f);
    g.setColour(c(textMain));
    g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    g.drawText(heading, area.getX() + 29.0f, area.getY() + 13.0f, area.getWidth() - 42.0f, 23.0f,
               juce::Justification::centredLeft);
    if (sub.isNotEmpty())
    {
        g.setColour(c(textMute));
        g.setFont(juce::Font(juce::FontOptions(9.5f)));
        g.drawText(sub, area.getX() + 29.0f, area.getY() + 36.0f, area.getWidth() - 42.0f, 18.0f,
                   juce::Justification::centredLeft);
    }
}

void StormAudioProcessorEditor::drawWaveform(juce::Graphics& g, juce::Rectangle<float> area, int mode) const
{
    g.setColour(c(0xff07170f));
    g.fillRoundedRectangle(area, 7.0f);
    g.setColour(c(0x334f9c70));
    for (int i = 1; i < 4; ++i)
        g.drawHorizontalLine(static_cast<int>(area.getY() + area.getHeight() * i / 4.0f), area.getX(), area.getRight());
    g.drawVerticalLine(static_cast<int>(area.getCentreX()), area.getY(), area.getBottom());
    juce::Path path;
    for (int i = 0; i <= 240; ++i)
    {
        const float t = static_cast<float>(i) / 240.0f;
        float v = std::sin(t * juce::MathConstants<float>::twoPi * (mode == 2 ? 4.0f : 2.0f));
        if (mode == 1) v = 1.0f - 4.0f * std::abs(t - 0.5f);
        if (mode == 2) v = std::sin(t * juce::MathConstants<float>::twoPi * 3.0f) * std::sin(t * juce::MathConstants<float>::twoPi * 0.5f);
        const float px = area.getX() + t * area.getWidth();
        const float py = area.getCentreY() - v * area.getHeight() * 0.34f;
        if (i == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
    }
    g.setColour(c(0x443fd995));
    g.strokePath(path, juce::PathStrokeType(5.5f));
    g.setColour(c(mint));
    g.strokePath(path, juce::PathStrokeType(1.7f));
}

void StormAudioProcessorEditor::drawLfo(juce::Graphics& g, juce::Rectangle<float> area) const
{
    g.setColour(c(0xff07170f));
    g.fillRoundedRectangle(area, 8.0f);
    juce::Path path;
    for (int i = 0; i <= 160; ++i)
    {
        const float t = static_cast<float>(i) / 160.0f;
        const float x = area.getX() + t * area.getWidth();
        const float y = area.getCentreY() - std::sin(t * juce::MathConstants<float>::twoPi * 2.0f) * area.getHeight() * 0.32f;
        if (i == 0) path.startNewSubPath(x, y); else path.lineTo(x, y);
    }
    g.setColour(c(0x553fd995)); g.strokePath(path, juce::PathStrokeType(5.0f));
    g.setColour(c(mint)); g.strokePath(path, juce::PathStrokeType(1.6f));
}

void StormAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    juce::ColourGradient background(c(0xff123d29), bounds.getTopLeft(), c(bg0), bounds.getBottomRight(), false);
    g.setGradientFill(background);
    g.fillAll();

    auto frame = bounds.reduced(12.0f);
    g.setColour(c(0xffb58b3d));
    g.drawRoundedRectangle(frame, 17.0f, 1.2f);
    drawGlow(g, { 24.0f, 12.0f, 440.0f, 160.0f }, c(emerald), 0.12f);

    auto header = juce::Rectangle<float>(28.0f, 18.0f, bounds.getWidth() - 56.0f, 104.0f);
    g.setColour(c(0x77071910)); g.fillRoundedRectangle(header, 12.0f);
    g.setColour(c(0x663a8059)); g.drawRoundedRectangle(header, 12.0f, 1.0f);

    const float left = 28.0f;
    const float top = 145.0f;
    const float width = bounds.getWidth() - 56.0f;
    const float height = bounds.getHeight() - top - 34.0f;
    auto content = juce::Rectangle<float>(left, top, width, height);

    if (currentPage == Page::synth)
    {
        const float gap = 14.0f;
        const float colW = (content.getWidth() - gap * 2.0f) / 3.0f;
        auto osc1 = juce::Rectangle<float>(content.getX(), content.getY(), colW, 285.0f);
        auto osc2 = osc1.translated(colW + gap, 0.0f);
        auto osc3 = osc2.translated(colW + gap, 0.0f);
        drawPanel(g, osc1, "OSCILLATOR  01", "MAIN VOICE  ·  ACTIVE PARAMETERS");
        drawPanel(g, osc2, "OSCILLATOR  02", "WAVETABLE LAYER  ·  ENGINE PHASE 2");
        drawPanel(g, osc3, "OSCILLATOR  03", "FM / HARMONIC LAYER  ·  ENGINE PHASE 2");
        drawWaveform(g, osc1.withTrimmedTop(68.0f).reduced(18.0f, 0.0f).withHeight(142.0f), 0);
        drawWaveform(g, osc2.withTrimmedTop(68.0f).reduced(18.0f, 0.0f).withHeight(142.0f), 1);
        drawWaveform(g, osc3.withTrimmedTop(68.0f).reduced(18.0f, 0.0f).withHeight(142.0f), 2);
        g.setColour(c(gold)); g.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
        g.drawText("SINE / SAW / PULSE / TRIANGLE", osc1.withTrimmedTop(224.0f).reduced(14.0f, 0.0f).toNearestInt(), juce::Justification::centred);
        g.setColour(c(textMute));
        g.drawText("VISUAL PREVIEW", osc2.withTrimmedTop(224.0f).reduced(14.0f, 0.0f).toNearestInt(), juce::Justification::centred);
        g.drawText("VISUAL PREVIEW", osc3.withTrimmedTop(224.0f).reduced(14.0f, 0.0f).toNearestInt(), juce::Justification::centred);

        const float lowerY = content.getY() + 301.0f;
        auto envPanel = juce::Rectangle<float>(content.getX(), lowerY, content.getWidth() * 0.53f, content.getHeight() - 301.0f);
        auto filterPanel = juce::Rectangle<float>(envPanel.getRight() + gap, lowerY,
                                                  content.getRight() - envPanel.getRight() - gap,
                                                  content.getHeight() - 301.0f);
        drawPanel(g, envPanel, "AMPLIFIER ENVELOPE", "SHAPE THE MOVEMENT OF YOUR SOUND");
        drawPanel(g, filterPanel, "FILTER & OUTPUT", "TONE / RESONANCE / MASTER LEVEL");
    }
    else if (currentPage == Page::modulation)
    {
        const float gap = 16.0f;
        auto leftPanel = content.withWidth(content.getWidth() * 0.59f - gap * 0.5f);
        auto rightPanel = content.withX(leftPanel.getRight() + gap).withWidth(content.getRight() - leftPanel.getRight() - gap);
        drawPanel(g, leftPanel, "LFO SHAPES", "LOW FREQUENCY OSCILLATORS  ·  VISUAL LAYOUT");
        drawPanel(g, rightPanel, "ENVELOPE GENERATORS", "MULTI-STAGE MODULATION  ·  VISUAL LAYOUT");
        for (int i = 0; i < 3; ++i)
        {
            auto box = juce::Rectangle<float>(leftPanel.getX() + 20.0f, leftPanel.getY() + 70.0f + i * 170.0f,
                                              leftPanel.getWidth() - 40.0f, 125.0f);
            g.setColour(c(gold)); g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.drawText(juce::String("LFO 0") + juce::String(i + 1), box.getX(), box.getY() - 20.0f, 100.0f, 18.0f, juce::Justification::centredLeft);
            drawLfo(g, box);
        }
        for (int i = 0; i < 3; ++i)
        {
            auto box = juce::Rectangle<float>(rightPanel.getX() + 20.0f, rightPanel.getY() + 80.0f + i * 170.0f,
                                              rightPanel.getWidth() - 40.0f, 125.0f);
            g.setColour(c(0xff07170f)); g.fillRoundedRectangle(box, 8.0f);
            juce::Path env; env.startNewSubPath(box.getX() + 10.0f, box.getBottom() - 12.0f);
            env.lineTo(box.getX() + box.getWidth() * 0.22f, box.getY() + 12.0f);
            env.lineTo(box.getX() + box.getWidth() * 0.58f, box.getY() + box.getHeight() * 0.45f);
            env.lineTo(box.getRight() - 10.0f, box.getY() + box.getHeight() * 0.45f);
            g.setColour(c(mint)); g.strokePath(env, juce::PathStrokeType(2.0f));
            g.setColour(c(gold)); g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.drawText(juce::String("ENV 0") + juce::String(i + 1), box.getX(), box.getY() - 20.0f, 100.0f, 18.0f, juce::Justification::centredLeft);
        }
    }
    else if (currentPage == Page::effects)
    {
        const juce::StringArray names { "REVERB", "DELAY", "CHORUS", "PHASER", "DISTORTION", "COMPRESSOR", "EQUALIZER", "LIMITER" };
        const int cols = 4;
        const float gap = 15.0f;
        const float cardW = (content.getWidth() - gap * (cols - 1)) / cols;
        const float cardH = (content.getHeight() - gap) / 2.0f;
        for (int i = 0; i < names.size(); ++i)
        {
            const int col = i % cols, row = i / cols;
            auto card = juce::Rectangle<float>(content.getX() + col * (cardW + gap),
                                               content.getY() + row * (cardH + gap), cardW, cardH);
            drawPanel(g, card, names[i], "STORM CREATIVE EFFECT");
            auto dial = juce::Rectangle<float>(card.getCentreX() - 34.0f, card.getY() + 83.0f, 68.0f, 68.0f);
            drawGlow(g, dial.expanded(12.0f), c(gold), 0.10f);
            g.setColour(c(0xff0a1a11)); g.fillEllipse(dial);
            g.setColour(c(gold)); g.drawEllipse(dial, 1.5f);
            juce::Path arc; arc.addCentredArc(dial.getCentreX(), dial.getCentreY(), 25.0f, 25.0f, 0.0f, -2.3f, 1.7f, true);
            g.setColour(c(mint)); g.strokePath(arc, juce::PathStrokeType(3.0f));
            g.setColour(c(textMute)); g.setFont(juce::Font(juce::FontOptions(9.0f)));
            g.drawText("ENGINE MODULE · PLANNED", card.withTrimmedTop(card.getHeight() - 40.0f).toNearestInt(), juce::Justification::centred);
        }
    }
    else if (currentPage == Page::pumpIt)
    {
        auto hero = content.withHeight(content.getHeight() * 0.62f).reduced(6.0f);
        juce::ColourGradient heroFill(c(0xff15583b), hero.getTopLeft(), c(0xff071a11), hero.getBottomRight(), false);
        g.setGradientFill(heroFill); g.fillRoundedRectangle(hero, 18.0f);
        g.setColour(c(0x887d9f58)); g.drawRoundedRectangle(hero, 18.0f, 1.2f);
        drawGlow(g, { hero.getCentreX() - 260.0f, hero.getY() + 30.0f, 520.0f, 360.0f }, c(gold), 0.13f);
        g.setColour(c(goldLight)); g.setFont(juce::Font(juce::FontOptions(48.0f, juce::Font::bold)));
        g.drawText("PUMP IT", hero.withY(hero.getY() + 70.0f).withHeight(70.0f).toNearestInt(), juce::Justification::centred);
        g.setColour(c(mint)); g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
        g.drawText("INTELLIGENT SOUND GENERATOR", hero.withY(hero.getY() + 145.0f).withHeight(28.0f).toNearestInt(), juce::Justification::centred);
        g.setColour(c(textMute)); g.setFont(juce::Font(juce::FontOptions(11.0f)));
        g.drawText("Create a new identity for every sound — Lead, Pad, Bass, Bell, Kick, Snare and more.",
                   hero.withY(hero.getY() + 185.0f).withHeight(30.0f).toNearestInt(), juce::Justification::centred);

        const float tileY = hero.getBottom() + 20.0f;
        const float tileGap = 12.0f;
        const float tileW = (content.getWidth() - tileGap * 5.0f) / 6.0f;
        const juce::StringArray types { "LEAD", "PAD", "BASS", "BELL", "KICK", "SNARE" };
        for (int i = 0; i < types.size(); ++i)
        {
            auto tile = juce::Rectangle<float>(content.getX() + i * (tileW + tileGap), tileY, tileW, 92.0f);
            g.setColour(c(panel)); g.fillRoundedRectangle(tile, 9.0f);
            g.setColour(c(0x6679a94e)); g.drawRoundedRectangle(tile, 9.0f, 1.0f);
            g.setColour(c(gold)); g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.drawText(types[i], tile.toNearestInt(), juce::Justification::centred);
        }
    }
    else if (currentPage == Page::presets)
    {
        auto library = content.withWidth(content.getWidth() * 0.68f - 8.0f);
        auto details = content.withX(library.getRight() + 16.0f).withWidth(content.getRight() - library.getRight() - 16.0f);
        drawPanel(g, library, "FACTORY LIBRARY", "PRESET BROWSER  ·  .RLT FORMAT");
        drawPanel(g, details, "PRESET DETAILS", "CURRENT PATCH INFORMATION");
        const juce::StringArray rows { "INIT STORM", "EMERALD MOTION", "GOLDEN HORIZON", "NIGHT DRIVE", "DEEP CURRENT", "CRYSTAL SIGNAL" };
        for (int i = 0; i < rows.size(); ++i)
        {
            auto row = juce::Rectangle<float>(library.getX() + 20.0f, library.getY() + 68.0f + i * 58.0f,
                                              library.getWidth() - 40.0f, 43.0f);
            g.setColour(i == 0 ? c(0xff174b32) : c(0xff0a1d13)); g.fillRoundedRectangle(row, 7.0f);
            g.setColour(i == 0 ? c(gold) : c(0x443b7552)); g.drawRoundedRectangle(row, 7.0f, 1.0f);
            g.setColour(c(textMain)); g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
            g.drawText(rows[i], row.reduced(13.0f, 0.0f).toNearestInt(), juce::Justification::centredLeft);
        }
        g.setColour(c(gold)); g.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
        g.drawText("INIT STORM", details.getX() + 22.0f, details.getY() + 76.0f, details.getWidth() - 44.0f, 24.0f, juce::Justification::centredLeft);
        g.setColour(c(textMute)); g.setFont(juce::Font(juce::FontOptions(10.0f)));
        g.drawFittedText("A clean starting point for building a new sound. Save your own patches as .rlt files.",
                          juce::Rectangle<int>(static_cast<int>(details.getX() + 22.0f), static_cast<int>(details.getY() + 112.0f),
                                               static_cast<int>(details.getWidth() - 44.0f), 90),
                          juce::Justification::topLeft, 4);
    }

    g.setColour(c(0x664c966c));
    g.drawHorizontalLine(static_cast<int>(bounds.getBottom() - 24.0f), 28.0f, bounds.getRight() - 28.0f);
    g.setColour(c(textMute)); g.setFont(juce::Font(juce::FontOptions(9.0f)));
    g.drawText("STORM  ·  INTERFACE BUILD 01  ·  AUDIO ENGINE EXPANSION IN PROGRESS",
               30, static_cast<int>(bounds.getBottom() - 21.0f), static_cast<int>(bounds.getWidth() - 60.0f), 13,
               juce::Justification::centredLeft);
}

void StormAudioProcessorEditor::resized()
{
    auto b = getLocalBounds();
    brandLabel.setBounds(42, 28, 220, 44);
    taglineLabel.setBounds(45, 72, 400, 18);
    const int navY = 46;
    const int navW = 128;
    const int navGap = 9;
    const int navStart = b.getWidth() - (navW * 5 + navGap * 4) - 42;
    synthTab.setBounds(navStart, navY, navW, 42);
    modulationTab.setBounds(navStart + (navW + navGap), navY, navW + 22, 42);
    effectsTab.setBounds(navStart + (navW + navGap) * 2 + 22, navY, navW, 42);
    pumpTab.setBounds(navStart + (navW + navGap) * 3 + 22, navY, navW, 42);
    presetsTab.setBounds(navStart + (navW + navGap) * 4 + 22, navY, navW, 42);

    pageTitleLabel.setBounds(38, 153, 400, 30);
    pageSubtitleLabel.setBounds(40, 184, 700, 20);

    const int contentTop = 218;
    if (currentPage == Page::synth)
    {
        const int gap = 14;
        const int knobW = juce::jmin(110, (b.getWidth() - 300) / 8);
        const int knobH = 116;
        // Four ADSR controls sit in the lower-left panel.
        const int envX = 48;
        const int envY = contentTop + 385;
        juce::Slider* envSliders[] = { &attack, &decay, &sustain, &release };
        juce::Label* envLabels[] = { &attackLabel, &decayLabel, &sustainLabel, &releaseLabel };
        const int envPanelWidth = static_cast<int>((b.getWidth() - 56) * 0.53f);
        const int envGap = juce::jmax(8, (envPanelWidth - 48 - knobW * 4) / 3);
        for (int i = 0; i < 4; ++i)
        {
            const int x = envX + i * (knobW + envGap);
            envLabels[i]->setBounds(x - 5, envY, knobW + 10, 18);
            envSliders[i]->setBounds(x, envY + 17, knobW, knobH);
        }
        // Filter, resonance and output controls sit in the lower-right panel.
        juce::Slider* toneSliders[] = { &cutoff, &resonance, &wave, &level };
        juce::Label* toneLabels[] = { &cutoffLabel, &resonanceLabel, &waveLabel, &levelLabel };
        const int toneX = 28 + envPanelWidth + 14 + 16;
        const int toneY = envY;
        const int toneGap = juce::jmax(8, (b.getWidth() - 28 - toneX - 48 - knobW * 4) / 3);
        for (int i = 0; i < 4; ++i)
        {
            const int x = toneX + i * (knobW + toneGap);
            toneLabels[i]->setBounds(x - 5, toneY, knobW + 10, 18);
            toneSliders[i]->setBounds(x, toneY + 17, knobW, knobH);
        }
    }
    else if (currentPage == Page::pumpIt)
    {
        const int centreX = b.getWidth() / 2;
        pumpCategory.setBounds(centreX - 170, contentTop + 275, 340, 42);
        pumpGenerate.setBounds(centreX - 125, contentTop + 335, 250, 58);
        pumpStatus.setBounds(centreX - 420, contentTop + 405, 840, 24);
    }
    else if (currentPage == Page::presets)
    {
        saveButton.setBounds(b.getWidth() - 390, b.getHeight() - 86, 160, 42);
        loadButton.setBounds(b.getWidth() - 212, b.getHeight() - 86, 170, 42);
    }
}

void StormAudioProcessorEditor::savePreset()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Save STORM preset", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory), "*.rlt");
    chooser->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) processor.savePreset(file.withFileExtension("rlt"));
        });
}

void StormAudioProcessorEditor::loadPreset()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Load STORM preset", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory), "*.rlt");
    chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (file.existsAsFile()) processor.loadPreset(file);
        });
}
