# Moog Subsequent 37 — DSP / Synth Architecture Spec & JUCE 8 Clone Plan

**Author:** Research subagent (vdgbcrypto) · **Date:** 2026-07-16
**Scope:** Faithful VST3 clone of the Sub37 signal engine using JUCE 8 / C++.
**Sources:** Moog official site + Subsequent 37 User Manual (PDF), Sound on Sound review (Gordon Reid, Nov 2014), JUCE 8 master API docs. URLs at end.

---

## 1. Voice Architecture

- **Paraphonic, 2-note** synth (Moog calls it "2-note paraphonic"). Selectable **Monophonic** or **Duophonic** (DUO MODE). Not polyphonic.
- In DUO MODE each oscillator is played from an **independent note**: KB CTRL assigns OSC2 to **HI** (follows highest note, OSC1 lowest), **LO** (OSC2 lowest, OSC1 highest), or **OFF** (OSC2 drones; FREQUENCY range extended to ±3 octaves).
- Both voices run through **one shared signal path** (single ladder filter, single VCA). This is the defining paraphonic limitation: 2 pitches, 1 filter, 1 amp.
- **Note priority:** low / high / last — per-patch selectable. **Triggering:** single (legato, default) or multi-trigger (MULTI TRIG).
- 100% analog signal path; CVs (pitch, filter, VCA) are digitally generated then smoothed through analog LP filters ("virtually analogue").
- Audio output is **mono** (TS out + TRS headphone, headphone is duplicated mono). Clone can be mono or up-mix to stereo for the plugin shell.

**Clone implication:** Engine = 2 oscillator cores + 1 sub-osc + noise + ext/fb → 1 mixer → 1 ladder filter (+ MultiDrive) → 1 VCA. Voice allocator holds up to 2 active notes; DUO routes note A→OSC1, note B→OSC2 (per KB CTRL). Mono mode stacks both oscillators on the single note.

---

## 2. Oscillators

Two **Variable Waveshape** VCOs (continuous morph, not discrete waveform switching) + 1 fixed **square sub-oscillator** (-1 octave from OSC1) + pink noise + external/feedback.

| Parameter | Range / values | Source |
|---|---|---|
| Wave morph (WAVE) | continuous **triangle → sawtooth → square → narrow pulse** (no discrete steps) | Manual §OSC |
| Octave (feet) | **16' / 8' / 4' / 2'** (4 positions) | Manual §OSC |
| OSC2 FREQUENCY detune | **±7 semitones** about center (cent-based) | SOS review |
| BEAT FREQ (linear detune) | **±3.5 Hz** (constant Hz beating, 0 = center) | Manual / SOS |
| Fine tune | ±1 semitone (both osc) | Manual |
| Hard Sync | OSC2 phase locked to OSC1 (button) | Manual §HARD SYNC |
| KB RESET | oscillators restart cycle on each new note | Manual |
| Sub-osc | square wave, fixed -1 oct below OSC1, unmorphable | Manual §SUB OSC |
| Duo OFF FREQ range | ±3 octaves (extended) | Manual §KB CTRL |
| OSC calibration range | 22 Hz – 6.8 kHz (note 18–116 at 8') | Moog spec sheet |
| Glide (portamento) | TIME knob; type **LCR / LCT / EXP**; assign to OSC1/OSC2/Both; GATED; LEGATO | Manual §GLIDE |

**Waveform morph math (clone):** map a single 0..1 "wave" param to a blend. Practical approach:
- 0.00–0.33: triangle→saw (`fast math` or additive harmonic series)
- 0.33–0.66: saw→square (band-limited square = sum of odd harmonics)
- 0.66–1.00: square→narrow pulse (vary pulse width down to ~10%)
Use **band-limited** wavetables (minBLEP / PolyBLEP) to avoid aliasing. JUCE `dsp::Oscillator` takes a user function f(x) on (-π..π); for morph, regenerate the function or crossfade two Oscillators per voice.

---

## 3. Mixer

5 inputs summed: **OSC1, OSC2, SUB, NOISE, FDBK/EXT IN**. Each has level knob (0 = off → 10 = max) + mute.

| Input | Overdrive behavior | Notes |
|---|---|---|
| OSC1 / OSC2 / SUB / NOISE | level **>5** pushes filter input into gentle distortion; ≤5 clean | Manual §MIXER |
| FDBK / EXT IN | when nothing plugged into EXT IN, **feeds mixer output back into mixer input** (resonant feedback; can get loud/chaotic) | Manual §FDBK |

The Subsequent 37 mixer has **double the headroom** of the Sub 37 Tribute (cleaner tones possible).
**Clone:** simple weighted sum. Feedback = `mixOut * fbAmount` added back (one-pole lag + clamp to avoid blowup). Level knob 0..10 → gain 0..~1.2 (with >5 going into soft saturator before filter).

---

## 4. Filter — Moog Ladder Low-Pass

Single **Moog transistor-ladder** low-pass. Selectable slope: **6 / 12 / 18 / 24 dB/oct** (1/2/3/4-pole). All slopes self-oscillate at high resonance.

| Parameter | Range / values | Source |
|---|---|---|
| Cutoff (CUTOFF) | **20 Hz – 20 kHz** | Manual §FILTER |
| Resonance | knob 0–10; **>7 self-oscillates**; JUCE resonance 0..1 | Manual |
| Slope | 6 / 12 / 18 / 24 dB/oct (button, real-time) | Manual §SLOPE |
| EG AMOUNT (filter env → cutoff) | bipolar ± (cutoff mod depth) | Manual |
| KB TRACK | 0 → 1:1 (at 12 o'clock, centered C3/MIDI 48) → **2:1** max | Manual §KB TRACK |
| MultiDrive | distortion between "tube-like" warmth and hard clipping; drives OTA+FET stages between filter and amp | Manual §MULTIDRIVE |

**Clone mapping:** `juce::dsp::LadderFilter<float>` (see §8). Set `setMode()` per slope:
- 6 dB/oct → **LPF12** (JUCE's 12 dB is 2-pole; there is **no 6 dB mode** in LadderFilter — see note below)
- 12 dB/oct → **LPF12**
- 18 dB/oct → **LPF24** but with reduced pole count / or cascade — JUCE has no native 18 dB mode
- 24 dB/oct → **LPF24**

> **JUCE gap:** `LadderFilter` only exposes `LPF12 / HPF12 / BPF12 / LPF24 / HPF24 / BPF24 / BSF12 / BSF24` (see §8). The 6 dB and 18 dB slopes of the real Sub37 are **not** direct modes. Options: (a) approximate 6 dB with a `StateVariableFilter` 1-pole LP; (b) for 18 dB, run LPF24 with a reduced effective resonance or blend LPF12+extra pole; or chain. Document this as a known fidelity trade-off. MultiDrive = custom `dsp::WaveShaper` (asymmetric tanh → hard clip) placed pre/post filter.

---

## 5. Envelopes & LFO

### 5.1 Envelopes — two DAHDSR, looping
Two contour generators: **Filter EG** and **Amp (VCA) EG**. Six stages: **Delay, Attack, Hold, Decay, Sustain, Release** (DAHDSR). Knob Shift exposes D/H/VelAmt/KBTrack.

| Stage | Range | Notes |
|---|---|---|
| Attack / Decay / Release | **1 ms – 10 s** (Decay measured up to ~20 s on hardware) | Manual / SOS |
| Hold | 0 – 10 s | KNOB SHIFT |
| Delay | 0 – 10 s (Amp EG delay only works while LOOP ON) | Manual |
| Sustain | 0–100% (level, not time) | Manual |
| KB Track (env times) | 0 – 2:1, 1:1 at 12 o'clock (shortens times up keyboard) | Manual |
| Vel Amount | 0–100% | Manual |
| Attack curve | linear **or exponential**, independently per EG | SOS |
| Modes | single/multi trigger, RESET (start from 0), SYNC (to clock div), **LOOP** (DAHDR loops; Sustain = D/R breakpoint → multistage LFO), LATCH ON (hold at sustain) | Manual/SOS |

### 5.2 LFO / Modulation — two mod busses
Each MOD bus has an LFO + a source select + destination + depth.

| LFO property | Range / values | Source |
|---|---|---|
| Waveforms | **triangle, square, saw, ramp (rev saw), S&H** | Manual/SOS |
| Rate (LO range) | **0.1 Hz – 100 Hz** | Manual/SOS |
| Rate (HI range, ×10) | **1 Hz – 1000 Hz** (audio-rate FM/ring-mod) | Manual/SOS |
| KB RESET | restart cycle per note | Manual |
| SYNC | to internal/MIDI clock (clock divisions) | Manual |
| Pitch AMT | bipolar, OSC1/OSC2/Both | Manual |
| Filter AMT | bipolar cutoff mod | Manual |
| MOD AMT / MOD DEST | bipolar; dest = LFO rate(other), VCA, OSC1 wave, OSC2 wave, both wave, noise lvl, EG time, +83 programmable | Manual/SOS |
| Extra sources | 10 programmable sources (incl. Filter EG/PGM) | SOS |

**Clone mapping:** LFO = `dsp::Oscillator` (or `dsp::Phase`+lookup) with 5 waveform functions + S&H (random + sample/hold). Envelopes = **custom DAHDSR** (JUCE `dsp::ADSR` is only 4-stage ADSR — insufficient). Implement DAHDSR state machine with linear/exp attack, loop, sync, latch. See §8.

---

## 6. Arpeggiator / Sequencer

- **Arpeggiator:** ON/LATCH, RATE 2–280 BPM, SYNC to MIDI/internal clock, RANGE -2..+2 oct, BACK/FORTH, INVERT, patterns **UP / DOWN / UP-DOWN / ORDER / RANDOM**.
- **Step Sequencer:** 1–**64 steps**, per-patch, recordable; rests, ties, ratchet (1×–8×), rotate, skip, per-step SEQ MOD (bipolar -100%..+100% via mod wheel), 2-note steps in DUO mode. Transpose modes: First Note / Middle C.
- These are performance/sequencing features, not part of the per-voice DSP tone path — implement as a **note generator / transport** layer above the synth voice allocator.

---

## 7. Concrete Clone-Plan Numbers (summary table)

| Block | Parameter | Min | Max | Unit | JUCE type |
|---|---|---|---|---|---|
| OSC | wave morph | 0 | 1 | norm | `dsp::Oscillator` fn |
| OSC | octave | 16' | 2' | feet | pitch ratio |
| OSC2 | detune (cents) | -700 | +700 | cents | freq mult |
| OSC2 | beat freq | -3.5 | +3.5 | Hz | freq add |
| OSC | hard sync | off | on | bool | phase reset |
| MIX | OSC1/2/SUB/NOISE/FB level | 0 | 10 | knob | gain |
| MIX | feedback | 0 | 10 | knob | sat + fb |
| FLT | cutoff | 20 | 20000 | Hz | `LadderFilter::setCutoffFrequencyHz` |
| FLT | resonance | 0 | 1 | norm (self-osc >0.7) | `LadderFilter::setResonance` |
| FLT | slope | 6/12/18/24 | dB/oct | mode | `LadderFilter::setMode` |
| FLT | multidrive | 0 | 1 | norm | `dsp::WaveShaper` |
| FLT | KB track | 0 | 2 | ratio | cutoff offset |
| EG | attack/decay/hold/release | 0.001 | 10 | s | custom DAHDSR |
| EG | delay | 0 | 10 | s | custom DAHDSR |
| EG | sustain | 0 | 1 | norm | custom DAHDSR |
| LFO | rate lo | 0.1 | 100 | Hz | `dsp::Oscillator` |
| LFO | rate hi | 1 | 1000 | Hz | `dsp::Oscillator` |
| LFO | depth | -1 | +1 | norm | multiplier |
| ARP | rate | 2 | 280 | BPM | transport |
| SEQ | steps | 1 | 64 | steps | transport |

---

## 8. JUCE 8 DSP Class Mapping

| Sub37 block | JUCE 8 class | Key API |
|---|---|---|
| VCO 1 / 2 (band-limited) | `juce::dsp::Oscillator<float>` | `initialise(fn, tableSize)`, `setFrequency(hz)`, `processSample` |
| Sub-osc (square -1 oct) | `dsp::Oscillator` (square fn) or phase-divider | same |
| Noise (pink) | `juce::Random` + 1-pole LP on white, or `dsp::Noise` | custom |
| Mixer + overdrive | `dsp::Gain` + `dsp::WaveShaper` (tanh) | `setGainLinear` |
| Feedback path | `dsp::DelayLine` (1 sample) + `Gain` | `setDelay` |
| **Ladder filter** | **`juce::dsp::LadderFilter<float>`** | `setMode`, `setCutoffFrequencyHz`, `setResonance` (0..1), `setDrive` (≥1), `setEnabled`, `prepare`, `process` |
| MultiDrive saturator | `juce::dsp::WaveShaper<float>` | `initialise(fn)` asymmetric curve |
| Amp VCA | `juce::dsp::Gain` driven by EG | `setGainLinear` |
| Envelopes (DAHDSR) | **Custom** (JUCE `dsp::ADSR` is 4-stage only) | `noteOn/noteOff/getNextSample`, loop/sync/latch flags |
| LFO | `juce::dsp::Oscillator` + S&H (`juce::Random`) | `setFrequency`, waveform switch |
| Glide/portamento | custom `LinearSmoothedValue` / `dsp::FloatLinearSmoothedValue` | per-osc pitch ramp |
| KB track / pitch math | `juce::dsp::FastMathApproximations` + `std::pow(2, semi/12)` | — |
| Per-voice hosting | `juce::dsp::ProcessorChain<...>` | chain osc→mix→filter→vca |
| Plugin shell | `juce::AudioProcessor`, `juce::Synthesiser` (or custom allocator) | — |

### 8.1 `juce::dsp::LadderFilter` — confirmed modes & API

Enum `juce::dsp::LadderFilterMode` (from `juce_dsp/widgets/juce_LadderFilter.h`):
```
LPF12, HPF12, BPF12, LPF24, HPF24, BPF24, BSF12, BSF24
```
Member functions:
- `LadderFilter()` then `prepare(const ProcessSpec&)`
- `setMode(Mode)`, `setCutoffFrequencyHz(SampleType)` — cutoff in Hz
- `setResonance(SampleType)` — **0..1; higher → self-oscillation**
- `setDrive(SampleType)` — saturation amount, **≥1**, higher = more distortion
- `setEnabled(bool)` — pass-through when disabled
- `reset()`, `process(context)`, protected `processSample(input, channel)`
- `getNumChannels()` — **it handles multi-channel internally** (prepared with N channels); no separate per-channel struct needed for stereo. It is **not** a `ProcessorDuplicator` target, so do NOT wrap it in `ProcessorDuplicator`; call `prepare(spec)` with `spec.numChannels = 2` and it processes both. For per-voice mono, `numChannels = 1`.

> **Stereo note:** Because the Sub37 is mono, each voice's filter is mono (1 channel). If you want a stereo plugin shell, either (a) run two `LadderFilter` instances L/R or (b) prepare a single 2-channel `LadderFilter` fed by a mono→stereo duplicated signal. The class itself is channel-count agnostic via `ProcessSpec`.

### 8.2 ADSR vs DAHDSR
`juce::ADSR` (in `juce_audio_basics/utilities/juce_ADSR.h`) supports only Attack/Decay/Sustain/Release via `ADSR::Parameters{attack, decay, sustain, release}`, `noteOn()`, `noteOff()`, `getNextSample()`, `applyEnvelopeToBuffer()`. **No Delay/Hold/Loop/Sync/Latch/Exp-curve.** → Build a `Dahdsr` class (LinearSmoothedValue-driven or sample-accurate state machine) to cover Sub37's 6-stage looping envelopes. Reuse for both Filter EG and Amp EG.

### 8.3 Suggested voice struct
```cpp
struct Sub37Voice {
    dsp::Oscillator<float> osc1, osc2, sub;   // band-limited, morph fn
    dsp::Gain<float> mixOsc1, mixOsc2, mixSub, mixNoise, mixFb;
    dsp::WaveShaper<float> preDrive;          // MultiDrive (pre)
    dsp::LadderFilter<float> ladder;          // the Moog ladder
    dsp::WaveShaper<float> postDrive;         // MultiDrive (post)
    dsp::Gain<float> vca;
    Dahdsr filterEg, ampEg;                   // custom DAHDSR
    dsp::Oscillator<float> lfo1, lfo2;        // MOD busses
    // note allocation: osc1Note, osc2Note (DUO) or both = monoNote
};
```

---

## 9. Known Fidelity Trade-offs (call out in build)

1. **Filter slopes 6 dB & 18 dB** not native to `LadderFilter` — approximate (StateVariableFilter 1-pole for 6 dB; blended/cascaded for 18 dB).
2. **Wave morph** needs band-limited generation; JUCE `Oscillator` is naive (precomputed function, no built-in anti-alias) → use minBLEP/PolyBLEP or large lookup table + oversampling.
3. **Analog character** (OTA/FET saturation, component drift, self-oscillation timbre) is physically modeled only approximately by `setDrive`/`WaveShaper`.
4. **Paraphonic single-filter** means in DUO mode both notes share filter+amp (authentic, but limits independence vs true poly).
5. **DAHDSR, looping, sync, latch, exp-attack** all require custom envelope code (JUCE ADSR insufficient).

---

## 10. Sources (actually retrieved)

- Moog Subsequent 37 official page & spec sheet — https://www.moogmusic.com/synthesizers/subsequent-37/
- Moog Subsequent 37 User Manual (PDF) — https://cdn.inmusicbrands.com/Moog/Subsequent37/Subsequent_37_Manual_0.pdf  (§OSC, §MIXER, §FILTER, §ENVELOPES, §MODULATION, §GLIDE, §ARPEGGIATOR, §STEP SEQUENCER, §SPECIFICATIONS)
- Sound on Sound — Moog Sub 37 review (Gordon Reid, Nov 2014) — https://www.soundonsound.com/reviews/moog-sub-37
- JUCE 8 `dsp::LadderFilter` API — https://docs.juce.com/master/classjuce_1_1dsp_1_1LadderFilter.html
- JUCE 8 `dsp::LadderFilterMode` enum — https://docs.juce.com/master/namespacejuce_1_1dsp.html (enum class LadderFilterMode: LPF12, HPF12, BPF12, LPF24, HPF24, BPF24, BSF12, BSF24)
- JUCE 8 `dsp::Oscillator` API — https://docs.juce.com/master/classjuce_1_1dsp_1_1Oscillator.html
- JUCE 8 `ADSR` API — https://docs.juce.com/master/classjuce_1_1ADSR.html
- JUCE 8 `dsp` namespace (full class list) — https://docs.juce.com/master/namespacejuce_1_1dsp.html

*(Forum/blog teardown references from search: Moog forum "is it analog/digital/hybrid", HISE ladder-filter thread, JUCE forum higher-order-slope thread — used for cross-checking, not primary.)*
