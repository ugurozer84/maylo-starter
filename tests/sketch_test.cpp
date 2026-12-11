#include <cassert>
#include "../MayloStarter/MayloStarter.ino"
bool has(const char* s) {for(auto& v:strings) if(v==s) return true; return false;}
int main() {
  setup(); assert(has("Dil: Türkçe")); strings.clear();
  M5.Touch.detail={160,214,true}; now+=35; loop();
  assert(has("Language: English")); assert(Preferences::saved==1 && Preferences::writes==1);
  // Simulate power-cycle with the saved Preferences stored separately.
  strings.clear(); language=Language::Turkish; setup();
  assert(has("Language: English"));
  M5.Touch.detail={160,100,true}; now+=35; loop();
  assert(expression==1 && Preferences::writes==1);
  M5.Touch.detail={160,214,true}; now+=35; loop();
  assert(Preferences::saved==0 && Preferences::writes==2);
}
