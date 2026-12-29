const int lm35_pin = A0;
const bool USE_INTERNAL_REF = true;

float read_lm35_c(bool avg16) {
  float raw_val = 0.0f;
  if (avg16) {
    long sum = 0;
    for (int i = 0; i < 16; i++) sum += analogRead(lm35_pin);
    raw_val = sum / 16.0f;
  } else {
    raw_val = (float)analogRead(lm35_pin);
  }
  float vref = USE_INTERNAL_REF ? 1.1f : 5.0f;
  float volts = raw_val * (vref / 1023.0f);
  return volts * 100.0f;
}
void setup() {
  Serial.begin(9600);
  if (USE_INTERNAL_REF) {
    analogReference(INTERNAL);
    for (int i = 0; i < 5; i++) analogRead(lm35_pin);
  }
}
void loop() {
  float t_c = read_lm35_c(true);
  Serial.println(t_c, 1);
  delay(1000);
}