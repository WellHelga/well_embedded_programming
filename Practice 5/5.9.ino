#include <DHT.h>
#define DHTPIN 2
#define DHTTYPE DHT11

const int lm35_pin = A0;
const int ntc_pin = A1;
const float NTC_BETA = 3950.0f;
const float NTC_R0 = 10000.0f;
const float NTC_T0 = 298.15f;

DHT dht(DHTPIN, DHTTYPE);

float read_lm35_c() {
  int raw = analogRead(lm35_pin);
  return (raw * (5.0f / 1023.0f)) * 100.0f;
}
float read_ntc_c() {
  int raw = analogRead(ntc_pin);
  if (raw <= 0) raw = 1;
  if (raw >= 1023) raw = 1022;
  float r = NTC_R0 * ((1023.0f / (float)raw) - 1.0f);
  float inv_t = (1.0f / NTC_T0) + (1.0f / NTC_BETA) * logf(r / NTC_R0);
  return (1.0f / inv_t) - 273.15f;
}
void setup() {
  Serial.begin(9600);
  dht.begin();
}
void loop() {
  static float last_dht_c = 22.0f;
  static unsigned long last_dht_t = 0;
  unsigned long now = millis();

  if (now - last_dht_t >= 2000) {
    last_dht_t = now;
    float t = dht.readTemperature();
    if (!isnan(t)) last_dht_c = t;
  }
  float t_lm = read_lm35_c();
  float t_ntc = read_ntc_c();

  Serial.print(t_lm, 1);
  Serial.print(" ");
  Serial.print(t_ntc, 1);
  Serial.print(" ");
  Serial.println(last_dht_c, 1);
  delay(200);
}