const int pot_pin = A0;
const int pin_r = 9;
const int pin_g = 10;
const int pin_b = 11;

const int THRESH_MID = 341;
const int THRESH_HIGH = 682;
const int ALARM_RAW = 921;

unsigned long alarm_t = 0;
bool alarm_led = false;

void set_rgb(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(pin_r, r);
  analogWrite(pin_g, g);
  analogWrite(pin_b, b);
}
void setup() {
  pinMode(pin_r, OUTPUT);
  pinMode(pin_g, OUTPUT);
  pinMode(pin_b, OUTPUT);
}
void loop() {
  int raw = analogRead(pot_pin);
  unsigned long now = millis();

  if (raw >= ALARM_RAW) {
    if (now - alarm_t >= 250) {
      alarm_t = now;
      alarm_led = !alarm_led;
    }
    set_rgb(alarm_led ? 255 : 0, 0, 0);
    return;
  }
  alarm_led = false;

  uint8_t r = 0, g = 0, b = 0;
  if (raw <= THRESH_MID) {
    int t = constrain(map(raw, 0, THRESH_MID, 0, 255), 0, 255);
    r = (uint8_t)t;
    g = 255;
    b = 0;
  } else if (raw <= THRESH_HIGH) {
    int t = constrain(map(raw, THRESH_MID, THRESH_HIGH, 0, 255), 0, 255);
    r = 255;
    g = (uint8_t)(255 - t);
    b = 0;
  } else {
    r = 255;
    g = 0;
    b = 0;
  }
  set_rgb(r, g, b);
}
