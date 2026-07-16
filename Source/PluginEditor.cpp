#include "PluginEditor.h"
#include "PluginProcessor.h"

Sub37CloneAudioProcessorEditor::Sub37CloneAudioProcessorEditor(Sub37CloneAudioProcessor& p)
    : AudioProcessorEditor(&p), proc(p)
{
    setSize(720, 420);
    lTitle.setText("Sub37 Clone - Scaffold", juce::dontSendNotification);
    lTitle.setFont(juce::Font(16.0f, juce::Font::bold));
    lTitle.setColour(juce::Label::textColourId, juce::Colours::orange);
    addAndMakeVisible(lTitle);

    auto mk = [&](juce::Slider& s, const juce::String& id, const juce::String& lbl,
                  std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>& a)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
        s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffcc5500));
        addAndMakeVisible(s);
        a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            proc.getApvts(), id, s);
    };
    mk(sOsc1Wave, "OSC1_WAVE", "Osc1", aOsc1Wave);
    mk(sOsc2Wave, "OSC2_WAVE", "Osc2", aOsc2Wave);
    mk(sOsc2Detune, "OSC2_DETUNE", "Detune", aOsc2Detune);
    mk(sMix, "MIX", "Mix", aMix);
    mk(sCutoff, "CUTOFF", "Cutoff", aCutoff);
    mk(sResonance, "RESONANCE", "Reso", aResonance);
    mk(sEnvAmt, "ENV_AMT", "EnvAmt", aEnvAmt);
    mk(sA, "A", "Atk", aA);
    mk(sD, "D", "Dec", aD);
    mk(sS, "S", "Sus", aS);
    mk(sR, "R", "Rel", aR);
}

Sub37CloneAudioProcessorEditor::~Sub37CloneAudioProcessorEditor() = default;

void Sub37CloneAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a1a)); // panel #1A1A1A (Sub37 spec)
    g.setColour(juce::Colour(0xffcc5500));
    g.drawRect(getLocalBounds().reduced(2), 1);
}

void Sub37CloneAudioProcessorEditor::resized()
{
    lTitle.setBounds(10, 8, 300, 22);
    const int cols = 5, x0 = 20, y0 = 50, w = 130, h = 130;
    juce::Slider* arr[10] = { &sOsc1Wave, &sOsc2Wave, &sOsc2Detune, &sMix, &sCutoff,
                              &sResonance, &sEnvAmt, &sA, &sD, &sS };
    for (int i = 0; i < 10; ++i)
    {
        const int c = i % cols, r = i / cols;
        arr[i]->setBounds(x0 + c * w, y0 + r * h, w - 10, h - 20);
    }
    sR.setBounds(x0 + 4 * w, y0 + 1 * h, w - 10, h - 20); // 11th in 2nd row
}
