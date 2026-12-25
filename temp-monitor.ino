void setup() {
  Serial.begin(9600);
  pinMode(8, OUTPUT);    // buzzer
  pinMode(9, OUTPUT);    // yellow LED
  pinMode(10, OUTPUT);   // red LED
}

void loop() {
  float v = analogRead(A0) * 5.0 / 1023.0;

  // output voltage -> var resistance
  float d = v - 2.0435;
  float k = (47 * 2.0435 - 10 * d) / (d + 235);
  float r = 10000.0 * k / (1 - k);

  // resistance -> temperature
  float t = 1.0 / (1.0 / 298.15 + log(r / 10000.0) / 3950.0) - 273.15;

  Serial.println(t);

  if (t >= 35) {                 // alarm
    digitalWrite(9, LOW);
    tone(8, 1000);
    digitalWrite(10, HIGH);
    delay(250);
    digitalWrite(10, LOW);
    delay(250);
  } else if (t >= 30) {          // silent warning
    noTone(8);
    digitalWrite(9, HIGH);
    digitalWrite(10, LOW);
    delay(500);
  } else {                       // normal
    noTone(8);
    digitalWrite(9, LOW);
    digitalWrite(10, LOW);
    delay(500);
  }
}
