#include <M5Unified.h>
#include <Preferences.h>
#include "Language.h"
#include "MayloRobotEyes.h"

namespace {
using namespace MayloUi;
Preferences prefs;
Language language = Language::Turkish;
M5Canvas canvas(&M5.Display);
MayloEyes::Animation animation;
bool canvasReady = false;
bool prefsReady = false;
unsigned int expression = 0;
constexpr const char* expressions[] = {"neutral", "happy", "curious", "wink", "sleepy", "love", "thinking"};
uint32_t lastFrame = 0;

void render(uint32_t now) {
  const Text t = text(language);
  canvas.fillScreen(TFT_BLACK);
  MayloEyes::draw(canvas, animation, expressions[expression], 0.f, 0.f, now);
  canvas.setFont(&fonts::efontJA_16);
  canvas.setTextDatum(middle_center);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(t.hint, 160, 175);
  canvas.fillRoundRect(12, 197, 296, 35, 7, TFT_DARKGREY);
  canvas.drawString(t.selector, 160, 214);
  canvas.pushSprite(0, 0);
}
}

void setup() {
  auto config = M5.config();
  config.internal_mic = false;
  config.internal_spk = false;
  M5.begin(config);
  if (M5.Display.width() < M5.Display.height()) M5.Display.setRotation(1);
  prefsReady = prefs.begin("maylo-starter", false);
  if (prefsReady) language = fromStored(prefs.getUChar("language", 0));
  canvas.setColorDepth(16);
  canvas.setPsram(true);
  canvasReady = canvas.createSprite(320, 240) != nullptr;
  if (!canvasReady) {
    canvas.setPsram(false);
    canvasReady = canvas.createSprite(320, 240) != nullptr;
  }
  if (canvasReady) render(millis());
}

void loop() {
  M5.update();
  if (!canvasReady) { delay(100); return; }
  const auto& tap = M5.Touch.getDetail();
  if (tap.wasPressed()) {
    switch (touch(tap.x, tap.y)) {
      case Action::ToggleLanguage: {
        auto next = toggle(language);
        if (!prefsReady || prefs.putUChar("language", store(next)) == sizeof(uint8_t)) language = next;
        break;
      }
      case Action::NextExpression:
        expression = (expression + 1) % (sizeof(expressions) / sizeof(expressions[0]));
        break;
      case Action::None: break;
    }
  }
  const uint32_t now = millis();
  if (now - lastFrame >= 33) {
    lastFrame = now;
    render(now);
  }
  delay(1);
}
