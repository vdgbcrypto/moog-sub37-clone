#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Sub37CloneAudioProcessor();
}

Sub37CloneAudioProcessor::Sub37CloneAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Out", juce::AudioChannelSet::stereo())),
      apvts(*this, nullptr, "PARAMS", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout
Sub37CloneAudioProcessor::createParameterLayout()
{
    // Waveform choice: 0=sine 1=saw 2=square 3=triangle (osc lambdas selected later)
    auto wave = [](const juce::String& n, float def)
    {
        return std::make_unique<juce::AudioParameterChoice>(
            n, n, juce::StringArray("Sine", "Saw", "Square", "Triangle"), (int)def);
    };
    return {
        wave("OSC1_WAVE", 1.0f),     // default saw (Moog-ish)
        wave("OSC2_WAVE", 1.0f),
        std::make_unique<juce::AudioParameterFloat>("OSC2_DETUNE",
            "OSC2 Detune", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.01f), 0.0f),
        std::make_unique<juce::AudioParameterFloat>("MIX",
            "Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f),
        std::make_unique<juce::AudioParameterFloat>("CUTOFF",
            "Cutoff", juce::NormalisableRange<float>(20.0f, 20000.0f, 0.1f, 0.3f), 1200.0f),
        std::make_unique<juce::AudioParameterFloat>("RESONANCE",
            "Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f),
        std::make_unique<juce::AudioParameterFloat>("ENV_AMT",
            "Env Amt", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.6f),
        std::make_unique<juce::AudioParameterFloat>("A",
            "Attack", juce::NormalisableRange<float>(1.0f, 2000.0f, 0.1f), 5.0f),
        std::make_unique<juce::AudioParameterFloat>("D",
            "Decay", juce::NormalisableRange<float>(1.0f, 4000.0f, 0.1f), 200.0f),
        std::make_unique<juce::AudioParameterFloat>("S",
            "Sustain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.7f),
        std::make_unique<juce::AudioParameterFloat>("R",
            "Release", juce::NormalisableRange<float>(1.0f, 5000.0f, 0.1f), 300.0f),
    };
}

void Sub37CloneAudioProcessor::prepareToPlay(double sr, int block)
{
    sampleRate.store(sr);
    juce::dsp::ProcessSpec spec{ sr, (juce::uint32)block, 2 };
    osc1.prepare(spec); osc2.prepare(spec);
    ladder.prepare(spec);
    vca.prepare(spec);
    ladder.setMode(juce::dsp::LadderFilterMode::LPF24);
    ladder.setCutoffFrequencyHz(1200.0f);
    ladder.setResonance(0.3f);
    vca.setGainLinear(1.0f);
    ampEnv.setSampleRate(sr);
    ampEnv.setParameters({ 0.005f, 0.2f, 0.7f, 0.3f });

    pOsc2Detune = apvts.getRawParameterValue("OSC2_DETUNE");
    pMix        = apvts.getRawParameterValue("MIX");
    pCutoff     = apvts.getRawParameterValue("CUTOFF");
    pResonance  = apvts.getRawParameterValue("RESONANCE");
    pEnvAmt     = apvts.getRawParameterValue("ENV_AMT");
    pA = apvts.getRawParameterValue("A"); pD = apvts.getRawParameterValue("D");
    pS = apvts.getRawParameterValue("S"); pR = apvts.getRawParameterValue("R");
}

void Sub37CloneAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                            juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    const int ch = getTotalNumOutputChannels();
    buffer.clear();

    // MIDI: monophonic last-note priority
    for (const auto& m : midi)
    {
        const auto msg = m.getMessage();
        if (msg.isNoteOn())
        {
            currentFreq = (float)juce::MidiMessage::getMidiNoteInHertz(msg.getNoteNumber());
            osc1.setFrequency(currentFreq, true);
            osc2.setFrequency(currentFreq * std::pow(2.0f, pOsc2Detune->load() / 12.0f), true);
            ampEnv.noteOn(); noteOn = true;
        }
        else if (msg.isNoteOff() || msg.isAllNotesOff())
        {
            ampEnv.noteOff(); noteOn = false;
        }
    }

    // per-block param pull (no per-sample atomic)
    const float mix = pMix->load();
    const float cutoffBase = pCutoff->load();
    const float envAmt = pEnvAmt->load();
    ladder.setResonance(pResonance->load());

    // ADSR params update (sr-independent smoothing inside ADSR)
    ampEnv.setParameters({ pA->load() / 1000.0f, pD->load() / 1000.0f,
                           pS->load(), pR->load() / 1000.0f });

    float o1 = 0.0f, o2 = 0.0f;
    float* c1 = &o1; float* c2 = &o2;
    for (int i = 0; i < n; ++i)
    {
        // filter envelope: cutoff modulated by ampEnv level
        const float env = ampEnv.getNextSample();
        const float cutoff = juce::jlimit(20.0f, 20000.0f,
                                          cutoffBase * (1.0f + envAmt * (env - 0.5f) * 2.0f));
        ladder.setCutoffFrequencyHz(cutoff);

        o1 = 0.0f; o2 = 0.0f;
        juce::dsp::AudioBlock<float> b1(&c1, 1, 1), b2(&c2, 1, 1);
        osc1.process(juce::dsp::ProcessContextReplacing<float>(b1));
        osc2.process(juce::dsp::ProcessContextReplacing<float>(b2));

        const float mixed = o1 * (1.0f - mix) + o2 * mix;
        const float sig = mixed * env; // VCA = ampEnv
        for (int c = 0; c < ch; ++c)
            buffer.setSample(c, i, sig * 0.8f);
    }
}

void Sub37CloneAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    juce::MemoryOutputStream s(dest, false);
    apvts.state.writeToStream(s);
}
void Sub37CloneAudioProcessor::setStateInformation(const void* data, int sz)
{
    auto tree = juce::ValueTree::readFromData(data, (size_t)sz);
    if (tree.isValid()) apvts.replaceState(tree);
}

juce::AudioProcessorEditor* Sub37CloneAudioProcessor::createEditor()
{
    return new Sub37CloneAudioProcessorEditor(*this);
}
