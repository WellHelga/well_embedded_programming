const int pin_r = 9;
const int pin_g = 10;
const int pin_b = 11;

const bool COMMON_ANODE = false;
const unsigned long full_circle_ms = 10000;
unsigned long start_t = 0;

void write_channel(int pin, uint8_t duty_0_255) {
  uint8_t out_v = COMMON_ANODE ? (255 - duty_0_255) : duty_0_255;
  analogWrite(pin, out_v);
}
void hsv_to_rgb(int hue, uint8_t sat, uint8_t val, uint8_t &r, uint8_t &g, uint8_t &b) {
  hue %= 360;
  if (hue < 0) hue += 360;

  int region = hue / 60;
  int rem = (hue % 60) * 255 / 60;

  uint8_t p = (uint8_t)((val * (255 - sat)) / 255);
  uint8_t q = (uint8_t)((val * (255 - (sat * rem) / 255)) / 255);
  uint8_t t = (uint8_t)((val * (255 - (sat * (255 - rem)) / 255)) / 255);

  switch (region) {
    case 0: r = val; g = t; b = p; break;
    case 1: r = q; g = val; b = p; break;
    case 2: r = p; g = val; b = t; break;
    case 3: r = p; g = q; b = val; break;
    case 4: r = t; g = p; b = val; break;
    default: r = val; g = p; b = q; break;
  }
}
void setup() {
  pinMode(pin_r, OUTPUT);
  pinMode(pin_g, OUTPUT);
  pinMode(pin_b, OUTPUT);
  start_t = millis();
}
void loop() {
  unsigned long now = millis();
  unsigned long elapsed = (now - start_t) % full_circle_ms;
  int hue = (int)((elapsed * 360UL) / full_circle_ms);

  uint8_t r, g, b;
  hsv_to_rgb(hue, 255, 255, r, g, b);

  write_channel(pin_r, r);
  write_channel(pin_g, g);
  write_channel(pin_b, b);
}