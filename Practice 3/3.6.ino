const int sens_pin = 2;
const int led_tilt = 5;
const int led_vib = 6;

bool last_state = HIGH;
unsigned long last_edge_t = 0;
unsigned long win_start = 0;
int edges_in_win = 0;

bool vib_active = false;
unsigned long vib_until = 0;
unsigned long vib_blink_t = 0;
bool vib_led_on = false;

void setup() {
  pinMode(sens_pin, INPUT_PULLUP);
  pinMode(led_tilt, OUTPUT);
  pinMode(led_vib, OUTPUT);
  Serial.begin(9600);

  last_state = digitalRead(sens_pin);
  win_start = millis();
}
void loop() {
  unsigned long now = millis();
  bool cur = digitalRead(sens_pin);

  if (cur != last_state) {
    last_state = cur;
    last_edge_t = now;
    edges_in_win++;
  }
  if (now - win_start >= 1000) {
    if (edges_in_win > 5) {
      vib_active = true;
      vib_until = now + 2000;
      vib_blink_t = now;
      Serial.println(edges_in_win);
    }
    edges_in_win = 0;
    win_start = now;
  }
  if (!vib_active && (now - last_edge_t > 300)) {
    digitalWrite(led_tilt, cur == LOW ? HIGH : LOW);
  }
  if (vib_active) {
    digitalWrite(led_tilt, LOW);
    if (now - vib_blink_t >= 120) {
      vib_blink_t = now;
      vib_led_on = !vib_led_on;
      digitalWrite(led_vib, vib_led_on);
    }
    if (now >= vib_until) {
      vib_active = false;
      digitalWrite(led_vib, LOW);
    }
  }
}