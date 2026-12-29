const uint8_t PIN_LED_1 = 3;
const uint8_t PIN_LED_2 = 5;
const uint8_t PIN_LED_3 = 6;
const uint8_t PIN_LED_BTN = 7;
const uint8_t PIN_BTN = 2;
const uint8_t PIN_POT = A0;

void taskBlink1(unsigned long now) {
  static unsigned long last = 0;
  static bool state = false;
  if (now - last >= 200) {
    last = now;
    state = !state;
    digitalWrite(PIN_LED_1, state ? HIGH : LOW);
  }
}
void taskBlink2(unsigned long now) {
  static unsigned long last = 0;
  static bool state = false;
  if (now - last >= 750) {
    last = now;
    state = !state;
    digitalWrite(PIN_LED_2, state ? HIGH : LOW);
  }
}
void taskBlink3(unsigned long now) {
  static unsigned long last = 0;
  static bool state = false;
  if (now - last >= 1300) {
    last = now;
    state = !state;
    digitalWrite(PIN_LED_3, state ? HIGH : LOW);
  }
}
void taskButton() {
  static bool lastRaw = HIGH;
  static bool pressed = false;
  static unsigned long lastEdge = 0;
  unsigned long now = millis();

  bool raw = digitalRead(PIN_BTN);
  if (raw != lastRaw) {
    lastRaw = raw;
    lastEdge = now;
  }
  if (now - lastEdge >= 10) {
    pressed = (raw == LOW);
  }
  digitalWrite(PIN_LED_BTN, pressed ? HIGH : LOW);
}
void taskPotAndJitter(unsigned long now, unsigned long iterUs) {
  static unsigned long lastPrint = 0;
  static unsigned long worstUs = 0;

  if (iterUs > worstUs) {
    worstUs = iterUs;
  }
  if (now - lastPrint >= 2000) {
    lastPrint = now;
    int potVal = analogRead(PIN_POT);
    Serial.print(F("POT:"));
    Serial.print(potVal);
    Serial.print(F(" worst_loop_us:"));
    Serial.println(worstUs);
  }
}
void setup() {
  pinMode(PIN_LED_1, OUTPUT);
  pinMode(PIN_LED_2, OUTPUT);
  pinMode(PIN_LED_3, OUTPUT);
  pinMode(PIN_LED_BTN, OUTPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);
  Serial.begin(9600);
}
void loop() {
  unsigned long t0 = micros();
  unsigned long now = millis();

  taskBlink1(now);
  taskBlink2(now);
  taskBlink3(now);
  taskButton();

  unsigned long iterUs = micros() - t0;
  taskPotAndJitter(now, iterUs);
}