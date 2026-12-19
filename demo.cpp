#include "monitor.hpp"
#include <charconv>
#include <iomanip>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: room-monitor <temperature in hundredths of a degree C> ...\n";
    return 2;
  }
  room::Monitor monitor;
  for (int i = 1; i < argc; ++i) {
    std::string_view token(argv[i]);
    int value = 0;
    const auto end = token.data() + token.size();
    auto parsed = std::from_chars(token.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
      std::cerr << "Invalid reading: " << token << '\n';
      return 2;
    }
    const auto reading = monitor.push(value);
    if (!reading) {
      std::cerr << "Reading outside sensor range: " << token << '\n';
      return 2;
    }
    std::cout << std::fixed << std::setprecision(2) << value / 100.0 << " C, average "
              << reading->average_centi / 100.0 << " C, "
              << (reading->alarm ? "ALARM" : "OK") << '\n';
  }
}
