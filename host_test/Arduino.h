#pragma once
#include <cstdint>
#include <string>
using std::uint32_t;
enum { LOW, HIGH, OUTPUT, ADC_11db };
void pinMode(int, int);
void digitalWrite(int, int);
void analogSetPinAttenuation(int, int);
uint32_t millis();
uint32_t analogReadMilliVolts(int);
struct SerialStub {
  std::string last;
  void begin(unsigned);
  void println(const char*);
  void printf(const char*, ...);
};
extern SerialStub Serial;
