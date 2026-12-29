struct Task {
  void (*handler)();
  unsigned long period;
  unsigned long lastRun;
  bool enabled;
  bool oneShot;
  bool active;
  unsigned long runCount;
  unsigned long maxDurationUs;
};
const uint8_t MAX_TASKS = 8;
const uint8_t PIN_LED_A = 3;
const uint8_t PIN_LED_B = 5;
const uint8_t PIN_BTN = 2;

Task tasks[MAX_TASKS];
uint8_t taskCount = 0;

void setTaskEnabled(uint8_t idx, bool en) {
  if (idx < taskCount && tasks[idx].active) {
    tasks[idx].enabled = en;
    if (en) {
      tasks[idx].lastRun = millis();
    }
  }
}
void addTask(void (*fn)(), unsigned long period, bool enabled = true, bool oneShot = false) {
  if (taskCount >= MAX_TASKS) {
    return;
  }
  unsigned long now = millis();
  tasks[taskCount].handler = fn;
  tasks[taskCount].period = period;
  tasks[taskCount].lastRun = now;
  tasks[taskCount].enabled = enabled;
  tasks[taskCount].oneShot = oneShot;
  tasks[taskCount].active = true;
  tasks[taskCount].runCount = 0;
  tasks[taskCount].maxDurationUs = 0;
  taskCount++;
}
void removeTaskSlot(uint8_t idx) {
  if (idx >= taskCount) {
    return;
  }
  for (uint8_t i = idx; i + 1 < taskCount; i++) {
    tasks[i] = tasks[i + 1];
  }
  taskCount--;
}
void fnLedA() {
  static bool s = false;
  s = !s;
  digitalWrite(PIN_LED_A, s ? HIGH : LOW);
}
void fnLedB() {
  static bool s = false;
  s = !s;
  digitalWrite(PIN_LED_B, s ? HIGH : LOW);
}
void fnButtonToggle() {
  static bool lastRaw = HIGH;
  static bool stable = HIGH;
  static unsigned long edgeMs = 0;
  static bool toggleFlag = true;
  unsigned long now = millis();

  bool raw = digitalRead(PIN_BTN);
  if (raw != lastRaw) {
    lastRaw = raw;
    edgeMs = now;
  }
  if (now - edgeMs >= 25) {
    if (stable == HIGH && raw == LOW) {
      toggleFlag = !toggleFlag;
      setTaskEnabled(1, toggleFlag);
      Serial.print(F("Task 1 enabled="));
      Serial.println(toggleFlag ? 1 : 0);
    }
    stable = raw;
  }
}
void fnStats() {
  for (uint8_t i = 0; i < taskCount; i++) {
    Serial.print(F("T"));
    Serial.print(i);
    Serial.print(F(": en:"));
    Serial.print(tasks[i].enabled ? 1 : 0);
    Serial.print(F(" cnt:"));
    Serial.print(tasks[i].runCount);
    Serial.print(F(" max:"));
    Serial.print(tasks[i].maxDurationUs);
    Serial.print(F(", "));
  }
  Serial.println();
}
void fnOneShotBanner() {
  Serial.println(F("Задача выполнена"));
}
void runScheduler() {
  unsigned long now = millis();
  uint8_t i = 0;
  while (i < taskCount) {
    Task &t = tasks[i];
    if (!t.active || !t.enabled || t.handler == nullptr) {
      i++;
      continue;
    }
    if (now - t.lastRun >= t.period) {
      t.lastRun = now;
      unsigned long startUs = micros();
      t.handler();
      unsigned long durUs = micros() - startUs;

      t.runCount++;
      if (durUs > t.maxDurationUs) {
        t.maxDurationUs = durUs;
      }
      if (t.oneShot) {
        removeTaskSlot(i);
        continue;
      }
    }
    i++;
  }
}
void setup() {
  pinMode(PIN_LED_A, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  Serial.begin(9600);

  addTask(fnLedA, 300, true, false);
  addTask(fnLedB, 700, true, false);
  addTask(fnButtonToggle, 20, true, false);
  addTask(fnStats, 2000, true, false);
  addTask(fnOneShotBanner, 3000, true, true);
}
void loop() {
  runScheduler();
}