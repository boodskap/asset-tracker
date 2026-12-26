// Asset tracker: a solar box on a trailer, a tool store or a generator that tells the home receiver
// or a LoRaWAN gateway where it is, and when somebody starts to move it. For things, never for
// following people. For a Seeed XIAO nRF52840 Sense, whose accelerometer is built in, with a
// Wio-SX1262 radio and an L76K satellite receiver.
#include "sensor_node.h"

#include "asset_watch.h"
#include "satellites.h"
#include "wake_up.h"

constexpr uint32_t CHECK_EVERY_MS = 60000;  // how often the accelerometer is checked, or tried again
constexpr uint8_t FAULT_AFTER = 3;          // failures in a row before it says that it needs checking

AssetWatch watch;
bool feeling = false;  // the accelerometer runs with the limit below
uint8_t limitNow = 0;
uint8_t failedChecks = 0, silentSearches = 0;
uint32_t lastCheck = 0;
bool batteryIsLow = false;

// Starts the accelerometer, and starts it again if it stopped or the sensitivity was changed.
void keepFeeling() {
  const uint8_t wanted = wakeSteps(setting(sensorlink::kSensitivity));
  const bool changed = wanted != limitNow;
  if (!changed && millis() - lastCheck < CHECK_EVERY_MS) return;
  lastCheck = millis();
  if (feeling && !changed && wakeup::healthy(wanted)) {
    failedChecks = 0;
    return;
  }
  limitNow = wanted;
  feeling = wakeup::start(wanted);
  if (feeling) failedChecks = 0;
  else if (failedChecks < FAULT_AFTER) failedChecks++;
}

void prepareSensor() {
  satellites::rest();
  pinMode(PIN_PDM_PWR, OUTPUT);  // the board's microphone is never used, so it stays off
  digitalWrite(PIN_PDM_PWR, LOW);
  watch.settle(millis());
}

// sensor_node.h asks this every second while the tracker sleeps.
bool reportNow() {
  keepFeeling();
  bool answers = true;
  const bool moved = feeling && wakeup::moved(answers);
  if (!answers) feeling = false;  // keepFeeling() starts it again at its next check
  watch.look(moved, millis());
  return watch.news(millis(), batteryIsLow);
}

void measure(sensorlink::Report& report, float) {
  batteryIsLow = report.batteryMv < BATTERY_SAVE_MV;
  if (report.batteryMv >= BATTERY_STOP_MV && watch.worthTrying(millis(), feeling)) {
    Position position;
    const Search result = satellites::find(position);
    if (result != Search::kSilent) silentSearches = 0;
    else if (silentSearches < FAULT_AFTER) silentSearches++;
    watch.tried(millis(), result == Search::kFound ? &position : nullptr);
  }
  // The receiver shows only the newest report, so the last known position is sent every time, with
  // its age.
  if (watch.hasPosition()) {
    report.values.add(sensorlink::kLatitude, watch.position().latitude);
    report.values.add(sensorlink::kLongitude, watch.position().longitude);
    report.values.add(sensorlink::kPositionAge, watch.positionAgeMin(millis(), feeling));
  }
  const Moving moving = watch.moving(feeling);
  if (moving != Moving::kUnknown) report.values.add(sensorlink::kMoving, moving == Moving::kYes);
  if (feeling) report.values.add(sensorlink::kDisturbed, watch.disturbed());
  if (failedChecks >= FAULT_AFTER || silentSearches >= FAULT_AFTER) report.values.add(sensorlink::kSensorFault, 1);
}

void reported(bool delivered) { watch.reported(millis(), delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
