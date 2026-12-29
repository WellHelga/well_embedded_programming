const uint8_t SOIL_POWER = 2;
const uint8_t SOIL_PIN = A0;

uint16_t dryValue = 750;
uint16_t wetValue = 280;
unsigned long settleMs = 20;

uint16_t read_soil_pulse(unsigned long ms_wait) {
  digitalWrite(SOIL_POWER, HIGH);
  delay(ms_wait);
  analogRead(SOIL_PIN);
  uint16_t raw = analogRead(SOIL_PIN);
  digitalWrite(SOIL_POWER, LOW);
  return raw;
}
uint8_t soil_percent(uint16_t raw) {
  uint16_t mn = (wetValue < dryValue) ? wetValue : dryValue;
  uint16_t mx = (wetValue > dryValue) ? wetValue : dryValue;
  raw = constrain(raw, mn, mx);
  return (uint8_t)map(raw, dryValue, wetValue, 0, 100);
}
void test_settle_times() {
  const unsigned long delays_ms[] = { 1, 2, 5, 10, 20, 50 };
  for (unsigned int i = 0; i < sizeof(delays_ms) / sizeof(delays_ms[0]); i++) {
    uint16_t v = read_soil_pulse(delays_ms[i]);
    Serial.print(delays_ms[i]);
    Serial.println(v);
    delay(200);
  }
}
void setup() {
  pinMode(SOIL_POWER, OUTPUT);
  digitalWrite(SOIL_POWER, LOW);
  Serial.begin(9600);
}
void loop() {
  if (Serial.available() > 0 && Serial.read() == 'c') {
    test_settle_times();
  }
  uint16_t raw = read_soil_pulse(settleMs);
  uint8_t pct = soil_percent(raw);
  Serial.print(F("raw:"));
  Serial.print(raw);
  Serial.print(F(" влажность:"));
  Serial.print(pct);
  Serial.println(F("%"));
  delay(5000);
}