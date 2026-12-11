#pragma once
#include <cstdint>

namespace MayloUi {
enum class Language : uint8_t { Turkish, English };
constexpr Language fromStored(uint8_t value) {
  return value == 1 ? Language::English : Language::Turkish;
}
constexpr uint8_t store(Language lang) {
  return lang == Language::English ? 1 : 0;
}
constexpr Language toggle(Language lang) {
  return lang == Language::Turkish ? Language::English : Language::Turkish;
}
struct Text { const char* selector; const char* hint; };
constexpr Text text(Language lang) {
  return lang == Language::Turkish
    ? Text{"Dil: Türkçe", "İfade için yüzüne dokun"}
    : Text{"Language: English", "Tap the face for an expression"};
}
enum class Action { None, ToggleLanguage, NextExpression };
constexpr Action touch(int x, int y) {
  return (x < 0 || x >= 320 || y < 0 || y >= 240) ? Action::None
       : y >= 196 ? Action::ToggleLanguage : Action::NextExpression;
}
}
