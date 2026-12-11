#pragma once
#include <cstdint>
#include <vector>
#include <string>
inline uint32_t now = 0;
inline uint32_t millis(){return now;}
inline void delay(int t){now+=t;}
constexpr int TFT_BLACK=0,TFT_WHITE=1,TFT_DARKGREY=2,middle_center=0;
namespace fonts { inline int efontJA_16; }
struct Tap { int x=0,y=0; bool pressed=false; bool wasPressed() const { return pressed; } };
struct Display { int width(){return 320;} int height(){return 240;} void setRotation(int){} };
struct Board { struct Config {bool internal_mic=true,internal_spk=true;}; Config config(){return{};} struct Display Display; void begin(Config c){assert(!c.internal_mic && !c.internal_spk);} struct {Tap detail; const Tap& getDetail(){return detail;}} Touch; void update(){} };
inline Board M5;
inline std::vector<std::string> strings;
struct M5Canvas {
 explicit M5Canvas(Display*){} void setColorDepth(int){} void setPsram(bool){} void* createSprite(int,int){return this;}
 void fillScreen(int){} void setFont(int*){} void setTextDatum(int){} void setTextColor(int){}
 void drawString(const char* s,int,int){strings.emplace_back(s);} void pushSprite(int,int){}
 template<class...A> void fillRoundRect(A...){} template<class...A> void drawRoundRect(A...){}
 template<class...A> void fillTriangle(A...){} template<class...A> void fillCircle(A...){}
 template<class...A> void setClipRect(A...){} void clearClipRect(){}
};
