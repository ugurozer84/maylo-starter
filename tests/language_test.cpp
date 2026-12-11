#include "../MayloStarter/Language.h"
#include <cassert>
#include <cstring>
using namespace MayloUi;
int main() {
  assert(fromStored(0) == Language::Turkish);
  assert(fromStored(1) == Language::English);
  assert(fromStored(255) == Language::Turkish);
  assert(fromStored(store(toggle(Language::Turkish))) == Language::English);
  assert(fromStored(store(toggle(Language::English))) == Language::Turkish);
  assert(std::strcmp(text(Language::Turkish).selector, "Dil: Türkçe") == 0);
  assert(std::strcmp(text(Language::English).selector, "Language: English") == 0);
  assert(touch(10, 195) == Action::NextExpression);
  assert(touch(10, 196) == Action::ToggleLanguage);
  assert(touch(319, 239) == Action::ToggleLanguage);
  assert(touch(320, 240) == Action::None);
  assert(touch(-1, 0) == Action::None);
}
