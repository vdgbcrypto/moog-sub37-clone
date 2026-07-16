#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
// Minimal playable scaffold for a Moog Subsequent 37-style paraphonic synth.
// Architecture (per research spec): 2 VCOs -> shared ladder filter -> VCA (ADSR).
// This scaffold is MONOPHONIC (1 voice) to validate the DSP chain. DUO/paraphony
// and full DAHDSR/LFO/arpeggiator come in later steps.
class Sub37CloneAudioProcessor : public juce::AudioProcessor
{
public:
    Sub37CloneAudioProcessor();
    ~Sub37CloneAudioProcessor() override = default;

    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    const juce::String getName() const override { return "Sub37 Clone"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;
    juce::AudioProcessorValueTreeState& getApvts() { return apvts; }

    // state save/restore
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

private:
    juce::dsp::Oscillator<float> osc1{ [](float x) { return std::sin(x); } };
    juce::dsp::Oscillator<float> osc2{ [](float x) { return std::sin(x); } };
    juce::dsp::LadderFilter<float> ladder;
    juce::dsp::Gain<float> vca;
    juce::ADSR ampEnv; // 4-stage; full DAHDSR custom later

    std::atomic<double> sampleRate{44100.0}; // prepareToPlay(msg) -> processBlock(audio)
    float currentFreq = 220.0f; // audio-thread-only, monophonic last-note
    bool noteOn = false;

    std::atomic<float>* pOsc2Detune = nullptr;
    std::atomic<float>* pMix        = nullptr;
    std::atomic<float>* pCutoff     = nullptr;
    std::atomic<float>* pResonance  = nullptr;
    std::atomic<float>* pEnvAmt     = nullptr;
    std::atomic<float>* pA = nullptr, *pD = nullptr, *pS = nullptr, *pR = nullptr;
};
