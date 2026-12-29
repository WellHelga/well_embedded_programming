#include <Servo.h>

const int pwm_pins[] = { 3, 5, 6, 9, 10, 11 };
const int pwm_cnt = sizeof(pwm_pins) / sizeof(pwm_pins[0]);
const int tone_pin = 8;
const int servo_pin = 7;

Servo my_servo;
bool servo_attached = false;

int duty = 0;
int dir = 1;
unsigned long last_dim_t = 0;
unsigned long last_tone_t = 0;
unsigned long start_t = 0;

void setup() {
  for (int i = 0; i < pwm_cnt; i++) {
    pinMode(pwm_pins[i], OUTPUT);
  }
  Serial.begin(9600);
  start_t = millis();
  Serial.println(F("Этап 1:"));
}
void loop() {
  unsigned long now = millis();

  if (now - last_dim_t >= 10) {
    last_dim_t = now;
    duty += dir;
    if (duty >= 255) { duty = 255; dir = -1; }
    else if (duty <= 0) { duty = 0; dir = 1; }

    for (int i = 0; i < pwm_cnt; i++) {
      analogWrite(pwm_pins[i], duty);
    }
  }
  if (now - last_tone_t >= 1000) {
    last_tone_t = now;
    tone(tone_pin, 440, 100);
  }
  if (!servo_attached && (now - start_t >= 5000)) {
    my_servo.attach(servo_pin);
    servo_attached = true;
    Serial.println(F("Этап 2:"));
  }
  if (servo_attached) {
    my_servo.write(map(duty, 0, 255, 0, 180));
  }
}