# Project report: Embedded Temperature Monitor
**Status:** C++17 host simulation verified on 19 December 2026; physical ESP32 not tested.

## Objective
Build a civilian room-temperature monitor with a local LED indicator. A noisy reading near the threshold should not cause the indicator to flicker, and invalid input must not silently replace the last valid reading.

## Design
The ESP32 sketch reads the TMP36 sensor on GPIO34 once per second without blocking. The sensor adapter converts millivolts into hundredths of a degree Celsius. The monitor keeps the latest four valid samples in a fixed-size buffer, compares their exact average to the thresholds, and drives the LED on GPIO18. At start-up the average uses the samples received so far.

- **Switch on:** average at least 30 °C.
- **Switch off:** average strictly below 28 °C.
- **Invalid voltage:** log a warning and retain the previous LED state.

The host CLI takes values in hundredths of a degree Celsius. For example, four successive inputs of 2500, 2500, 3400 and 3400 average 29.50 °C and keep the LED off. The next 3400 input moves the average to 31.75 °C and switches it on. It remains on at exactly 28.00 °C and switches off when the average reaches 26.00 °C.

## Verification
| Check | Observed result |
| --- | --- |
| Five C++ core cases | Passed: start-up, rolling window, threshold boundary, invalid readings, and sensor range. |
| Five host adapter checks | Passed: voltage conversion and bounds, sampling with clock rollover, LED switching, and preserving state after invalid input. |
| Two CLI rejection checks | Non-numeric and out-of-range inputs returned non-zero exit codes. |
| Physical ESP32 and TMP36 | Not tested; host harness uses Arduino API stubs and does not model real ADC behavior. |

Run all host checks with `sh check.sh`. Reproduce the demo separately with the commands in [README.md](README.md). Source: [monitor core](monitor.hpp), [ESP32 sketch](esp32_room_monitor/esp32_room_monitor.ino), and [adapter tests](host_test/adapter_tests.cpp).

## Limits and next step
The sketch restricts usable voltage to 150–1750 mV (about −35 to 125 °C); it cannot detect every disconnected-sensor condition. This is a learning lab, not a safety alarm. Next, compile with the ESP32 board toolchain and check the LED and temperature reading against a reference thermometer on a real board.
