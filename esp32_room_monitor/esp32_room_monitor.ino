#include <Arduino.h>
#include "monitor.hpp"
#include "tmp36.hpp"

namespace {
constexpr int sensor_pin = 34;
constexpr int alarm_pin = 18;
constexpr uint32_t period_ms = 1000;
uint32_t last_sample;
room::Monitor monitor;
}

void setup() {
  pinMode(alarm_pin, OUTPUT);
  digitalWrite(alarm_pin, LOW);
  analogSetPinAttenuation(sensor_pin, ADC_11db);
  Serial.begin(115200);
  last_sample = millis() - period_ms;
}

void loop() {
  const uint32_t now = millis();
  if (now - last_sample < period_ms) return;
  last_sample = now;
  const auto sample = room::tmp36_centi(analogReadMilliVolts(sensor_pin));
  if (!sample) {
    Serial.println("Invalid sensor voltage; retaining last alarm state");
    return;
  }
  const auto reading = monitor.push(*sample);
  if (!reading) return;
  digitalWrite(alarm_pin, reading->alarm ? HIGH : LOW);
  Serial.printf("sample=%d cC average=%d cC alarm=%s\n",
                *sample, reading->average_centi, reading->alarm ? "ON" : "OFF");
}
