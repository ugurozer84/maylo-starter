#pragma once
#include <cstring>
#include <cstdint>
struct Preferences {
 inline static uint8_t saved=0; inline static unsigned writes=0;
 bool begin(const char* ns,bool ro){assert(std::strcmp(ns,"maylo-starter")==0 && !ro); return true;}
 uint8_t getUChar(const char* key,uint8_t){assert(std::strcmp(key,"language")==0); return saved;}
 unsigned putUChar(const char* key,uint8_t v){assert(std::strcmp(key,"language")==0); saved=v; ++writes; return 1;}
};
