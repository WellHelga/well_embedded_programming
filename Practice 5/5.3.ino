#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

const int pin_r = 9;
const int pin_g = 10;
const int pin_b = 11;

DHT dht(DHTPIN, DHTTYPE);

unsigned long last_poll = 0;
const unsigned long poll_ms = 2000;

unsigned long ok_cnt = 0;
unsigned long err_cnt = 0;
float last_t = 22.0f;
float last_h = 50.0f;

void set_rgb(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(pin_r, r);
  analogWrite(pin_g, g);
  analogWrite(pin_b, b);
}
void update_comfort_led(float t, float h) {
  bool t_ok = (t >= 20.0f && t <= 25.0f);
  bool h_ok = (h >= 40.0f && h <= 60.0f);

  if (t_ok && h_ok) set_rgb(0, 255, 0);
  else if (!t_ok && !h_ok) set_rgb(255, 0, 0);
  else set_rgb(255, 180, 0);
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
  if (now - last_poll >= poll_ms) {
    last_poll = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      err_cnt++;
      Serial.println(F("Ошибка чтения DHT11"));
    } else {
      ok_cnt++;
      last_t = t;
      last_h = h;
      Serial.print(last_t, 1);
      Serial.println(last_h, 1);
    }
    update_comfort_led(last_t, last_h);

    unsigned long total = ok_cnt + err_cnt;
    if (total > 0 && (total % 20 == 0)) {
      float err_pct = (err_cnt * 100.0f) / (float)total;
      Serial.print(F("Статистика: "));
      Serial.print(total);
      Serial.print(F(": Oк="));
      Serial.print(ok_cnt);
      Serial.print(F(" ERR="));
      Serial.print(err_cnt);
      Serial.print(F(" "));
      Serial.print(err_pct, 1);
      Serial.println(F("%"));
    }
  }
}
