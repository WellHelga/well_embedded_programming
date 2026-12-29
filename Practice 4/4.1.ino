const int btn_pin = 2;
const int led_pin = 9;

bool use_gamma = false;
bool last_btn = HIGH;
unsigned long deb_t = 0;

const unsigned long cycle_ms = 2000;
unsigned long cycle_start = 0;
uint8_t gamma_lut[256];

void build_gamma(float g) {
  for (int i = 0; i < 256; i++) {
    gamma_lut[i] = (uint8_t)(pow(i / 255.0f, g) * 255.0f + 0.5f);
  }
}
void setup() {
  pinMode(btn_pin, INPUT_PULLUP);
  pinMode(led_pin, OUTPUT);
  Serial.begin(9600);
  build_gamma(2.2f);
  cycle_start = millis();
  Serial.println("Режим: линейный");
}
void loop() {
  unsigned long now = millis();

  bool r = digitalRead(btn_pin);
  if (r != last_btn) {
    last_btn = r;
    deb_t = now;
  }
  if ((now - deb_t) > 35 && r == LOW) {
    use_gamma = !use_gamma;
    Serial.println(use_gamma ? "Режим: гамма" : "Режим: линейный");
    delay(200);
  }
  unsigned long pos = (now - cycle_start) % cycle_ms;
  int lin_val = 0;
  if (pos < cycle_ms / 2) {
    lin_val = (int)((pos * 255UL) / (cycle_ms / 2));
  } else {
    unsigned long down_pos = pos - (cycle_ms / 2);
    lin_val = 255 - (int)((down_pos * 255UL) / (cycle_ms / 2));
  }
  int out_val = use_gamma ? gamma_lut[lin_val] : lin_val;
  analogWrite(led_pin, out_val);
}