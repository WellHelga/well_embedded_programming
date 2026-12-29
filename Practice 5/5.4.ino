const int ldr_pin = A0;
const int btn_pin = 2;
const uint8_t LEDS[] = { 3, 4, 5, 6, 7, 8, 9, 10 };
const uint8_t LED_COUNT = sizeof(LEDS) / sizeof(LEDS[0]);

int min_val = 1023;
int max_val = 0;
float smooth_pct = 0.0f;
const float ALPHA = 0.2f;

bool calibrating = false;
unsigned long cal_start = 0;
const unsigned long cal_duration = 10000;

unsigned long btn_press_start = 0;
bool btn_prev = HIGH;
bool long_press_fired = false;

void start_calibration() {
  calibrating = true;
  cal_start = millis();
  min_val = 1023;
  max_val = 0;
  Serial.println(F("Калибровка 10 с"));
}
void setup() {
  for (uint8_t i = 0; i < LED_COUNT; i++) pinMode(LEDS[i], OUTPUT);
  pinMode(btn_pin, INPUT_PULLUP);
  Serial.begin(9600);
  start_calibration();
}
void loop() {
  unsigned long now = millis();

  bool cur = digitalRead(btn_pin);
  if (btn_prev == HIGH && cur == LOW) {
    btn_press_start = now;
    long_press_fired = false;
  } else if (cur == LOW && !long_press_fired && (now - btn_press_start >= 1000)) {
    long_press_fired = true;
    start_calibration();
  }
  btn_prev = cur;
  int raw = analogRead(ldr_pin);

  if (calibrating) {
    if (raw < min_val) min_val = raw;
    if (raw > max_val) max_val = raw;
    if (now - cal_start >= cal_duration) {
      calibrating = false;
      if (max_val <= min_val) max_val = min_val + 1;
      Serial.print(F("Калибровка завершена: min:"));
      Serial.print(min_val);
      Serial.print(F(" max:"));
      Serial.println(max_val);
    }
    return;
  }
  int pct = constrain(map(raw, min_val, max_val, 0, 100), 0, 100);
  smooth_pct += ((float)pct - smooth_pct) * ALPHA;
  int out_pct = (int)lroundf(smooth_pct);

  int lit = (out_pct * LED_COUNT) / 100;
  for (uint8_t i = 0; i < LED_COUNT; i++) {
    digitalWrite(LEDS[i], (i < lit) ? HIGH : LOW);
  }
  static unsigned long last_p = 0;
  if (now - last_p >= 250) {
    last_p = now;
    Serial.println(out_pct);
  }
}