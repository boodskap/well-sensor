// Solar well level sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a submersible 4-20 mA level sender.
// Looks at the water every five minutes, reports every fifteen, and tells at once when the water
// stays low, comes back, or the sender stops answering. Sleeping, radio, LoRaWAN and settings are
// in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"
#include "well_math.h"

constexpr uint8_t PIN_SIGNAL = D0;        // the sender's current through 100 ohm
                                          // Cut the XIAO's D0 pin: the radio board pulls it to 3V3
constexpr uint8_t PIN_SENDER_POWER = D6;  // HIGH switches the 15 V step-up board and the sender on

constexpr uint32_t WATCHDOG_S = 900;

well::LowWatch lowWatch;
well::FaultWatch faultWatch;

int32_t senderUa = 0;       // as last measured
int32_t water = -1;         // millimetres above the sender, or -1 if it makes no sense
uint32_t lookedAt = 0;

bool lowTold = false, faultTold = false;  // as the receiver knows them
bool lowSent = false, faultSent = false;  // as in the report on its way

// Restarts the chip if the program hangs, so that it cannot leave the sender on until the battery
// is empty. A restart also switches the sender off. Once started it cannot be stopped, so it also
// ends a set-up over USB after 15 minutes. Settings that got an OK are kept.
void startWatchdog() {
  if (NRF_WDT->RUNSTATUS) return;
  NRF_WDT->CONFIG = WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos;
  NRF_WDT->CRV = WATCHDOG_S * 32768UL - 1;
  NRF_WDT->RREN = WDT_RREN_RR0_Msk;
  NRF_WDT->TASKS_START = 1;
}
void feedWatchdog() { NRF_WDT->RR[0] = WDT_RR_RR_Reload; }

int32_t measureSender() {
  well::Settling settling;
  uint16_t readings[20];
  pinMode(PIN_SIGNAL, INPUT);
  digitalWrite(PIN_SENDER_POWER, HIGH);
  const uint32_t start = millis();
  delay(30);  // the capacitor on the signal needs about 25 ms
  do {
    for (uint16_t& r : readings) {
      r = analogRead(PIN_SIGNAL);  // sensor_node.h has set 12 bits over 3.0 V
      delay(4);
    }
  } while (!settling.add(well::microamps(well::middleMean(readings, sizeof(readings) / sizeof(readings[0]))),
                         millis() - start, WARM_UP_MS, LONGEST_LOOK_MS));
  digitalWrite(PIN_SENDER_POWER, LOW);
  pinMode(PIN_SIGNAL, INPUT_PULLDOWN);
  return settling.microamps();
}

int32_t level() { return water < 0 ? -1 : well::tenthsPercent(water, setting(sensorlink::kEmptyMm), setting(sensorlink::kFullMm)); }

void look() {
  senderUa = measureSender();
  lookedAt = millis();
  const bool good = well::plausible(senderUa);
  faultWatch.update(good);
  water = good ? well::waterMm(senderUa, setting(sensorlink::kScale), setting(sensorlink::kOffset)) : -1;
  if (good) {
    lowWatch.update(level(), setting(sensorlink::kThreshold), setting(sensorlink::kAlarmDelayMin) * 60000UL, lookedAt);
  } else if (faultWatch.fault()) {
    lowWatch.unknown();
  }
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  digitalWrite(PIN_SENDER_POWER, LOW);
  pinMode(PIN_SENDER_POWER, OUTPUT);
  digitalWrite(PIN_SENDER_POWER, LOW);
  pinMode(PIN_SIGNAL, INPUT_PULLDOWN);
  startWatchdog();
}

void measure(sensorlink::Report& report, float chipC) {
  feedWatchdog();
  look();
  lowSent = lowWatch.low();
  faultSent = faultWatch.fault();
  if (water >= 0) {
    if (level() >= 0) report.values.add(sensorlink::kLevel, level());
    report.values.add(sensorlink::kDistance, well::distanceMm(water, setting(sensorlink::kEmptyMm)));
  }
  // Also after a single bad look, so that a warning is never taken as told without being sent
  if (!faultSent) report.values.add(sensorlink::kWaterLow, lowSent);
  report.values.add(sensorlink::kSensorFault, faultSent);
  report.values.add(sensorlink::kVoltage, (senderUa * well::kSenseOhm + 500000) / 1000000);
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));
}

// Asked every two seconds during sleep.
bool reportNow() {
  static bool tooEmpty = false;
  feedWatchdog();
  if (millis() - lookedAt >= LOOK_EVERY_MS) {
    // Leave the sender off when the battery is nearly empty.
    tooEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (tooEmpty) lookedAt = millis();
    else look();
  }
  if (tooEmpty) return false;
  return lowWatch.low() != lowTold || faultWatch.fault() != faultTold;
}

void reported(bool delivered) {
  if (!delivered) return;
  lowTold = lowSent;
  faultTold = faultSent;
}

void setup() { beginNode(); }
void loop() { runNode(); }
