# Embedded Temperature Monitor

AI-assisted C++17 room-temperature monitor with a local LED alarm. The core keeps a fixed four-sample moving average, and holds the LED on after the average reaches 30 °C until the average drops below 28 °C. An out-of-range input leaves the latest valid state unchanged.

## Run the host demo and tests

Run the entire host verification suite with `sh check.sh` (C++17 compiler required). The script leaves no binaries in the repository and checks both CLI rejection paths.

To run the demo and test binaries individually, from this directory:

```sh
g++ -std=c++17 -Wall -Wextra -Werror demo.cpp -o /tmp/room-monitor
/tmp/room-monitor 2500 2500 3400 3400 3400 2600 2600 2600 2600
g++ -std=c++17 -Wall -Wextra -Werror tests.cpp -o /tmp/room-monitor-tests
g++ -std=c++17 -Wall -Wextra -Werror -Ihost_test host_test/adapter_tests.cpp -o /tmp/room-adapter-tests
/tmp/room-monitor-tests
/tmp/room-adapter-tests
cmp monitor.hpp esp32_room_monitor/monitor.hpp
```

Inputs are centidegrees Celsius, so 2500 is 25 °C. The host harness actually compiles the sketch against a small Arduino API stub. It checks conversion, invalid voltage handling, one-second non-blocking sampling (including clock rollover), LED activation and recovery. It does **not** emulate ADC electrical behavior or certify board compatibility.

## Optional board bring-up (not hardware-verified)

Target: classic ESP32 DevKit with GPIO34 and GPIO18, TMP36 sensor, LED, and a 330 Ω series resistor. With power off, connect TMP36 supply to 3.3 V, ground to board ground and the signal to GPIO34; check pin orientation against the sensor datasheet first. Connect GPIO18 through the resistor to the LED anode and connect the cathode to ground. Open `esp32_room_monitor/esp32_room_monitor.ino` in the Arduino IDE with a C++17-capable Espressif ESP32 board package, then use Serial Monitor at 115200 baud. Never feed 5 V directly into the ADC pin.

The adapter uses calibrated millivolts and the TMP36's 500 mV offset and 10 mV/°C scale. It rejects values below 150 mV (conservative lower range for the selected ESP32 ADC setting) or above 1750 mV, so the hardware adapter intentionally covers −35 °C to 125 °C. This lab does not detect every possible disconnected-sensor condition; do not use it as a safety alarm.

- [Espressif Arduino-ESP32 ADC docs](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [Analog Devices TMP36 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/tmp35_36_37.pdf)
