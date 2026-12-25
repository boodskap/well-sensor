// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/well_sensor/well_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static uint16_t rawOf(double mv) { return mv >= 3000 ? 4095 : mv <= 0 ? 0 : static_cast<uint16_t>(mv * 4096 / 3000); }

int main() {
  using namespace well;
  uint16_t a[] = {1000, 4095, 1002, 0, 1001, 1001, 999, 1003};  // strays on both sides are left out
  CHECK(middleMean(a, 8) == 1001);
  CHECK(middleMean(a, 0) == 0);

  CHECK(microamps(0) == 0);
  CHECK(microamps(2048) == 15000);
  CHECK(!plausible(microamps(0)));         // cut cable, no power, or the sender the wrong way round
  CHECK(plausible(microamps(rawOf(400))));
  CHECK(plausible(microamps(rawOf(2000))));
  CHECK(!plausible(microamps(rawOf(2200))));

  // The XIAO's D0 pin was not cut: the radio board's 10 k to 3V3 lifts D0, and 47 k joins it to the
  // sense resistor. That has to be a fault and never a level, also on a nearly empty battery.
  for (int rail = 3000; rail <= 3400; rail += 100)
    for (int sense = 0; sense <= 2200; sense += 50)
      CHECK(!plausible(microamps(rawOf((rail / 10.0 + sense / 47.0) / (1 / 10.0 + 1 / 47.0)))));
  CHECK(!plausible(microamps(0)));  // the radio board's button, which joins D0 to GND

  CHECK(waterMm(4000, 5000, 0) == 0);
  CHECK(waterMm(12000, 5000, 0) == 2500);
  CHECK(waterMm(20000, 5000, 0) == 5000);
  CHECK(waterMm(12000, 10000, 0) == 5000);
  CHECK(waterMm(3700, 5000, 0) == 0);
  CHECK(waterMm(4000, 5000, -30) == 0);
  CHECK(waterMm(12000, 5000, 40) == 2540);
  CHECK(waterMm(20000, 1000000, 1000000) == 2000000);  // the widest settings do not overflow
  CHECK(waterMm(3600, 1000000, -1000000) == 0);

  // A sender 10 m below the cover, and a full well at 6 m
  CHECK(distanceMm(2500, 10000) == 7500);
  CHECK(distanceMm(0, 10000) == 10000);
  CHECK(distanceMm(12000, 10000) == 0);
  CHECK(tenthsPercent(0, 10000, 6000) == 0);
  CHECK(tenthsPercent(1000, 10000, 6000) == 250);
  CHECK(tenthsPercent(4000, 10000, 6000) == 1000);
  CHECK(tenthsPercent(4800, 10000, 6000) == 1000);
  CHECK(tenthsPercent(1000, 6000, 6000) == -1);
  CHECK(tenthsPercent(2000000, 100000, 30) == 1000);

  const uint32_t minute = 60000, delay = 15 * minute;
  LowWatch w;
  uint32_t t = 4294967295u - 3 * minute;  // the clock starts again on the way
  CHECK(!w.update(150, 20, delay, t));
  CHECK(!w.update(150, 20, delay, t += 14 * minute));
  CHECK(w.update(150, 20, delay, t += minute));
  CHECK(w.update(240, 20, delay, t += minute));   // not clearly back yet
  CHECK(!w.update(250, 20, delay, t += minute));
  // A pump that runs for a while
  CHECK(!w.update(150, 20, delay, t += minute));
  CHECK(!w.update(210, 20, delay, t += 14 * minute));
  CHECK(!w.update(150, 20, delay, t += minute));
  CHECK(!w.update(150, 20, delay, t += 14 * minute));
  CHECK(w.update(150, 20, delay, t += minute));
  CHECK(!w.update(150, 0, delay, t += minute));  // turned off
  CHECK(!w.update(-1, 20, 0, t));                // no level to compare
  CHECK(w.update(900, 100, 0, t));
  CHECK(!w.update(1000, 100, 0, t));             // a limit of 100% can still end
  w.update(0, 20, 0, t);
  w.unknown();
  CHECK(!w.low());

  FaultWatch f;
  CHECK(!f.update(false));
  CHECK(f.update(false));
  CHECK(!f.update(true));

  // A sender that starts at 20 mA, falls, and then holds still
  Settling s;
  CHECK(!s.add(20000, 110, 500, 3000));
  CHECK(!s.add(4000, 190, 500, 3000));
  CHECK(!s.add(4000, 270, 500, 3000));   // still, but too early to believe
  CHECK(!s.add(9000, 510, 500, 3000));
  CHECK(!s.add(9900, 590, 500, 3000));
  CHECK(s.add(9930, 670, 500, 3000));
  CHECK(s.microamps() == 9930);
  Settling restless;
  CHECK(!restless.add(9000, 2900, 500, 3000));
  CHECK(restless.add(9900, 3000, 500, 3000));  // never longer than the limit
  Settling shorted;
  CHECK(shorted.add(29000, 110, 500, 3000));   // off at once
  CHECK(!plausible(shorted.microamps()));

  std::printf(failures ? "%d checks failed\n" : "Well level arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
