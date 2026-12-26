// Decides when it is worth looking for a position and when to report, without any Arduino code, so
// that it can be tested on a computer. The satellite receiver uses far more than everything else,
// so it rests while the asset stands still.
#pragma once
#include <math.h>
#include <stdint.h>

#include "nmea.h"

constexpr uint8_t MOVES_NEEDED = 5;                 // seconds with movement in them: it may be elsewhere now
constexpr int HANDLED_MOVES = 3;                    // moved in this many looks ...
constexpr uint32_t HANDLED_WITHIN_MS = 10000;       // ... within this time: not just a bump or a gust
constexpr uint32_t CALM_MS = 3 * 60000UL;           // still for so long: the trip is over (longer than a red light)
constexpr uint32_t DISTURBED_MS = 5 * 60000UL;      // "disturbed" is said for so long, or until it was heard
constexpr uint32_t FIRST_LOOK_MS = 3 * 60000UL;     // the first position of a trip
constexpr uint32_t ON_THE_WAY_MS = 10 * 60000UL;    // the next ones
constexpr uint32_t ON_THE_SPOT_MS = 60 * 60000UL;   // it shakes but stays where it is, such as a running generator
constexpr uint32_t TRY_AGAIN_MS = 6 * 3600000UL;    // stands still and has no good position, such as under a roof
constexpr uint32_t CHECK_ANYWAY_MS = 24 * 3600000UL;  // in case it was moved too gently to be felt
constexpr uint32_t SETTLE_MS = 60000;               // time to put it in its place after power-up
constexpr float ELSEWHERE_M = 100;                  // further apart than the error of two positions
constexpr uint8_t SPOTS_NEEDED = 3;                 // positions in a row at the same place

// How far two readings in a row have to differ, in steps of the accelerometer's wake-up limit, for
// a sensitivity of 1 to 10. One step is 1/64 of its 2 g range.
inline uint8_t wakeSteps(int32_t sensitivity) {
  static const uint8_t steps[10] = {32, 24, 16, 12, 8, 6, 4, 3, 2, 1};
  return steps[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
}

// Metres between two positions that are not half the world apart. Good to a percent or so.
inline float metresBetween(const Position& a, const Position& b) {
  constexpr float METRES_PER_STEP = 1.1132f;  // 1/100000 of a degree
  int32_t east = b.longitude - a.longitude;
  if (east > 18000000) east -= 36000000;
  if (east < -18000000) east += 36000000;
  const float middle = (a.latitude / 2 + b.latitude / 2) * 1e-5f * 0.0174533f;
  const float x = east * METRES_PER_STEP * cosf(middle), y = (b.latitude - a.latitude) * METRES_PER_STEP;
  return sqrtf(x * x + y * y);
}

enum class Moving : uint8_t { kNo, kYes, kUnknown };

class AssetWatch {
 public:
  // Nothing counts as handling for a while: it is being put in its place.
  void settle(uint32_t now) {
    settling_ = true;
    settleFrom_ = now;
  }

  // Called about once a second with whether anything moved since the last call.
  void look(bool moved, uint32_t now) {
    if (settling_ && now - settleFrom_ >= SETTLE_MS) settling_ = false;
    if (moved) {
      count(sinceTry_);
      count(sinceFix_);
      lastMove_ = now;
      if (!trip_ && handled(now) && !settling_) startTrip(now);
    }
    if (sinceFix_ < MOVES_NEEDED) heldAt_ = now;
    if (trip_ && now - lastMove_ >= CALM_MS) {
      trip_ = false;
      seen_ = 0;
      arrived_ = sinceFix_ >= MOVES_NEEDED;  // tell where it stands now
    }
    if (disturbed_ && told_ && now - disturbedAt_ >= DISTURBED_MS) disturbed_ = false;
  }

  // Whether there is something to report before its time. seldom: the battery is low.
  bool news(uint32_t now, bool seldom) const {
    if (started_) return true;
    if (seldom) return trip_ && now - lastReport_ >= ON_THE_SPOT_MS;
    if (arrived_) return true;
    if (!trip_) return false;
    return now - lastReport_ >= (spots_ >= SPOTS_NEEDED ? ON_THE_SPOT_MS : firstLook_ ? FIRST_LOOK_MS : ON_THE_WAY_MS);
  }

  // Whether to switch the satellite receiver on before this report. canFeel is false when the
  // accelerometer does not work: then every report gets a try.
  bool worthTrying(uint32_t now, bool canFeel) const {
    if (started_) return false;  // it has hardly gone anywhere yet, and the news should not wait
    if (!tried_ || !canFeel || sinceTry_ >= MOVES_NEEDED) return true;
    if (now - lastTry_ >= CHECK_ANYWAY_MS) return true;
    return !(found_ && sinceFix_ < MOVES_NEEDED) && now - lastTry_ >= TRY_AGAIN_MS;
  }

  // The search is over. found is null if there was no position.
  void tried(uint32_t now, const Position* found) {
    tried_ = true;
    lastTry_ = now;
    sinceTry_ = 0;
    moving_ = Moving::kUnknown;
    if (!found) return;
    if (found_) {
      const bool elsewhere = metresBetween(place_, *found) > ELSEWHERE_M;
      moving_ = elsewhere ? Moving::kYes : Moving::kNo;
      if (elsewhere) spots_ = 0;
      else if (trip_) count(spots_);
    }
    // On the spot the first position is kept to measure from. Otherwise something that creeps along
    // slowly would never count as moved.
    if (!found_ || moving_ == Moving::kYes || !trip_) place_ = *found;
    newest_ = *found;
    found_ = true;
    sinceFix_ = 0;
    heldAt_ = foundAt_ = now;
  }

  bool hasPosition() const { return found_; }
  const Position& position() const { return newest_; }

  // For how many minutes the last position may have been wrong. 0 while it has hardly moved since.
  // Without the accelerometer nobody knows that, so the age counts from the position itself.
  uint32_t positionAgeMin(uint32_t now, bool canFeel) const { return (now - (canFeel ? heldAt_ : foundAt_)) / 60000; }

  // Whether it is on its way. Shaking alone doesn't tell: a running engine shakes too. So it takes
  // two positions, unless it stands still.
  Moving moving(bool canFeel) const {
    if (canFeel && !trip_) return Moving::kNo;
    return moving_;
  }

  bool disturbed() const { return disturbed_; }

  // A report went out, and arrived or not. What it said is over.
  void reported(uint32_t now, bool delivered) {
    if (!started_) firstLook_ = false;
    if (delivered && disturbed_) told_ = true;
    started_ = arrived_ = false;
    lastReport_ = now;
    moving_ = Moving::kUnknown;  // the next one needs a new position
  }

 private:
  static void count(uint8_t& n) { if (n < 255) n++; }

  void startTrip(uint32_t now) {
    trip_ = started_ = firstLook_ = disturbed_ = true;
    told_ = arrived_ = false;
    disturbedAt_ = now;
    spots_ = 0;
  }

  // Notes this movement, and says whether there were enough of them close together.
  bool handled(uint32_t now) {
    for (int i = HANDLED_MOVES - 1; i > 0; i--) moves_[i] = moves_[i - 1];
    moves_[0] = now;
    if (seen_ < HANDLED_MOVES) seen_++;
    return seen_ == HANDLED_MOVES && now - moves_[HANDLED_MOVES - 1] <= HANDLED_WITHIN_MS;
  }

  Position place_, newest_;
  uint32_t moves_[HANDLED_MOVES] = {};  // the last movements, newest first
  int seen_ = 0;
  uint8_t sinceTry_ = 0, sinceFix_ = 0, spots_ = 0;
  uint32_t lastTry_ = 0, foundAt_ = 0, heldAt_ = 0, lastMove_ = 0, lastReport_ = 0, disturbedAt_ = 0, settleFrom_ = 0;
  bool tried_ = false, found_ = false, settling_ = false;
  bool trip_ = false, started_ = false, firstLook_ = false, arrived_ = false, disturbed_ = false, told_ = true;
  Moving moving_ = Moving::kUnknown;
};
