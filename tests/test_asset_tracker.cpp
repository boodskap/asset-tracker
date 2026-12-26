// Checks the satellite sentences and the decisions of the tracker on a computer.
#include <cstdio>
#include <cstdlib>
#include <string>

#include "../firmware/asset_tracker/asset_watch.h"
#include "../firmware/asset_tracker/nmea.h"

#define CHECK(x) do { if (!(x)) { printf("line %d failed: %s\n", __LINE__, #x); exit(1); } } while (0)

static std::string sentence(const std::string& body) {
  unsigned sum = 0;
  for (char c : body) sum ^= static_cast<unsigned char>(c);
  char end[8];
  snprintf(end, sizeof(end), "*%02X\r\n", sum);
  return "$" + body + end;
}
static int feed(NmeaReader& r, const std::string& text) {
  int n = 0;
  for (char c : text) n += r.take(c);
  return n;
}
static std::string gga(const char* lat, const char* ns, const char* lon, const char* ew, const char* quality = "1", const char* hdop = "1.10") {
  return sentence(std::string("GNGGA,081530.000,") + lat + "," + ns + "," + lon + "," + ew + "," + quality + ",08," + hdop + ",12.3,M,-86.1,M,,");
}
static const std::string STRONG = sentence("GPGSV,1,1,04,01,40,083,46,02,17,308,41,12,07,344,39,14,22,228,45");
static const std::string WEAK = sentence("GPGSV,1,1,04,01,40,083,,02,17,308,12,12,07,344,,14,22,228,30");

static void testSentences() {
  NmeaReader r;
  CHECK(!r.talks());
  CHECK(feed(r, gga("1304.96200", "N", "08016.24200", "E")) == 1);
  CHECK(r.talks() && r.hasFix());
  CHECK(r.position().latitude == 1308270 && r.position().longitude == 8027070 && r.position().hdop == 110);
  CHECK(feed(r, gga("3352.1280", "S", "15112.5580", "E")) == 1);  // 4 decimals, south
  CHECK(r.position().latitude == -3386880 && r.position().longitude == 15120930);
  CHECK(feed(r, gga("4042.76800", "N", "07400.36000", "W")) == 1);
  CHECK(r.position().longitude == -7400600);

  // No position: empty fields, quality 0, nonsense, or damage on the way
  CHECK(feed(r, sentence("GNGGA,,,,,,0,00,25.5,,,,,,")) == 0 && !r.hasFix());
  CHECK(feed(r, gga("1304.96200", "N", "08016.24200", "E", "0")) == 0);
  CHECK(feed(r, gga("1375.00000", "N", "08016.24200", "E")) == 0);
  CHECK(feed(r, gga("9104.00000", "N", "08016.24200", "E")) == 0);
  CHECK(feed(r, gga("13a4.96200", "N", "08016.24200", "E")) == 0);
  std::string damaged = gga("1304.96200", "N", "08016.24200", "E");
  damaged[25] = '7';
  CHECK(feed(r, damaged) == 0);
  CHECK(feed(r, "$" + std::string(300, 'A') + "*00\r\n") == 0);
  CHECK(feed(r, "$\r\n$*00\r\n$,,,*2C\r\n") == 0);
  // One that was cut off by the start of the next
  CHECK(feed(r, "$GNGGA,0815" + gga("1304.96200", "N", "08016.24200", "E")) == 1);

  // Random noise must not crash it or pass as a position
  NmeaReader noisy;
  srand(1);
  for (int i = 0; i < 2000000; i++) CHECK(!noisy.take("$*,.\r\n0123456789ABCDEFGNSV"[rand() % 27]));
}

static void testSatellites() {
  NmeaReader r;
  feed(r, STRONG);
  CHECK(r.strongSatellites() == 4);
  feed(r, sentence("BDGSV,2,1,05,01,40,083,30,02,17,308,30,12,07,344,30,14,22,228,30") + sentence("BDGSV,2,2,05,21,40,083,30"));
  CHECK(r.strongSatellites() == 9);
  feed(r, WEAK);  // a new round replaces the old one
  CHECK(r.strongSatellites() == 6);
}

static Search run(PositionSearch& s, NmeaReader& r, uint32_t from, const std::string& eachSecond, uint32_t& spent) {
  for (spent = 0; spent < 300000; spent += 1000) {
    for (char c : eachSecond) if (r.take(c)) s.add(r.position());
    const Search now = s.look(from + spent, r);
    if (now != Search::kGoOn) return now;
  }
  return Search::kGoOn;
}

static void testSearch() {
  const uint32_t late = 0xFFFFF000u;  // the clock runs over during the search
  const std::string noFix = sentence("GNGGA,,,,,,0,00,25.5,,,,,,");
  const std::string good = gga("1304.96200", "N", "08016.24200", "E");
  const std::string poor = gga("1304.96200", "N", "08016.24200", "E", "1", "4.00");
  const std::string useless = gga("1304.96200", "N", "08016.24200", "E", "1", "9.00");
  uint32_t spent;
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, "", spent) == Search::kSilent && spent == 5000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, noFix + WEAK, spent) == Search::kNoSky && spent == 20000); }
  { NmeaReader r; PositionSearch s(late, false); CHECK(run(s, r, late, noFix + WEAK, spent) == Search::kNoSky && spent == 40000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, noFix + STRONG, spent) == Search::kNoSky && spent == 60000); }
  { NmeaReader r; PositionSearch s(late, false); CHECK(run(s, r, late, noFix + STRONG, spent) == Search::kNoSky && spent == 120000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, good + STRONG, spent) == Search::kFound && spent == 3000); CHECK(s.best().latitude == 1308270); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, poor + WEAK, spent) == Search::kFound && spent == 60000 && s.best().hdop == 400); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, useless + WEAK, spent) == Search::kNoSky && spent == 20000); }
}


// A tracker and its reports, second by second, as asset_tracker.ino and sensor_node.h run them.
struct Life {
  AssetWatch w;
  uint32_t now = 0xFFF00000u;  // the clock runs over early on
  uint32_t period = 3600, sinceReport = 0;
  bool sky = true, heard = true, feels = true, low = false;
  Position at;
  int reports = 0, searches = 0;
  Moving moving = Moving::kUnknown;
  bool disturbed = false;
  Life() { at.latitude = 1308270; at.longitude = 8027070; at.hdop = 100; w.settle(now); report(); }
  void report() {
    if (w.worthTrying(now, feels)) {
      searches++;
      now += 10000;
      w.tried(now, sky ? &at : nullptr);
    }
    reports++;
    moving = w.moving(feels);
    disturbed = w.disturbed();
    w.reported(now, heard);
    sinceReport = 0;
  }
  // steps: 1/100000 of a degree north for each second
  void go(int seconds, bool shaking, int steps = 0) {
    for (int i = 0; i < seconds; i++) {
      now += 1000;
      at.latitude += steps;
      w.look(shaking && feels, now);
      if (w.news(now, low) || ++sinceReport >= period) report();
    }
  }
};

static void testDistance() {
  Position a, b;
  a.latitude = 1308270; a.longitude = 8027070;
  b = a;
  CHECK(metresBetween(a, b) == 0);
  b.latitude += 1000;
  CHECK(metresBetween(a, b) > 1105 && metresBetween(a, b) < 1120);
  b = a; b.longitude += 1000;
  CHECK(metresBetween(a, b) > 1075 && metresBetween(a, b) < 1092);  // cos 13 degrees
  a.latitude = b.latitude = 0; a.longitude = 17999900; b.longitude = -17999900;
  CHECK(metresBetween(a, b) > 210 && metresBetween(a, b) < 235);    // across the date line
}

static void testStanding() {
  Life t;
  CHECK(t.reports == 1 && t.searches == 1 && t.moving == Moving::kNo && !t.disturbed);
  t.go(23 * 3600, false);
  CHECK(t.reports == 24 && t.searches == 1 && t.w.positionAgeMin(t.now, true) == 0);
  CHECK(t.w.positionAgeMin(t.now, false) >= 23 * 60);
  t.go(2 * 3600, false);
  CHECK(t.searches == 2);                            // once a day in any case
  for (int i = 0; i < 20; i++) { t.go(1, true); t.go(600, false); }  // single bumps and gusts
  CHECK(!t.disturbed && t.reports < 32);
}

static void testTrip() {
  Life t;
  t.go(7200, false);
  const int before = t.reports, searches = t.searches;
  t.go(3, true, 10);
  CHECK(t.reports == before + 1 && t.disturbed && t.searches == searches && t.moving == Moving::kUnknown);  // told at once
  t.go(181, true, 10);
  CHECK(t.reports == before + 2 && t.moving == Moving::kYes && t.searches == searches + 1);
  t.go(601, true, 10);
  CHECK(t.reports == before + 3 && t.moving == Moving::kYes && !t.disturbed);
  t.go(120, false);                                  // a red light
  t.go(3000, true, 10);
  const int onTheWay = t.reports;
  CHECK(onTheWay >= before + 7 && onTheWay <= before + 9);
  t.go(400, false);
  CHECK(t.reports == onTheWay + 1 && t.moving == Moving::kNo);  // tells where it stopped
  CHECK(t.w.position().latitude == t.at.latitude && t.w.positionAgeMin(t.now, true) == 0);
  t.go(3 * 3600, false);
  CHECK(t.reports == onTheWay + 4 && !t.disturbed);
  t.go(5, true);                                     // and the next time is told again
  CHECK(t.disturbed);
}

static void testGenerator() {  // it shakes all day where it stands
  Life t;
  t.go(3600, false);
  const int before = t.reports;
  t.go(8 * 3600, true);
  CHECK(t.reports - before <= 13 && t.moving == Moving::kNo && !t.disturbed);
  t.go(3600, true, 10);                              // towed away with its engine running
  CHECK(t.moving == Moving::kYes);
  const int towed = t.reports;
  t.go(3600, true, 10);
  CHECK(t.reports - towed >= 5);                     // back to every ten minutes
}

static void testCreeping() {  // 20 m between two positions still adds up
  Life t;
  t.go(3600, false);
  bool seen = false;
  for (int i = 0; i < 10 * 3600; i++) { t.go(1, true, i % 300 == 0 ? 10 : 0); seen |= t.moving == Moving::kYes; }
  CHECK(seen);
}

static void testTrouble() {
  { Life t; t.go(3600, false); t.sky = false; t.go(1800, true, 10);  // no sky: it doesn't guess
    CHECK(t.moving == Moving::kUnknown && t.w.positionAgeMin(t.now, true) >= 25);
    t.go(20 * 3600, false);
    CHECK(t.searches < 12 && t.moving == Moving::kNo && t.w.positionAgeMin(t.now, true) > 1200); }
  { Life t; t.go(3600, false); t.heard = false; t.go(1800, true, 10);  // out of range: it keeps saying so
    CHECK(t.disturbed);
    t.go(3 * 3600, false);
    CHECK(t.disturbed);
    t.heard = true; t.go(3700, false); CHECK(t.disturbed); t.go(3700, false); CHECK(!t.disturbed); }
  { Life t; t.feels = false; t.go(4 * 3600, true, 10);  // nobody feels movements: always look
    CHECK(t.searches == t.reports && t.moving == Moving::kYes); }
  { Life t; t.go(3600, false); t.low = true; const int before = t.reports; t.go(4 * 3600, true, 10);
    CHECK(t.reports - before <= 6); }
  { Life t; t.go(30, true, 0); CHECK(!t.disturbed && t.reports == 1); }  // being fitted
  for (int i = 1; i < 10; i++) CHECK(wakeSteps(i) > wakeSteps(i + 1));
  CHECK(wakeSteps(-5) == wakeSteps(1) && wakeSteps(99) == wakeSteps(10));
}

int main() {
  testSentences();
  testSatellites();
  testSearch();
  testDistance();
  testStanding();
  testTrip();
  testGenerator();
  testCreeping();
  testTrouble();
  printf("asset tracker: all checks passed\n");
}
