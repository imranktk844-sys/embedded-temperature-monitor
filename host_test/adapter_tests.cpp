#include "Arduino.h"
#include "../esp32_room_monitor/esp32_room_monitor.ino"
#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <iostream>
#include <limits>
SerialStub Serial;
namespace {
uint32_t time_ms;
uint32_t voltage;
int alarm_state;
unsigned reads;
void at(uint32_t now, uint32_t mv) { time_ms = now; voltage = mv; loop(); }
}
void pinMode(int pin, int mode) { assert(pin == 18 && mode == OUTPUT); }
void digitalWrite(int pin, int state) { assert(pin == 18); alarm_state = state; }
void analogSetPinAttenuation(int pin, int atten) { assert(pin == 34 && atten == ADC_11db); }
uint32_t millis() { return time_ms; }
uint32_t analogReadMilliVolts(int pin) { assert(pin == 34); ++reads; return voltage; }
void SerialStub::begin(unsigned baud) { assert(baud == 115200); }
void SerialStub::println(const char* v) { last = v; }
void SerialStub::printf(const char* fmt, ...) {
  char message[128];
  va_list args;
  va_start(args, fmt);
  std::vsnprintf(message, sizeof(message), fmt, args);
  va_end(args);
  last = message;
}
int main() {
  using room::tmp36_centi;
  assert(tmp36_centi(750) == 2500 && tmp36_centi(500) == 0);
  assert(tmp36_centi(150) == -3500 && tmp36_centi(1750) == 12500);
  assert(!tmp36_centi(149) && !tmp36_centi(1751) &&
         !tmp36_centi(std::numeric_limits<uint32_t>::max()));
  time_ms = std::numeric_limits<uint32_t>::max() - 499;
  setup();
  at(time_ms, 750);
  assert(reads == 1 && alarm_state == LOW && Serial.last.find("sample=2500") != std::string::npos);
  at(499, 850);
  assert(reads == 1);
  at(500, 850);
  assert(reads == 2 && alarm_state == HIGH);
  at(1500, 0);
  assert(alarm_state == HIGH && Serial.last.find("Invalid") != std::string::npos);
  at(2500, 770); at(3500, 770); at(4500, 770);
  assert(alarm_state == HIGH);
  at(5500, 770);
  assert(alarm_state == LOW && Serial.last.find("average=2700") != std::string::npos);
  std::cout << "5 adapter checks passed: conversion, limits, cadence and rollover, alarm, invalid input and recovery\n";
}
