#include <Adafruit_NeoPixel.h>

#define PIN        6
#define NUMPIXELS  61

#define PIN5       5
#define NUMPIXELS5 12

Adafruit_NeoPixel pixels1(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixels2(NUMPIXELS5, PIN5, NEO_GRB + NEO_KHZ800);

// Farben
uint8_t baseR = 0, baseG = 255, baseB = 80;
uint8_t glowR = 255, glowG = 255, glowB = 255;

#define DELAYVAL 30
#define GLOW_SPREAD 6

unsigned long lastUpdate1 = 0;
unsigned long lastUpdate2 = 0;
int glowPos1 = 0;
int glowPos2 = 0;

void setup() {
  pixels1.begin();
  pixels2.begin();
}

void updateStrip(Adafruit_NeoPixel& strip, int numPixels, int glowPos) {
  for (int i = 0; i < numPixels; i++) {
    int distance = abs(glowPos - i);

    if (distance == 0) {
      strip.setPixelColor(i, strip.Color(glowR, glowG, glowB));
    } else if (distance == 1) {
      strip.setPixelColor(i, strip.Color(
        (baseR + glowR) / 2,
        (baseG + glowG) / 2,
        (baseB + glowB) / 2
      ));
    } else if (distance == 2) {
      strip.setPixelColor(i, strip.Color(
        (2 * baseR + glowR) / 3,
        (2 * baseG + glowG) / 3,
        (2 * baseB + glowB) / 3
      ));
    } else {
      strip.setPixelColor(i, strip.Color(baseR, baseG, baseB));
    }
  }
  strip.show();
}

void loop() {
  unsigned long currentMillis = millis();

  // Update für Strip 1
  if (currentMillis - lastUpdate1 >= DELAYVAL) {
    updateStrip(pixels1, NUMPIXELS, glowPos1);
    glowPos1++;
    if (glowPos1 > NUMPIXELS + GLOW_SPREAD) glowPos1 = 0;
    lastUpdate1 = currentMillis;
  }

  // Update für Strip 2
  if (currentMillis - lastUpdate2 >= DELAYVAL) {
    updateStrip(pixels2, NUMPIXELS5, glowPos2);
    glowPos2++;
    if (glowPos2 > NUMPIXELS5 + GLOW_SPREAD) glowPos2 = 0;
    lastUpdate2 = currentMillis;
  }
}
