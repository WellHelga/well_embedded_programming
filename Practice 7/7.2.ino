unsigned long ts_assign = 0;
unsigned long ts_add = 0;
unsigned long cnt_assign = 0;
unsigned long cnt_add = 0;

unsigned long start_ms = 0;
unsigned long last_jam_ms = 0;
bool reported = false;

void setup() {
  Serial.begin(9600);
  unsigned long t0 = millis();
  start_ms = t0;
  last_jam_ms = t0;
  ts_assign = t0;
  ts_add = t0;
}
void loop() {
  unsigned long now = millis();

  if (now - last_jam_ms >= 1000) {
    last_jam_ms += 1000;
    delay(37);
    now = millis();
  }
  if (now - ts_assign >= 100) {
    ts_assign = now;
    cnt_assign++;
  }
  while (now - ts_add >= 100) {
    ts_add += 100;
    cnt_add++;
  }
  if (!reported && (now - start_ms >= 60000)) {
    reported = true;
    Serial.print(F("За 60 с - ts=millis(): "));
    Serial.print(cnt_assign);
    Serial.print(F(" diff:"));
    Serial.print((long)cnt_assign - 600L);
    Serial.print(F(", ts+=100: "));
    Serial.print(cnt_add);
    Serial.print(F(" diff:"));
    Serial.print((long)cnt_add - 600L);
  }
}