// Dual water tank monitor for Wokwi Arduino Uno
const byte trig[] = {2, 4};
const byte echoPin[] = {3, 5};
const byte rgb[2][3] = {{8, 9, 10}, {11, 12, 13}};
const byte buzzer = A0;
const float fullLimit = 5.0, mediumLimit = 12.0;

void setup() {
  Serial.begin(9600);
  for (byte i = 0; i < 2; i++) {
    pinMode(trig[i], OUTPUT);
    pinMode(echoPin[i], INPUT);
    for (byte j = 0; j < 3; j++)
      pinMode(rgb[i][j], OUTPUT);
  }
  pinMode(buzzer, OUTPUT);
}

bool checkTank(byte i) {
  digitalWrite(trig[i], LOW);
  delayMicroseconds(2);
  digitalWrite(trig[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(trig[i], LOW);
  unsigned long us = pulseIn(echoPin[i], HIGH, 30000UL);
  float cm = us / 58.0; // Wokwi HC-SR04 echo duration
  bool valid = cm >= 2 && cm <= 400;
  bool full = valid && cm <= fullLimit;
  bool low = valid && cm > mediumLimit;
  digitalWrite(rgb[i][0], low);
  digitalWrite(rgb[i][1], full);
  digitalWrite(rgb[i][2], valid && !full && !low);
  Serial.print("Tank ");
  Serial.print(i + 1);
  Serial.print(": ");
  if (valid) {
    Serial.print(cm, 1);
    Serial.print(" cm ");
    Serial.print(full ? "HIGH" : low ? "LOW" : "MEDIUM");
  } else {
    Serial.print("INVALID");
  }
  return !valid || low;
}

void loop() {
  bool alarm1 = checkTank(0);
  delay(60);
  Serial.print(" | ");
  bool alarm2 = checkTank(1);
  Serial.println();
  if (alarm1 || alarm2)
    tone(buzzer, 1500);
  else
    noTone(buzzer);
  delay(500);
}
