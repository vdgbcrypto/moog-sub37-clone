#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class Sub37CloneAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    Sub37CloneAudioProcessorEditor(Sub37CloneAudioProcessor&);
    ~Sub37CloneAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    Sub37CloneAudioProcessor& proc;
    juce::Slider sOsc1Wave, sOsc2Wave, sOsc2Detune, sMix, sCutoff, sResonance,
                 sEnvAmt, sA, sD, sS, sR;
    juce::Label lTitle;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        aOsc1Wave, aOsc2Wave, aOsc2Detune, aMix, aCutoff, aResonance,
        aEnvAmt, aA, aD, aS, aR;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Sub37CloneAudioProcessorEditor)
};
