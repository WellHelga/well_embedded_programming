#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT11

const uint8_t PIN_HB_LED = 13;
const uint8_t PIN_BTN = 7;
const uint8_t PIN_ALARM_R = 9;

const unsigned long NORMAL_POLL_MS = 2000;
const unsigned long DEGRADED_POLL_MS = 6000;
const unsigned long HB_PERIOD_MS = 100;
const unsigned long ALARM_BLINK_MS = 80;
const uint8_t MAX_CONSEC_ERRORS = 3;

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastPollMs = 0;
unsigned long currentPollInterval = NORMAL_POLL_MS;
uint8_t consecErrors = 0;
bool alarmMode = false;
unsigned long lastHbMs = 0;
bool hbState = false;
unsigned long lastAlarmMs = 0;
bool alarmState = false;
float lastTemp = 22.0f;
float lastHum = 50.0f;

void updateButton(unsigned long now) {
  static bool lastRaw = HIGH;
  static bool stable = HIGH;
  static unsigned long edgeMs = 0;

  bool raw = digitalRead(PIN_BTN);
  if (raw != lastRaw) {
    lastRaw = raw;
    edgeMs = now;
  }
  if (now - edgeMs >= 15) {
    if (stable == HIGH && raw == LOW) {
      Serial.print(F("Кнопка нажата в t="));
      Serial.println(now);
    }
    stable = raw;
  }
}
void updateHeartbeat(unsigned long now) {
  if (now - lastHbMs >= HB_PERIOD_MS) {
    lastHbMs = now;
    hbState = !hbState;
    digitalWrite(PIN_HB_LED, hbState ? HIGH : LOW);
  }
}
void updateAlarmLed(unsigned long now) {
  if (!alarmMode) {
    digitalWrite(PIN_ALARM_R, LOW);
    alarmState = false;
    return;
  }
  if (now - lastAlarmMs >= ALARM_BLINK_MS) {
    lastAlarmMs = now;
    alarmState = !alarmState;
    digitalWrite(PIN_ALARM_R, alarmState ? HIGH : LOW);
  }
}
void pollSensor(unsigned long now) {
  if (now - lastPollMs < currentPollInterval) {
    return;
  }
  lastPollMs = now;
  unsigned long tStartUs = micros();
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  unsigned long readUs = micros() - tStartUs;

  if (isnan(h) || isnan(t)) {
    consecErrors++;
    Serial.print(F("Ошибка DHT11 "));
    Serial.print(consecErrors);
    Serial.print(F(" block_us:"));
    Serial.print(readUs);

    if (consecErrors >= MAX_CONSEC_ERRORS) {
      alarmMode = true;
      currentPollInterval = DEGRADED_POLL_MS;
      Serial.println(F("Переход в режим тревоги"));
    }
  } else {
    lastTemp = t;
    lastHum = h;
    if (alarmMode) {
      Serial.println(F("Выход из режима тревоги"));
    }
    alarmMode = false;
    consecErrors = 0;
    currentPollInterval = NORMAL_POLL_MS;

    Serial.print(F("T:"));
    Serial.print(lastTemp, 1);
    Serial.print(F("C H:"));
    Serial.print(lastHum, 1);
    Serial.print(F("% block:"));
    Serial.println(readUs);
  }
}
void setup() {
  pinMode(PIN_HB_LED, OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_ALARM_R, OUTPUT);
  Serial.begin(9600);
  dht.begin();
  unsigned long now = millis();
  lastPollMs = now;
  lastHbMs = now;
  lastAlarmMs = now;
}
void loop() {
  unsigned long now = millis();
  updateButton(now);
  updateHeartbeat(now);
  pollSensor(now);
  updateAlarmLed(now);
}