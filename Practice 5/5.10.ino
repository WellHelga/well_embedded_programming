const int pin_a0 = A0;
const int pin_d0 = 7;

const int HYST_HIGH = 540;
const int HYST_LOW = 460;
bool hyst_state = false;

void setup() {
  pinMode(pin_d0, INPUT);
  Serial.begin(9600);
}
void loop() {
  int a_val = analogRead(pin_a0);
  int d_val = digitalRead(pin_d0);

  if (!hyst_state && a_val >= HYST_HIGH) hyst_state = true;
  else if (hyst_state && a_val <= HYST_LOW) hyst_state = false;

  Serial.print(F("A0:"));
  Serial.print(a_val);
  Serial.print(F(" D0:"));
  Serial.print(d_val);
  Serial.print(F(" HYST:"));
  Serial.println(hyst_state ? 1 : 0);
  delay(150);
}