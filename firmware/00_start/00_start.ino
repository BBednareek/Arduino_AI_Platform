// Po każdym uruchomieniu setup() wykonuje się raz.
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
}

// Arduino wywołuje loop() w kółko. Jeden pełny cykl trwa około sekundy.
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("ETAP 0 | LED ON");
  delay(500);  // 500 milisekund
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("ETAP 0 | LED OFF");
  delay(500);
}
