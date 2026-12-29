#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

const int ldr_pin = A0;
const int pin_r = 9;
const int pin_g = 10;
const int pin_b = 11;

const unsigned long LDR_POLL_MS = 100;
const unsigned long DHT_POLL_MS = 2000;
const int LIGHT_DARK_ON = 250;
const int LIGHT_DARK_OFF = 280;
const float TEMP_HOT_ON = 26.5f;
const float TEMP_HOT_OFF = 25.5f;

enum Category { CAT_COMFORT = 0, CAT_DARK, CAT_WARM, CAT_WARM_DARK };

DHT dht(DHTPIN, DHTTYPE);
int light_raw = 500;
float temp_c = 22.0f;
Category cur_cat = CAT_COMFORT;
bool cat_init = false;

void set_rgb(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(pin_r, r);
  analogWrite(pin_g, g);
  analogWrite(pin_b, b);
}
void read_light_sensor(unsigned long now) {
  static unsigned long last_t = 0;
  if (now - last_t < LDR_POLL_MS) return;
  last_t = now;
  light_raw = analogRead(ldr_pin);
}
void read_dht_sensor(unsigned long now) {
  static unsigned long last_t = 0;
  if (now - last_t < DHT_POLL_MS) return;
  last_t = now;
  float t = dht.readTemperature();
  if (!isnan(t)) temp_c = t;
}
Category classify_with_hysteresis(int l_val, float t_val) {
  static bool is_dark = false;
  static bool is_warm = false;

  if (!is_dark && l_val < LIGHT_DARK_ON) is_dark = true;
  else if (is_dark && l_val > LIGHT_DARK_OFF) is_dark = false;

  if (!is_warm && t_val > TEMP_HOT_ON) is_warm = true;
  else if (is_warm && t_val < TEMP_HOT_OFF) is_warm = false;

  if (is_warm && is_dark) return CAT_WARM_DARK;
  if (is_warm) return CAT_WARM;
  if (is_dark) return CAT_DARK;
  return CAT_COMFORT;
}
const char* cat_name(Category c) {
  switch (c) {
    case CAT_COMFORT: return "Комфортно";
    case CAT_DARK: return "Темно";
    case CAT_WARM: return "Тепло";
    default: return "Темно и тепло";
  }
}
void apply_cat_led(Category c) {
  switch (c) {
    case CAT_COMFORT: set_rgb(0, 255, 0);   break;
    case CAT_DARK: set_rgb(0, 0, 255);   break;
    case CAT_WARM: set_rgb(255, 180, 0); break;
    default: set_rgb(255, 0, 0);   break;
  }
}
void setup() {
  pinMode(pin_r, OUTPUT);
  pinMode(pin_g, OUTPUT);
  pinMode(pin_b, OUTPUT);
  Serial.begin(9600);
  dht.begin();
}
void loop() {
  unsigned long now = millis();
  read_light_sensor(now);
  read_dht_sensor(now);

  Category next_cat = classify_with_hysteresis(light_raw, temp_c);
  if (!cat_init || next_cat != cur_cat) {
    cur_cat = next_cat;
    cat_init = true;
    apply_cat_led(cur_cat);
    Serial.print(F("t:"));
    Serial.print(now);
    Serial.print(F("ms L:"));
    Serial.print(light_raw);
    Serial.print(F(" T:"));
    Serial.print(temp_c, 1);
    Serial.print(F("C:"));
    Serial.println(cat_name(cur_cat));
  }
}