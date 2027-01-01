#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include "AdFrames.h"

Adafruit_SH1107 sign(128, 128, &Wire, -1, 400000, 100000);
constexpr uint8_t oledAddress = 0x3C;
constexpr uint32_t frameMs = 100;
constexpr uint32_t adMs = 6000;
constexpr uint32_t pirateMs = 10000;
constexpr uint32_t staticMs = 900;

enum AdIndex { Netwatch = 1, JohnnySilverhand = 2, GlassEye = 3, Pirate = 4, Delamain = 6, TraumaTeam = 8, CorporateSecurity = 11 };
constexpr size_t clipCount = sizeof(adFrames) / sizeof(adFrames[0]);
constexpr size_t framesPerClip = sizeof(adFrames[0]) / sizeof(adFrames[0][0]);
constexpr size_t regularCount = clipCount - 1;

// Names follow the bitmap order in AdFrames.h, including the pirate interruption.
constexpr const char* clipNames[] = {
  "Neo-Ramen", "NetWatch", "Johnny Silverhand", "Glass Eye", "Hack the Planet",
  "Pawnbroker", "Delamain", "Misty's Esoterica", "Trauma Team", "NiCola",
  "Black Hat Private Eye", "Arasaka Corporate Security and Defense", "Clean Slate",
  "Afterlife", "Lizzie's Bar", "Night Socket", "No-Tell Motel", "Recall",
  "Static FM", "Mothlight", "The Last Shift", "Tyrell Corporation", "Rain Check"
};
static_assert(sizeof(clipNames) / sizeof(clipNames[0]) == clipCount,
              "Each clip needs a Serial Monitor name");

uint8_t frameFor(uint8_t clip, uint32_t elapsed) {
  if (clip == Pirate) {
    if (elapsed < staticMs) return elapsed / frameMs % 3;
    return 3 + (elapsed - staticMs) * (framesPerClip - 3) / (pirateMs - staticMs);
  }
  switch (clip) {
    case Netwatch:
    case GlassEye:
    case Delamain:
    case TraumaTeam:
    case CorporateSecurity:
      return elapsed * framesPerClip / adMs;
    default:
      return elapsed / frameMs % framesPerClip;
  }
}

void drawSoundIndicators() {
  const uint8_t columns[] = {14, 20, 26, 99, 105, 111};
  for (uint8_t x : columns) {
    const uint8_t height = 1 + random(11);
    for (uint8_t segment = 0; segment < height; ++segment) {
      sign.drawFastHLine(x, 89 - 3 * segment, 4, SH110X_WHITE);
    }
  }
}

void playClip(uint8_t clip, uint32_t start, uint32_t duration) {
  int lastFrame = -1;
  for (;;) {
    uint32_t elapsed = millis() - start;
    if (elapsed >= duration) return;
    int frame = frameFor(clip, elapsed);
    if (frame == lastFrame) {
      delay(1);
      continue;
    }
    sign.clearDisplay();
    sign.drawBitmap(0, 0, adFrames[clip][frame], 128, 128, SH110X_WHITE);
    if (clip == JohnnySilverhand) drawSoundIndicators();
    sign.display();
    if (lastFrame == -1) {
      Serial.print(clip == Pirate ? "Interruption: " : "Ad: ");
      Serial.println(clipNames[clip]);
    }
    lastFrame = frame;
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  while (!sign.begin(oledAddress, true)) {
    Serial.println("OLED initialization failed at 0x3C.");
    delay(2000);
  }
  randomSeed((micros() ^ analogRead(A0)) | 1UL);
}

void loop() {
  // Pick an interior gap, skipping the one between Glass Eye and Pawnbroker.
  size_t interruptAfter = random(regularCount - 2);
  if (interruptAfter >= GlassEye) ++interruptAfter;
  uint32_t start = millis();
  for (size_t slot = 0; slot < regularCount; ++slot) {
    const uint8_t clip = slot < Pirate ? slot : slot + 1;
    playClip(clip, start, adMs);
    start += adMs;
    if (slot == interruptAfter) {
      playClip(Pirate, start, pirateMs);
      start += pirateMs;
    }
  }
}
