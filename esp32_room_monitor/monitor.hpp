#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace room {
struct Reading { int average_centi; bool alarm; };

class Monitor {
  std::array<int, 4> samples_{};
  std::size_t count_ = 0;
  std::size_t next_ = 0;
  std::int32_t sum_ = 0;
  bool alarm_ = false;

public:
  // Sensor range -40.00 to 125.00 C. Invalid readings leave state unchanged.
  std::optional<Reading> push(int centi) {
    if (centi < -4000 || centi > 12500) return std::nullopt;
    if (count_ == samples_.size()) sum_ -= samples_[next_];
    else ++count_;
    samples_[next_] = centi;
    sum_ += centi;
    next_ = (next_ + 1) % samples_.size();
    auto n = static_cast<std::int32_t>(count_);
    // Compare the exact mean; alarm clears below 28 C after tripping at 30 C.
    if (sum_ >= 3000L * n) alarm_ = true;
    else if (sum_ < 2800L * n) alarm_ = false;
    return Reading{static_cast<int>(sum_ / n), alarm_};
  }
};
}
