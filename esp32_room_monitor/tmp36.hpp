#pragma once
#include <cstdint>
#include <optional>

namespace room {
// Conservative lower bound for the classic ESP32 ADC at 11 dB.
inline std::optional<int> tmp36_centi(std::uint32_t mv) {
  if (mv < 150 || mv > 1750) return std::nullopt;
  return static_cast<int>((static_cast<std::int32_t>(mv) - 500) * 10);
}
}
