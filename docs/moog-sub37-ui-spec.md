# Moog Subsequent 37 — Hardware UI Clone Spec (JUCE 8 / VST3)

> Goal: faithfully clone the *visual* layout & identity of the Subsequent 37 panel in a JUCE
> `AudioProcessorEditor` for github user **vdgbcrypto**. Audio DSP is out of scope here.
> ⚠️ **Trademark rule:** Do NOT reproduce the Moog wordmark, the Moog script "M" icon, or the
> "SUBSEQUENT 37" / "SUB 37" product name as a logo. These are Moog Music registered trademarks.
> Use a neutral product name + your own wordmark. Everything below is layout/color/style guidance only.

---

## 1. Form factor & physical identity (from the official manual)

| Property | Value |
|---|---|
| Dimensions | **26.375" W × 6.75" H × 14.75" D** (≈ 68 cm × 17 cm × 37.5 cm) |
| Weight | **22 lbs / 10 kg** |
| Chassis | **Black steel chassis with aluminum extrusion** (dark gunmetal / powder-coat black) |
| End-caps | **Walnut wood side cheeks** ("classic wood sidepieces") — warm reddish-brown, grain visible, ~0.75–1" wide vertical pieces framing both ends |
| Keyboard | 37-note semi-weighted, velocity + aftertouch (NOT cloned in a plugin — drop it) |
| Controls | **40 knobs + 74 switches** (per manual) — one-knob-per-function philosophy |
| Screen | small dot-matrix LCD (blue/white backlight) top-right area |
| Connectors (omit in plugin) | IEC power (left), Audio Out / Ext In / Headphone (front bottom-right), USB, MIDI DIN, CV/Gate |

**Plugin analog:** the physical 26.4" wide panel maps to a wide plugin editor. For a hardware-faithful
ratio (68cm wide × ~17cm of front-panel height, plus the "wood cheeks" decoration), use a canvas of
**~1100 × 680 px** (or scale proportionally). The wooden cheeks can be drawn as two vertical gradient
strips at the far left/right edges with a subtle wood-grain texture.

---

## 2. Exact LEFT-to-RIGHT section order (verified from manual + reference poster + photos)

Confirmed order across the top control panel, left edge → right edge:

1. **PITCH / MOD WHEELS** (far left) — two vertical wheels, Pitch (tall) above Mod (short), labels below.
2. **OCTAVE / TRANSPOSE** — octave −/+ switches, transpose. (Narrow column, right of wheels.)
3. **GLIDE** — Glide Time knob, Glide Type switch (Lin/Exp), Glide On/Off.
4. **PROGRAMMING / DISPLAY / PRESET** — LCD screen on top, **DATA WHEEL** (rotary encoder) below it,
   4×4 grid of **16 PRESET buttons** underneath, plus BANK/PROG/SAVE/CURSOR/menu buttons.
5. **MODULATION (MOD 1 / MOD 2)** — two assignable mod busses; Amount knobs + destination buttons
   (Filter, Osc Pitch, VCA, etc.). (Lives just left of the oscillators.)
6. **OSCILLATORS** — **OSC 1** then **OSC 2** side by side: Range, Shape buttons (saw/square/tri/pulse),
   PWM/FM knob, Sync switch, KB Resets, etc.
7. **MIXER** — Osc1, Osc2, Sub Osc, Noise, Ext In level knobs.
8. **FILTER** — Cutoff, Resonance, Env Amount, KB Amount, + Slope rotary switch and MultiDrive.
9. **ENVELOPE GENERATORS** — two stacked rows: **F** (Filter EG) and **A** (Amp EG), each Attack/Decay/
   Sustain/Release + multi-trigger/reset/sync/loop/latch-on/hold/vel-amt/kb-track.
10. **LFO** — Rate, Shape buttons (tri/sq/saw/ramp/S&H), Amount.
11. **OUTPUT / AMP** — Master Volume, Headphone Volume, Mute. (Right of LFO.)
12. **ARP / SEQUENCER** — Tempo, Range, Mode, Gate, Shuffle + 16 STEP buttons (4×4 grid, lower-right).
13. **WORDMARK / BRAND AREA** (far right, lower) — *leave as your own generic label; do NOT use Moog marks.*

**Approx. relative widths** (of the ~1100px panel, wheels+cheeks excluded, synth sections only):
- Wheels+Octave+Glide column: ~8%
- Programming/Display/Preset block: ~14% (LCD + data wheel + 4×4 preset grid are the tallest group)
- Mod 1 / Mod 2: ~9%
- OSC 1 / OSC 2: ~14% (two narrow columns)
- Mixer: ~7%
- Filter: ~8%
- Envelope (F+A): ~13%
- LFO: ~7%
- Output: ~5%
- Arp/Seq: ~15% (wide, holds 16 step buttons)
(Treat these as proportions for spacing `GroupComponent`s, not pixel-exact.)

Note: the panel is a **single horizontal row of section boxes**; the 16 preset buttons and the 16
sequencer step buttons are two *separate* 4×4 grids (preset grid upper-center-right, step grid lower-right).

---

## 3. Control visual style

- **Knobs:** Moog "silver-face" style — **black knurled/skirted body with a brushed metal (silver)
  top cap and a single thin WHITE indicator line** pointing to the value. (eBay spare part confirms
  "Silver-Face Knob with Dot" used on Subsequent 25/37.) Approx Ø 22–26 px in plugin scale.
  *Not* chickenhead; *not* colored pointer.
- **Sliders:** none on the panel (all rotary). Don't add sliders.
- **LED-lit buttons:** small rectangular recessed buttons, black when off; lit **amber/orange**
  (warm). Active step buttons on the sequencer glow dimly; preset/function buttons glow brighter amber.
  Color to use: **#FFB000-ish amber** (≈ rgb(255,176,0)). The smaller function toggles (SYNC, LOOP,
  LATCH ON, MULTI TRIG, RESET, HOLD, KB TRACK) all read as the same amber when active.
- **Rotary switches (caps):** bigger, domed black/metal caps for discrete selectors (Filter Slope,
  Wave shape on some). Slightly larger than knobs.
- **Data wheel:** a larger knurled rotary encoder (silver cap) used for menu editing — draw as a
  prominent centered knob in the Programming block.
- **Pitch/Mod wheels:** two vertical ribbed wheels; draw as rounded vertical bars with ridge lines,
  Pitch usually unlit, Mod sometimes edge-lit. Keep them as static-looking controls in the plugin.
- **Section boxes:** each functional group is framed by a **thin light-grey/white rectangular outline**
  (`GroupComponent` with `setTextLabelPosition` top-left) on the dark panel.

---

## 4. Color palette (approximate hex — match by eye against photos)

| Element | Approx hex | Notes |
|---|---|---|
| Panel background | **#1A1A1A / #202020** | dark charcoal/near-black matte |
| Wood end-cap | **#5A3A22 → #3A2414** | warm walnut, gradient + grain |
| Silk-screen text | **#E8E8E8** (off-white) | ALL-CAPS labels |
| Section outline | **#9A9A9A** | thin grey rectangle |
| Knob body | **#111111** | black |
| Knob cap | **#C8C8C8** (silver) | brushed metal |
| Knob indicator | **#FFFFFF** | white line/dot |
| Active LED (buttons) | **#FFB000** | amber/orange |
| LCD screen bg | **#0A1A2A** (blue) or #181818 | blue/white backlit dot-matrix; text ~#C8E0FF |
| LCD text | **#BBDDFF** | light blue glow |
| Wordmark accent | *(avoid)* | original is a red/orange "SUB 37"; DO NOT replicate |
| Red sync LED | *(minor)* | some Sync LEDs read red — optional, keep amber for consistency |

---

## 5. Typography & labeling

- **Casing:** ALL CAPS, tight tracking. Example: `OSC 1`, `CUTOFF`, `ENV AMOUNT`, `MULTI TRIG`.
- **Style:** condensed, geometric/grotesque sans (industrial, legible). The real panel uses a custom
  condensed grotesque. Closest free Google Fonts:
  - **Primary recommendation: `Oswald`** (condensed, slightly geometric, very close to the panel feel).
  - Alternatives: `Archivo Narrow`, `Saira Condensed`, `Barlow Semi Condensed`.
  - Use a **light/regular weight** for section titles, **regular** for parameter labels.
- **Label hierarchy:** Section title (e.g. FILTER) larger, top-left of each box; parameter sub-labels
  small, set just below/above each knob. Tiny value ticks (e.g. `10 SEC`, `M-SEC .1`) around knob skirts.
- **LCD font:** a monospace/dot-matrix look — use `Share Tech Mono` or `VT323` (Google Fonts) for the
  screen readout to evoke the hardware display.

---

## 6. Trademark / brand cues to AVOID

- ❌ The **Moog wordmark** (script or block "MOOG").
- ❌ The **Moog "M" icon / circuit logo**.
- ❌ The **"SUBSEQUENT 37" / "SUB 37"** product name rendered as a logo.
- ❌ Exact replica of the walnut + specific proportions *if* presented as a Moog product.
- ✅ You MAY clone the *generic* layout language: dark panel, silver-cap knobs, amber LED buttons,
  section boxes, condensed ALL-CAPS labels, wood-ish end strips — these are industrial conventions,
  not protected marks. Give the plugin its own name + wordmark in the far-right brand area.

---

## 7. JUCE 8 `AudioProcessorEditor` implementation pointers

**Editor size & scaling**
- `setSize(1100, 680)` baseline; wrap in a `juce::ResizableWindow` or use
  `setResizable(true, true)` with `setResizeLimits(...)`. Consider a `Desktop::setGlobalScale`
  or a `AffineTransform` zoom for HiDPI. Keep an internal "design coordinate" of 1100×680 and scale.
- Draw the **background as a cached `juce::Image`** (panel gradient + wood cheeks + section outlines
  + silk-screen text) generated once in `paint()` / a `LookAndFeel`, NOT per-frame vector redraw, for perf.

**Layout**
- One `juce::GroupComponent` per section (Wheels, Octave, Glide, Programming, Mod1/Mod2, Osc1, Osc2,
  Mixer, Filter, Envelopes, LFO, Output, Arp/Seq). Use a `juce::Grid` or manual `setBounds` with a
  helper that places knobs in a row/column inside each group.
- Knobs: `juce::Slider` with `Slider::RotaryHorizontalVerticalDrag`, `setRotaryParameters`
  (~270° sweep, `MathConstants<float>::pi * 1.5f` start). `setTextBoxStyle` to `NoTextBox` (hardware
  has no value box) and draw the value elsewhere if needed.
- LED buttons: custom `juce::TextButton` / `juce::Button` subclass whose `paintButton` draws a
  recessed rect + amber glow when `getToggleState()`. Use `Colour::fromRGB(255,176,0)` for active.
- Data wheel & rotary switches: larger `Slider::Rotary` / a `Slider::LinearVertical` styled as encoder.
- Pitch/Mod wheels: custom `Component` painting two ribbed vertical bars; can be `Slider::LinearVertical`
  with a custom thumb.
- LCD: a `juce::Component` painting a dark rounded rect + monospace text via `Graphics::drawText`
  with the dot-matrix font; emulate blue glow with a subtle drop-shadow/colour.

**Custom LookAndFeel**
- Subclass `juce::LookAndFeel_V4` and override:
  - `drawRotarySlider` → black skirt + silver cap + white indicator line (skip JUCE's default blue arc,
    or keep a thin amber arc for the value ring).
  - `drawButtonBackground` → recessed panel + amber LED when on.
  - `drawGroupComponentOutline` → thin grey rounded rect with top-left title.
  - `getLabelFont` → `Oswald` (load via `Typeface::createSystemTypefaceFor` from the .ttf).
- Load fonts once: `Typeface::createSystemTypefaceFor(BinaryData::Oswald_ttf, ...)` added to
  `LookAndFeel::setDefaultSansSerifTypeface`.

**Performance**
- Cache the panel background + wood textures to a `juce::Image` at construction.
- Knobs repaint only their region; avoid `setBufferedToImage` on the whole editor if it's large — use
  `setBufferedToImage(true)` per GroupComponent instead.

---

## 8. Reference URLs actually used

- Official manual (specs, section names, 40 knobs/74 switches, walnut/steel):
  https://cdn.inmusicbrands.com/Moog/Subsequent37/Subsequent_37_Manual_0.pdf
- Moog product page (chassis/wood/40 knobs description):
  https://www.moogmusic.com/synthesizers/subsequent-37/
- Sound on Sound review (panel walkthrough, knob/LED/box descriptions, photos):
  https://www.soundonsound.com/reviews/moog-sub-37
  - Panel photo: https://dt7v1i9vyp3mf.cloudfront.net/styles/news_large/s3/imagelibrary/m/moog_sub37-replacement-q8Vii3w9iupAE7A5D1sm9RWl0OHqgP4A.jpg
  - Envelope close-up: https://dt7v1i9vyp3mf.cloudfront.net/styles/news_large/s3/imagelibrary/M/MoogSub37_03-C3ZsV.jNg3uXsaUSxRS86og3NV7SLoWz.jpg
  - Full panel: https://dt7v1i9vyp3mf.cloudfront.net/styles/news_large/s3/imagelibrary/M/MoogSub37_04-SI.Cx3d7feMzXe3J.2VQKRk3qh_dtu7Y.jpg
- Sweetwater quickstart (16 preset buttons bottom of panel, LCD, programming section):
  https://www.sweetwater.com/sweetcare/articles/getting-started-with-the-moog-subsequent-37/
  - Reference poster: https://www.sweetwater.com/sweetcare/media/2023/01/Moog_Subsequent_37_Guide.jpg
  - Playing photo: https://www.sweetwater.com/sweetcare/media/2023/01/Playing-Moog-Subsequent-37-%E2%80%93-Getting-Started-with-the-Moog-Subsequent-37-2.jpg
- Spare knob confirmation ("Silver-Face Knob with Dot" for Sub37):
  https://www.ebay.com/itm/267639350624

*Caveat:* vision-model reads of exact LED colors conflicted (amber vs green vs red); the dominant,
consistently reported active-LED color across Moog Sub/Subsequent panels is **amber/orange**. The
original Sub 37 display is blue-backlit; the Subsequent 37 uses a similar dot-matrix (blue/white).
Verify final colors against an owned unit or high-res press photo before shipping.
