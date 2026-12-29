const int pot_pin = A0;
const int led_pin = 9;

const int low_cut = (1023 * 2) / 100;
const int high_cut = (1023 * 98) / 100;

unsigned long last_print = 0;
const unsigned long print_interval = 200;

int calc_pwm(int raw) {
  if (raw <= low_cut) return 0;
  if (raw >= high_cut) return 255;
  return constrain(map(raw, low_cut, high_cut, 1, 254), 0, 255);
}
void setup() {
  pinMode(led_pin, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  int raw = analogRead(pot_pin);
  int pwm_val = calc_pwm(raw);
  analogWrite(led_pin, pwm_val);

  unsigned long now = millis();
  if (now - last_print >= print_interval) {
    last_print = now;
    Serial.print(raw);
    Serial.println(pwm_val);
  }
}