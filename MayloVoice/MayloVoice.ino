#include <M5Unified.h>
#include <Preferences.h>
#include <esp_heap_caps.h>
#include "MayloRobotEyes.h"
#include "Language.h"

namespace {
using MayloUi::Language;
constexpr uint32_t Rate = 24000, Block = 960, RecordMax = 8 * Rate;
constexpr uint32_t ReplyMax = 24 * Rate, MinRecord = Rate / 5;
constexpr size_t HeaderSize = 13, ReplyBlock = 2048;
constexpr char AskMagic[] = "MLQ1", ReplyMagic[] = "MLA1";
constexpr char const* expressions[] = {"neutral","happy","curious","wink","sleepy","love","thinking"};
enum class State { Idle, Record, Waiting, Playing, Error };
State state = State::Idle;
Language language = Language::Turkish;
Preferences prefs;
M5Canvas canvas(&M5.Display);
MayloEyes::Animation animation;
bool ready = false, settingsReady = false, queued = false, stopping = false;
uint32_t n = 0, seq = 0, bytesRx = 0, target = 0, since = 0, frame = 0;
uint8_t header[HeaderSize];
size_t headerSize = 0;
int16_t* pcm = nullptr;
unsigned expression = 0;

const char* status() {
  const bool en = language == Language::English;
  switch (state) {
    case State::Record: return en ? "Listening... tap to send" : "Dinliyorum... göndermek için dokun";
    case State::Waiting: return en ? "Waiting for Realtime..." : "Realtime yanıtı bekleniyor...";
    case State::Playing: return en ? "Speaking..." : "Konuşuyorum...";
    case State::Error: return en ? "Check USB and bridge. Tap to retry." : "USB ve köprüyü kontrol et.";
    default: return en ? "Tap the face for an expression" : "İfade için yüzüne dokun";
  }
}
void render(uint32_t now) {
  if (!ready) return;
  const bool en = language == Language::English;
  const char* face = expressions[expression];
  if (state == State::Record) face = "curious";
  else if (state == State::Waiting) face = "thinking";
  else if (state == State::Playing) face = "happy";
  canvas.fillScreen(TFT_BLACK);
  MayloEyes::draw(canvas, animation, face, 0.f, 0.f, now);
  canvas.setFont(&fonts::efontJA_16);
  canvas.setTextDatum(middle_center);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(status(), 160, 173);
  canvas.fillRoundRect(8, 197, 140, 35, 7, TFT_DARKGREY);
  canvas.fillRoundRect(156, 197, 156, 35, 7, state == State::Record ? TFT_RED : TFT_DARKGREEN);
  canvas.drawString(en ? "English" : "Türkçe", 78, 214);
  canvas.drawString(state == State::Record ? (en ? "Send" : "Gönder") : (en ? "Talk" : "Konuş"), 234, 214);
  canvas.pushSprite(0, 0);
}
void set(State s) { state = s; since = millis(); }
void put32(uint8_t* p, uint32_t v) {
  for (size_t i = 0; i < 4; i++) p[i] = static_cast<uint8_t>(v >> (8 * i));
}
uint32_t get32(const uint8_t* p) {
  uint32_t v = 0;
  for (size_t i = 0; i < 4; i++) v |= uint32_t(p[i]) << (8 * i);
  return v;
}
bool writeAll(const uint8_t* data, size_t size) {
  const uint32_t start = millis();
  while (size && millis() - start < 2500 && Serial) {
    const size_t chunk = size > 1024 ? 1024 : size;
    const size_t written = Serial.write(data, chunk);
    data += written;
    size -= written;
    if (!written) delay(1);
  }
  return !size;
}
void startCapture() {
  if (!pcm || !Serial) { set(State::Error); return; }
  M5.Speaker.end();
  if (!M5.Mic.begin()) { set(State::Error); return; }
  n = 0; queued = stopping = false;
  set(State::Record);
}
void finishCapture() {
  M5.Mic.end();
  if (n < MinRecord) { set(State::Idle); return; }
  uint8_t h[HeaderSize];
  memcpy(h, AskMagic, 4);
  put32(h + 4, ++seq);
  put32(h + 8, n * sizeof(int16_t));
  h[12] = language == Language::English ? 1 : 0;
  headerSize = bytesRx = target = 0;
  set(State::Waiting);
  render(millis());
  if (!writeAll(h, sizeof(h)) || !writeAll(reinterpret_cast<const uint8_t*>(pcm), n * sizeof(int16_t)))
    set(State::Error);
}
void captureTick() {
  if (queued) {
    if (M5.Mic.isRecording()) {
      if (millis() - since > 10000) { M5.Mic.end(); set(State::Error); }
      return;
    }
    queued = false;
    n += Block;
  }
  if (n >= RecordMax || (stopping && n >= MinRecord)) { finishCapture(); return; }
  queued = M5.Mic.record(pcm + n, Block, Rate, false);
  if (!queued) { M5.Mic.end(); set(State::Error); }
}
void receiveTick() {
  if (millis() - since > 46000 || !Serial) { set(State::Error); return; }
  // Read a bounded amount so face rendering remains responsive.
  for (size_t budget = 0; budget < 8192 && Serial.available(); ++budget) {
    const int raw = Serial.read();
    if (raw < 0) return;
    const uint8_t b = static_cast<uint8_t>(raw);
    if (!target) {
      if (headerSize < 4 && b != static_cast<uint8_t>(ReplyMagic[headerSize])) {
        headerSize = b == static_cast<uint8_t>(ReplyMagic[0]) ? 1 : 0;
        continue;
      }
      header[headerSize++] = b;
      if (headerSize != HeaderSize) continue;
      headerSize = 0;
      const uint32_t length = get32(header + 8);
      if (get32(header + 4) != seq || header[12] != 0) continue;
      if (!length || length % 2 || length > ReplyMax * sizeof(int16_t)) { set(State::Error); return; }
      target = length;
      continue;
    }
    reinterpret_cast<uint8_t*>(pcm)[bytesRx++] = b;
    if (bytesRx % ReplyBlock == 0 || bytesRx == target) {
      const uint8_t ack = 0x06;
      if (!writeAll(&ack, 1)) { set(State::Error); return; }
      since = millis();
    }
    if (bytesRx != target) continue;
    if (!M5.Speaker.begin()) { set(State::Error); return; }
    M5.Speaker.setVolume(96);
    if (M5.Speaker.playRaw(pcm, target / sizeof(int16_t), Rate, false, 1, 0))
      set(State::Playing);
    else { M5.Speaker.end(); set(State::Error); }
    return;
  }
}
}

void setup() {
  Serial.setRxBufferSize(8192);
  Serial.setTxTimeoutMs(150);
  Serial.begin(921600);
  auto config = M5.config();
  config.internal_mic = true;
  config.internal_spk = true;
  M5.begin(config);
  M5.Mic.end();
  M5.Speaker.end();
  if (M5.Display.width() < M5.Display.height()) M5.Display.setRotation(1);
  canvas.setColorDepth(16);
  canvas.setPsram(true);
  ready = canvas.createSprite(320, 240) != nullptr;
  pcm = static_cast<int16_t*>(heap_caps_malloc(ReplyMax * sizeof(int16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  settingsReady = prefs.begin("maylo-voice", false);
  if (settingsReady) language = MayloUi::fromStored(prefs.getUChar("language", 0));
  if (!pcm) set(State::Error);
  render(millis());
}

void loop() {
  M5.update();
  const auto tap = M5.Touch.getDetail();
  if (tap.wasPressed() && tap.x >= 0 && tap.x < 320 && tap.y >= 0 && tap.y < 240) {
    if (tap.y >= 196 && tap.x >= 152) {
      if (state == State::Record) stopping = true;
      else if (state == State::Idle || state == State::Error) startCapture();
    } else if (state == State::Idle || state == State::Error) {
      if (tap.y >= 196) {
        language = MayloUi::toggle(language);
        if (settingsReady) prefs.putUChar("language", MayloUi::store(language));
      } else { expression = (expression + 1) % (sizeof(expressions) / sizeof(expressions[0])); }
    }
  }
  if (state == State::Record) captureTick();
  else if (state == State::Waiting) receiveTick();
  else if (state == State::Playing && !M5.Speaker.isPlaying(0) && millis() - since > 120) {
    M5.Speaker.end(); set(State::Idle);
  } else if (state == State::Idle || state == State::Error) {
    for (size_t i = 0; i < 8192 && Serial.available(); ++i) Serial.read();
  }
  const uint32_t now = millis();
  if (now - frame >= 33) { frame = now; render(now); }
  delay(1);
}
