// Arithmetic and rules of the well level sensor. It uses no Arduino code, so it can also be
// tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace well {

// The sender lets 4 mA through with no water above it, and 20 mA at the top of its range.
constexpr int32_t kZeroUa = 4000;
constexpr int32_t kSpanUa = 16000;
constexpr int32_t kSenseOhm = 100;

// Well outside that range something is wrong: no power, a cut cable, water in the cable, a short,
// or more water than the sender is made for. An uncut D0 pin reads above 24 mA at any level.
constexpr int32_t kLowestUa = 3600;
constexpr int32_t kHighestUa = 21000;
constexpr int32_t kShortUa = 23000;    // switch the sender off at once
constexpr int32_t kStillUa = 40;       // two looks this close together: the sender has settled

// Mean of the middle half of the readings. Leaves out strays, and evens out the step-up board's
// ripple. Sorts the list in place.
inline uint16_t middleMean(uint16_t* values, size_t count) {
  if (count == 0) return 0;
  for (size_t i = 1; i < count; i++) {
    const uint16_t v = values[i];
    size_t j = i;
    for (; j > 0 && values[j - 1] > v; j--) values[j] = values[j - 1];
    values[j] = v;
  }
  const size_t from = count / 4, to = count - from;
  uint32_t sum = 0;
  for (size_t i = from; i < to; i++) sum += values[i];
  return static_cast<uint16_t>((sum + (to - from) / 2) / (to - from));
}

// 12 bits over 3.0 V, across the sense resistor
inline int32_t microamps(uint16_t raw) { return (static_cast<int32_t>(raw) * (3000 * 1000 / kSenseOhm) + 2048) / 4096; }

inline bool plausible(int32_t ua) { return ua >= kLowestUa && ua <= kHighestUa; }

// Water above the sender in millimetres. offsetMm is added at the end. Never below 0.
inline int32_t waterMm(int32_t ua, int32_t rangeMm, int32_t offsetMm) {
  const int64_t top = static_cast<int64_t>(ua - kZeroUa) * rangeMm;
  const int64_t v = (top + (top < 0 ? -kSpanUa : kSpanUa) / 2) / kSpanUa + offsetMm;
  return v < 0 ? 0 : v > INT32_MAX ? INT32_MAX : static_cast<int32_t>(v);
}

// From the cover down to the water. With no water above the sender the water is at least this far.
inline int32_t distanceMm(int32_t waterMm, int32_t emptyMm) { return waterMm >= emptyMm ? 0 : emptyMm - waterMm; }

// Level in tenths of a percent, 0 to 1000, or -1 if the two settings make no sense.
inline int32_t tenthsPercent(int32_t waterMm, int32_t emptyMm, int32_t fullMm) {
  if (fullMm >= emptyMm) return -1;
  const int64_t full = emptyMm - fullMm;
  const int64_t v = (static_cast<int64_t>(waterMm) * 1000 + full / 2) / full;
  return v > 1000 ? 1000 : static_cast<int32_t>(v);
}

// Says "low" once the level has stayed below the limit for a while, so that a short run of the
// pump does not set it off. It ends when the level is 5% of the well above the limit.
class LowWatch {
 public:
  bool update(int32_t tenths, int32_t lowPercent, uint32_t delayMs, uint32_t now) {
    const int32_t limit = lowPercent <= 0 ? 0 : lowPercent > 100 ? 1000 : lowPercent * 10;
    if (limit == 0 || tenths < 0) {
      below_ = low_ = false;
    } else if (low_) {
      if (tenths >= (limit + 50 > 1000 ? 1000 : limit + 50)) below_ = low_ = false;
    } else if (tenths >= limit) {
      below_ = false;
    } else {
      if (!below_) since_ = now;
      below_ = true;
      low_ = now - since_ >= delayMs;
    }
    return low_;
  }
  // Without a good reading there is nothing to say about the water.
  void unknown() { below_ = low_ = false; }
  bool low() const { return low_; }

 private:
  bool below_ = false, low_ = false;
  uint32_t since_ = 0;
};

// Two bad looks in a row make a fault, and one good look ends it.
class FaultWatch {
 public:
  bool update(bool good) {
    bad_ = good ? 0 : bad_ < 2 ? bad_ + 1 : 2;
    return fault();
  }
  bool fault() const { return bad_ >= 2; }

 private:
  uint8_t bad_ = 0;
};

// Decides when the sender's current can be believed, from one short mean after another.
class Settling {
 public:
  // Returns true when the look is over.
  bool add(int32_t ua, uint32_t sincePowerMs, uint32_t warmUpMs, uint32_t longestMs) {
    const int32_t change = any_ ? (ua > last_ ? ua - last_ : last_ - ua) : INT32_MAX;
    last_ = ua;
    any_ = true;
    if (ua >= kShortUa) return true;
    if (sincePowerMs >= longestMs) return true;
    return sincePowerMs >= warmUpMs && change <= kStillUa;
  }
  int32_t microamps() const { return last_; }

 private:
  bool any_ = false;
  int32_t last_ = 0;
};

}  // namespace well
