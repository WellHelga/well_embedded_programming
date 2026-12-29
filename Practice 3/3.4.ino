const int leds[] = { 2, 3, 4, 5, 6, 7 };
const int led_cnt = sizeof(leds) / sizeof(leds[0]);
const int btn_pin = 8;

int effect = 0;
bool last_btn = HIGH;
unsigned long deb_t = 0;

void all_off() {
  for (int i = 0; i < led_cnt; i++) {
    digitalWrite(leds[i], LOW);
  }
}
void effect_running() {
  for (int i = 0; i < led_cnt; i++) {
    digitalWrite(leds[i], HIGH);
    delay(90);
    digitalWrite(leds[i], LOW);
  }
}
void effect_meet() {
  for (int i = 0; i < (led_cnt + 1) / 2; i++) {
    int left_i = i;
    int right_i = led_cnt - 1 - i;
    digitalWrite(leds[left_i], HIGH);
    digitalWrite(leds[right_i], HIGH);
    delay(140);
    digitalWrite(leds[left_i], LOW);
    digitalWrite(leds[right_i], LOW);
  }
}
void effect_fill() {
  for (int i = 0; i < led_cnt; i++) {
    digitalWrite(leds[i], HIGH);
    delay(120);
  }
  for (int i = led_cnt - 1; i >= 0; i--) {
    digitalWrite(leds[i], LOW);
    delay(120);
  }
}
void setup() {
  pinMode(btn_pin, INPUT_PULLUP);
  for (int i = 0; i < led_cnt; i++) {
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);
}
void loop() {
  unsigned long now = millis();
  bool r = digitalRead(btn_pin);

  if (r != last_btn) {
    last_btn = r;
    deb_t = now;
  }
  if ((now - deb_t) > 35 && r == LOW) {
    effect = (effect + 1) % 3;
    all_off();
    Serial.print("Эффект ");
    Serial.println(effect + 1);
    delay(200);
  }
  if (effect == 0) effect_running();
  else if (effect == 1) effect_meet();
  else effect_fill();
}
