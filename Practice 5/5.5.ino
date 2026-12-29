const int pin_x = A1;
const int pin_y = A0;
const int pin_sw = 2;
const int led_x = 9;
const int led_y = 10;

const int DEADZONE = 35;
int center_x = 512;
int center_y = 512;

bool blink_mode = false;
bool last_raw = HIGH;
bool stable_sw = HIGH;
unsigned long deb_t = 0;

int read_axis_norm(int pin, int center) {
  int raw = analogRead(pin);
  int delta = raw - center;
  if (abs(delta) < DEADZONE) return 0;

  int span = (delta > 0) ? (1023 - center) : center;
  if (span <= 0) return 0;
  int val = (delta * 100) / span;
  return constrain(val, -100, 100);
}
const char* dir_8(int x, int y) {
  if (x == 0 && y == 0) return "Центр";
  float ang = atan2((float)y, (float)x) * 180.0f / (float)M_PI;
  if (ang < 0.0f) ang += 360.0f;

  if (ang >= 337.5f || ang < 22.5f) return "В";
  if (ang < 67.5f)  return "СВ";
  if (ang < 112.5f) return "С";
  if (ang < 157.5f) return "СЗ";
  if (ang < 202.5f) return "З";
  if (ang < 247.5f) return "ЮЗ";
  if (ang < 292.5f) return "Ю";
  return "ЮВ";
}
void drive_led(int pin, int mag_0_100, unsigned long now, unsigned long &last_t, bool &state) {
  if (mag_0_100 == 0) {
    state = false;
    analogWrite(pin, 0);
    return;
  }
  if (!blink_mode) {
    uint8_t duty = (uint8_t)map(mag_0_100, 1, 100, 10, 255);
    analogWrite(pin, duty);
  } else {
    unsigned long half_period = (unsigned long)map(mag_0_100, 1, 100, 500, 50);
    if (now - last_t >= half_period) {
      last_t = now;
      state = !state;
    }
    analogWrite(pin, state ? 220 : 0);
  }
}
void setup() {
  pinMode(pin_sw, INPUT_PULLUP);
  pinMode(led_x, OUTPUT);
  pinMode(led_y, OUTPUT);
  Serial.begin(9600);
  delay(100);
  analogRead(pin_x);
  center_x = analogRead(pin_x);
  analogRead(pin_y);
  center_y = analogRead(pin_y);
}
void loop() {
  unsigned long now = millis();

  bool r = digitalRead(pin_sw);
  if (r != last_raw) {
    last_raw = r;
    deb_t = now;
  }
  if (now - deb_t > 30) {
    if (stable_sw == HIGH && r == LOW) {
      blink_mode = !blink_mode;
      Serial.println(blink_mode ? F("Режим: мигание") : F("Режим: яркость"));
    }
    stable_sw = r;
  }
  int x = read_axis_norm(pin_x, center_x);
  int y = read_axis_norm(pin_y, center_y);

  static unsigned long tx = 0, ty = 0;
  static bool sx = false, sy = false;
  drive_led(led_x, abs(x), now, tx, sx);
  drive_led(led_y, abs(y), now, ty, sy);

  static unsigned long tp = 0;
  if (now - tp >= 250) {
    tp = now;
    Serial.print(F("x:"));
    Serial.print(x);
    Serial.print(F(" y:"));
    Serial.print(y);
    Serial.print(F(" Направление:"));
    Serial.println(dir_8(x, y));
  }
}
