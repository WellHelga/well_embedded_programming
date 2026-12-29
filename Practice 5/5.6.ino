const int power_pin = 7;
const int sig_pin = A1;
const int alarm_pin = 8;
const uint8_t LEVEL_LEDS[] = { 3, 4, 5, 6 };
const uint8_t LEVEL_CNT = sizeof(LEVEL_LEDS) / sizeof(LEVEL_LEDS[0]);

const int LOW_THRESHOLD = 150;
const unsigned long SETTLE_MS = 10;
unsigned long last_meas = 0;
const unsigned long meas_period = 5000;

int read_water_level() {
  digitalWrite(power_pin, HIGH);
  delay(SETTLE_MS);
  analogRead(sig_pin);
  int val = analogRead(sig_pin);
  digitalWrite(power_pin, LOW);
  return val;
}
void setup() {
  pinMode(power_pin, OUTPUT);
  digitalWrite(power_pin, LOW);
  pinMode(alarm_pin, OUTPUT);
  for (uint8_t i = 0; i < LEVEL_CNT; i++) pinMode(LEVEL_LEDS[i], OUTPUT);
  Serial.begin(9600);
}
void loop() {
  unsigned long now = millis();
  if (now - last_meas >= meas_period) {
    last_meas = now;
    int lvl = read_water_level();

    int bars = constrain(map(lvl, 0, 800, 0, LEVEL_CNT), 0, LEVEL_CNT);
    for (uint8_t i = 0; i < LEVEL_CNT; i++) {
      digitalWrite(LEVEL_LEDS[i], (i < bars) ? HIGH : LOW);
    }
    if (lvl < LOW_THRESHOLD) {
      tone(alarm_pin, 1000, 200);
    }
    Serial.print(F("Уровень:"));
    Serial.println(lvl);
  }
}
