#include <Keypad.h>

const byte rows_cnt = 4;
const byte cols_cnt = 4;

char keys[rows_cnt][cols_cnt] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};
byte row_pins[rows_cnt] = { 9, 8, 7, 6 };
byte col_pins[cols_cnt] = { 5, 4, 3, 2 };
Keypad pad = Keypad(makeKeymap(keys), row_pins, col_pins, rows_cnt, cols_cnt);

const int led_y = 10;
const int led_g = 11;
const int led_r = 12;

const String secret_pin = "3113";
String entered = "";
int bad_tries = 0;
bool locked = false;
unsigned long lock_until = 0;

void blink_led(int pin, int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(ms);
    digitalWrite(pin, LOW);
    delay(ms);
  }
}
void check_code() {
  if (entered == secret_pin) {
    Serial.println("Код верный");
    bad_tries = 0;
    entered = "";
    digitalWrite(led_g, HIGH);
    delay(3000);
    digitalWrite(led_g, LOW);
  } else {
    Serial.println("Код неверный");
    bad_tries++;
    entered = "";
    blink_led(led_r, 3, 180);

    if (bad_tries >= 3) {
      locked = true;
      lock_until = millis() + 10000;
      bad_tries = 0;
      Serial.println("Влокировка");
    }
  }
}
void setup() {
  pinMode(led_y, OUTPUT);
  pinMode(led_g, OUTPUT);
  pinMode(led_r, OUTPUT);
  Serial.begin(9600);
  Serial.println("Введите пароль:");
}
void loop() {
  if (locked) {
    if (millis() >= lock_until) {
      locked = false;
      Serial.println("Блокировка снята");
    }
    return;
  }
  char k = pad.getKey();
  if (k) {
    if (k == "*") {
      entered = "";
      Serial.println("Ввод сброшен");
    } else if (k == "#") {
      check_code();
    } else if (k >= "0" && k <= "9") {
      blink_led(led_y, 1, 70);
      entered += k;
      Serial.print("*");
      if (entered.length() == 4) {
        Serial.println();
        check_code();
      }
    }
  }
}