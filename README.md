# Moog Sub37 Clone

JUCE 8 / C++ VST3 **synthesizer** — a software recreation of the *Subsequent 37*-style
paraphonic analog architecture (2-note, 2 VCOs, Moog ladder filter, ADSR + LFO, mixer,
arp/sequencer). Built with the Hermes VST Architect protocol: real MSVC compile + `dsp_test`
numerical verification.

> **Trademark notice:** This is an *independent* instrument inspired by the architecture of a famous
> hardware synth. It is **not** affiliated with, endorsed by, or a replica of any trademarked product.
> The brand mark, logos, and product names of the original hardware remain the property of their owner.
> This project uses an original name, logo, and panel design.

## Status

- [x] Repository + license scaffold
- [ ] DSP architecture spec (`docs/moog-sub37-dsp-spec.md`) — *research in progress*
- [ ] UI / panel layout spec (`docs/moog-sub37-ui-spec.md`) — *research in progress*
- [ ] JUCE 8 Source scaffold (`Source/`, `CMakeLists.txt`)

## Architecture (planned, per research)

- **Paraphonic 2-note** voice (duophonic behavior)
- **2 × VCO** (saw / square / triangle / sine, hard-sync, ring-mod, sub-osc)
- **Moog ladder LPF** — `juce::dsp::LadderFilter`, selectable 6/12/18/24 dB/oct, drive + self-osc
- **ADSR** (loopable) + **LFO** (multiple destinations, KB/ENV routing)
- **Mixer** (OSC1 / OSC2 / Noise / Ext) → **Filter** → **VCA** → out
- **Arp / 32-step sequencer**

## Build (Windows / MSVC)

```bat
:: Requires JUCE 8 at C:\JUCE and Visual Studio 2022+ (cl 14.x)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target MoogSub37Clone_VST3
```

Copy the resulting `.vst3` to your VST3 folder, e.g.:
`C:\Users\<user>\AppData\Local\Programs\Common\VST3`

## License

MIT — see [LICENSE](LICENSE).
