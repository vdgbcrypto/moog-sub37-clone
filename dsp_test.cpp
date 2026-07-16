// Offline DSP test: instantiate Sub37Clone, fire MIDI note-on, measure RMS decay.
#include "Source/PluginProcessor.h"
#include <iostream>
#include <cmath>
#include <vector>

int main()
{
    Sub37CloneAudioProcessor p;
    const double sr = 44100.0;
    p.prepareToPlay(sr, 512);

    juce::AudioBuffer<float> buf(2, 512);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 57, 1.0f), 0); // A3

    const int blocks = 60;
    std::vector<double> rms;
    for (int b = 0; b < blocks; ++b)
    {
        midi.clear();
        if (b == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 57, 1.0f), 0); // A3
        if (b == 10) midi.addEvent(juce::MidiMessage::noteOff(1, 57, 1.0f), 0); // release
        buf.clear();
        p.processBlock(buf, midi);
        double sum = 0;
        for (int i = 0; i < buf.getNumSamples(); ++i)
            sum += buf.getSample(0, i) * buf.getSample(0, i);
        rms.push_back(std::sqrt(sum / buf.getNumSamples()));
    }

    std::cout << "Sub37 scaffold: note-on -> note-off(R) -> RMS per block (512 @44.1k)\n";
    for (size_t i = 0; i < rms.size(); ++i)
        if (rms[i] > 1e-3) std::cout << "  blk " << i << " rms=" << rms[i] << "\n";
    // sanity: audible on attack, holds at sustain after decay, decays to ~0 after release
    const double peak = rms.front();
    const double sus  = rms[20];                       // mid-sustain region
    const double tail = rms.back();                    // post-release
    const bool ok = (peak > 1e-2) && (sus > 0.1) && (tail < 0.02);
    std::cout << (ok ? "PASS" : "FAIL") << " peak=" << peak << " sustain=" << sus
              << " tail=" << tail << "\n";
    return ok ? 0 : 1;
}
