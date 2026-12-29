enum Stopwatch {
  ST_STOPPED,
  ST_RUNNING,
  ST_PAUSED
};
const uint8_t PIN_BTN = 2;
const uint8_t PIN_LED = 9;
const unsigned long LONG_PRESS_MS = 1000;
const unsigned long DEBOUNCE_MS = 25;
const uint8_t MAX_LAPS = 10;

Stopwatch state = ST_STOPPED;
unsigned long elapsedMs = 0;
unsigned long lastTickMs = 0;
unsigned long lastPrintMs = 0;
unsigned long lastBlinkMs = 0;
bool blinkLedState = false;

bool lastRawBtn = HIGH;
bool stableBtn = HIGH;
unsigned long lastEdgeMs = 0;
unsigned long pressStartMs = 0;
bool longActionDone = false;

unsigned long laps[MAX_LAPS];
uint8_t lapCount = 0;

void formatTime(unsigned long ms, char *buf, size_t len) {
  unsigned long totalTenths = ms / 100UL;
  unsigned long remMs = ms % 1000UL;
  unsigned long totalSec = ms / 1000UL;
  unsigned long mm = (totalSec / 60UL) % 100UL;
  unsigned long ss = totalSec % 60UL;
  (void)totalTenths;
  snprintf(buf, len, "%02lu:%02lu.%03lu", mm, ss, remMs);
}
void recordLap() {
  char tBuf[16];
  formatTime(elapsedMs, tBuf, sizeof(tBuf));
  if (lapCount < MAX_LAPS) {
    laps[lapCount++] = elapsedMs;
    Serial.print(F("Круг "));
    Serial.print(lapCount);
    Serial.print(F(": "));
    Serial.println(tBuf);
  } else {
    Serial.print(F("Круг (лимит 10): "));
    Serial.println(tBuf);
  }
}
void resetStopwatch() {
  state = ST_STOPPED;
  elapsedMs = 0;
  lapCount = 0;
  digitalWrite(PIN_LED, LOW);
  Serial.println(F("Сброс - 00:00.000"));
}
void handleShortPress() {
  if (state == ST_STOPPED) {
    state = ST_RUNNING;
    lastTickMs = millis();
    Serial.println(F("Старт"));
  } else if (state == ST_RUNNING) {
    recordLap();
    state = ST_PAUSED;
    Serial.println(F("Пауза"));
  } else if (state == ST_PAUSED) {
    state = ST_RUNNING;
    lastTickMs = millis();
    Serial.println(F("Продолжение"));
  }
}
void updateButton(unsigned long now) {
  bool raw = digitalRead(PIN_BTN);
  if (raw != lastRawBtn) {
    lastRawBtn = raw;
    lastEdgeMs = now;
  }
  if (now - lastEdgeMs >= DEBOUNCE_MS) {
    if (stableBtn == HIGH && raw == LOW) {
      stableBtn = LOW;
      pressStartMs = now;
      longActionDone = false;
    } else if (stableBtn == LOW && raw == LOW) {
      if (!longActionDone && (now - pressStartMs >= LONG_PRESS_MS)) {
        longActionDone = true;
        resetStopwatch();
      }
    } else if (stableBtn == LOW && raw == HIGH) {
      stableBtn = HIGH;
      if (!longActionDone) {
        handleShortPress();
      }
    }
  }
}
void updateLed(unsigned long now) {
  if (state == ST_STOPPED) {
    digitalWrite(PIN_LED, LOW);
    blinkLedState = false;
  } else if (state == ST_RUNNING) {
    digitalWrite(PIN_LED, HIGH);
    blinkLedState = true;
  } else {
    if (now - lastBlinkMs >= 250) {
      lastBlinkMs = now;
      blinkLedState = !blinkLedState;
      digitalWrite(PIN_LED, blinkLedState ? HIGH : LOW);
    }
  }
}
void setup() {
  pinMode(PIN_BTN, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  Serial.begin(9600);
  unsigned long now = millis();
  lastTickMs = now;
  lastPrintMs = now;
  lastBlinkMs = now;
}
void loop() {
  unsigned long now = millis();
  updateButton(now);

  if (state == ST_RUNNING) {
    elapsedMs += (now - lastTickMs);
  }
  lastTickMs = now;
  updateLed(now);
  if (now - lastPrintMs >= 100) {
    lastPrintMs = now;
    char buf[16];
    formatTime(elapsedMs, buf, sizeof(buf));
    Serial.println(buf);
  }
}