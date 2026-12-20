#include "wled.h"

// Classic Multi — old-fashioned multi-colour Christmas light string for WLED 16.
//
// Adds:
//   * Effect "Classic Multi": repeating red / green / blue / orange / yellow bulbs
//     (or colours taken from any palette), with optional chase, incandescent-style
//     twinkle and slow colour shift. 1D effect, so it works on any strip length,
//     any number of outputs and any ESP32 board; on a 2D matrix WLED expands it.
//   * Palettes "Classic: C9 Multi", "Classic: C9 Blend", "Classic: Vintage Multi".
//
// No per-segment memory is allocated and no board-specific code is used.

// --- Bulb colours -----------------------------------------------------------
// Values are chosen for WLED 16's default output gamma (2.2), so they look right
// on LEDs: e.g. 0xFF7000 becomes a true orange instead of a washed-out yellow.
static const uint32_t classicBulbs[] PROGMEM = {
  0xFF0000, // red
  0x00FF00, // green
  0x0000FF, // blue
  0xFF7000, // orange
  0xFFC000, // yellow
};
static constexpr unsigned CLASSIC_BULB_COUNT = sizeof(classicBulbs) / sizeof(classicBulbs[0]);

static inline uint32_t classicBulbColor(unsigned idx) {
  return pgm_read_dword(&classicBulbs[idx % CLASSIC_BULB_COUNT]);
}

// Colour of colour slot `idx` (wraps), from the built-in set or from the palette.
static uint32_t classicSlotColor(unsigned idx, bool usePalette, unsigned slots) {
  if (!usePalette) return classicBulbColor(idx);
  // Sample the palette at evenly spaced points (centre of each slot), no wrap blending.
  const unsigned i = idx % slots;
  return SEGMENT.color_from_palette((i * 256 + 128) / slots, false, false, 0);
}

static void mode_classic_multi() {
  const unsigned len = SEGLEN;
  if (len == 0) return;

  // Controls
  const bool     usePalette = SEGMENT.check1;
  const bool     chase      = SEGMENT.check2;
  const bool     twinkle    = SEGMENT.check3;
  const unsigned bulbSize   = 1 + (SEGMENT.custom1 * 9) / 255;       // 1..10 lit pixels per bulb
  const unsigned gap        = (SEGMENT.custom2 * 10) / 255;          // 0..10 dark pixels between bulbs
  const unsigned shiftRate  = SEGMENT.custom3;                       // 0..31, 0 = colours stay put
  const unsigned pitch      = bulbSize + gap;
  // Built-in set has 5 colours; with a palette, use 5 slots so bulbs stay distinct.
  const unsigned slots      = CLASSIC_BULB_COUNT;
  const uint32_t gapColor   = SEGCOLOR(1);
  const uint32_t now        = strip.now;

  // Chase: move the whole string by whole pixels, like a sequencer controller.
  unsigned offset = 0;
  if (chase) {
    const uint32_t stepMs = 20 + ((255 - SEGMENT.speed) * 980) / 255; // 20..1000 ms per pixel
    offset = (now / stepMs) % (pitch * slots);
  }

  // Colour shift: every bulb slowly fades to the next colour in the set.
  // phase is in 1/256 colour steps.
  uint32_t shiftPhase = 0;
  if (shiftRate) shiftPhase = (now * shiftRate) >> 6;

  // Twinkle: smooth noise per bulb, Intensity sets how deep the dips go.
  const uint32_t twinkleTime = (now * (8 + (SEGMENT.speed >> 2))) >> 4;
  const uint8_t  depth       = SEGMENT.intensity;

  for (unsigned i = 0; i < len; i++) {
    const unsigned p    = i + (pitch * slots) - offset; // always positive
    const unsigned bulb = p / pitch;
    const unsigned pos  = p % pitch;

    if (pos >= bulbSize) {             // gap pixel between bulbs
      SEGMENT.setPixelColor(i, gapColor);
      continue;
    }

    const unsigned step = (bulb + (shiftPhase >> 8)) % slots;
    uint32_t c = classicSlotColor(step, usePalette, slots);
    if (shiftRate) {
      const uint8_t frac = shiftPhase & 0xFF;
      c = color_blend(c, classicSlotColor(step + 1, usePalette, slots), frac);
    }

    if (twinkle && depth) {
      // perlin8 sits mostly in 64..192; stretch it to the full range.
      int n = perlin8(bulb * 97 + 13, twinkleTime);
      n = constrain((n - 64) * 2, 0, 255);
      const uint8_t dim = scale8(255 - n, depth);    // 0 = full bright
      c = color_fade(c, 255 - dim);
    }

    SEGMENT.setPixelColor(i, c);
  }
}

// Sliders: Speed, Twinkle depth, Bulb size, Gap, Colour shift
// Checkboxes: Use palette, Chase, Twinkle
// Colours: slot 2 is the colour between bulbs (default black)
static const char _data_FX_MODE_CLASSIC_MULTI[] PROGMEM =
  "Classic Multi@Speed,Twinkle depth,Bulb size,Gap,Color shift,Use palette,Chase,Twinkle;,Gap;!;1;sx=96,ix=160,c1=0,c2=28,c3=0,o1=0,o2=0,o3=0";

// --- Palettes ----------------------------------------------------------------
// Gradient format: index, R, G, B. Repeated colours give hard edges.
static const uint8_t classicC9Gradient[] PROGMEM = {
    0, 255,   0,   0,   50, 255,   0,   0,  // red
   51,   0, 255,   0,  101,   0, 255,   0,  // green
  102,   0,   0, 255,  152,   0,   0, 255,  // blue
  153, 255, 112,   0,  203, 255, 112,   0,  // orange
  204, 255, 192,   0,  255, 255, 192,   0,  // yellow
};
static const uint8_t classicBlendGradient[] PROGMEM = {
    0, 255,   0,   0,
   51,   0, 255,   0,
  102,   0,   0, 255,
  153, 255, 112,   0,
  204, 255, 192,   0,
  255, 255,   0,   0,
};
static const uint8_t classicVintageGradient[] PROGMEM = {
    0, 200,   0,   0,   41, 200,   0,   0,  // deep red
   42,   0, 160,  40,   84,   0, 160,  40,  // emerald green
   85,  20,  40, 230,  127,  20,  40, 230,  // cobalt blue
  128, 255,  90,   0,  169, 255,  90,   0,  // amber
  170, 255,  70, 150,  212, 255,  70, 150,  // pink
  213, 255, 170,  90,  255, 255, 170,  90,  // warm white
};

static const char _classicName[]    PROGMEM = "Classic";
static const char _palC9[]          PROGMEM = "C9 Multi";
static const char _palBlend[]       PROGMEM = "C9 Blend";
static const char _palVintage[]     PROGMEM = "Vintage Multi";

static CRGBPalette16 classicPaletteFrom(const uint8_t *gradientP, size_t size) {
  uint8_t tcp[72];
  memset(tcp, 255, sizeof(tcp));
  memcpy_P(tcp, gradientP, min(size, sizeof(tcp)));
  CRGBPalette16 pal;
  pal.loadDynamicGradientPalette(tcp);
  return pal;
}

class ClassicMultiUsermod : public Usermod {
public:
  void setup() override {
    strip.addEffect(255, &mode_classic_multi, _data_FX_MODE_CLASSIC_MULTI);

    removeUsermodPalettes(_classicName); // in case setup() runs twice
    const struct { const uint8_t *g; size_t s; const char *n; } pals[] = {
      { classicC9Gradient,      sizeof(classicC9Gradient),      _palC9 },
      { classicBlendGradient,   sizeof(classicBlendGradient),   _palBlend },
      { classicVintageGradient, sizeof(classicVintageGradient), _palVintage },
    };
    for (uint8_t i = 0; i < sizeof(pals) / sizeof(pals[0]); i++) {
      if (usermodPalettes.size() >= WLED_MAX_USERMOD_PALETTES) break;
      usermodPalettes.push_back({ classicPaletteFrom(pals[i].g, pals[i].s), _classicName, i, pals[i].n });
    }
  }

  void loop() override {}

  uint16_t getId() override { return 0x7A17; }
};

static ClassicMultiUsermod classicMultiUsermod;
REGISTER_USERMOD(classicMultiUsermod);
