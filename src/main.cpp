#include <Arduino.h>

constexpr uint8_t FAN_POWER = 4;

constexpr uint64_t FAN_PERIOD = 60ULL * 60ULL * 1000000ULL;
constexpr uint64_t FAN_ON_DURATION = 15ULL * 60ULL * 1000000ULL;

hw_timer_t* onTimer = nullptr;
hw_timer_t* offTimer = nullptr;

void IRAM_ATTR fanOn() {
  startFan();
}

void IRAM_ATTR fanOff() {
    digitalWrite(FAN_POWER, LOW);
}

void startFan() {
  digitalWrite(FAN_POWER, HIGH);
  timerWrite(offTimer, 0);
  timerAlarmEnable(offTimer);
}

void setup() {
  Serial.begin(115200);
  pinMode(FAN_POWER, OUTPUT);
  digitalWrite(FAN_POWER, LOW);

  offTimer = timerBegin(0, 80, true);
  timerAttachInterrupt(offTimer, &fanOff, true);
  timerAlarmWrite(offTimer, FAN_ON_DURATION, false);

  onTimer = timerBegin(1, 80, true);
  timerAttachInterrupt(onTimer, &fanOn, true);
  timerAlarmWrite(onTimer, FAN_PERIOD, true);
  timerAlarmEnable(onTimer);

  startFan();
}

void loop() {
}
