#include <Arduino.h>
#include <esp_task_wdt.h>

constexpr uint8_t FAN_POWER = 4;

constexpr uint64_t FAN_PERIOD = 60ULL * 60ULL * 1000000ULL;
constexpr uint64_t FAN_ON_DURATION = 15ULL * 60ULL * 1000000ULL;

hw_timer_t* onTimer = nullptr;
hw_timer_t* offTimer = nullptr;

enum class FAN_STATE {
  ON,
  OFF
};
volatile FAN_STATE currentState = FAN_STATE::OFF;
FAN_STATE previousState = FAN_STATE::OFF;

void startFan();

void IRAM_ATTR fanOn() {
  startFan();
}

void IRAM_ATTR fanOff() {
    digitalWrite(FAN_POWER, LOW);
    currentState = FAN_STATE::OFF;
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

  //конфігурація watchdog
  esp_task_wdt_init(10, true);
  esp_task_wdt_add(NULL);
}

void loop() {
  FAN_STATE state = currentState;

  if (state != previousState) {
    Serial.println(state == FAN_STATE::ON ? "Fan is on" : "Fan is off");
    previousState = state;
  }

  //скинути watchdog
  esp_task_wdt_reset();
  delay(1000);
}

void startFan() {
  if (currentState == FAN_STATE::OFF) {
    digitalWrite(FAN_POWER, HIGH);
    currentState = FAN_STATE::ON;
    timerWrite(offTimer, 0);
    timerAlarmEnable(offTimer);
  }
}
