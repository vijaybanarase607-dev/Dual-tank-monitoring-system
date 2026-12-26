// Dual water tank monitor for Wokwi Arduino Uno
//
// WHAT IT DOES
//   Two HC-SR04 ultrasonic sensors, one above each tank, measure the distance
//   down to the water surface. A SHORT distance means a FULL tank.
//     distance <= 5 cm    -> HIGH    (green)
//     5 cm < d <= 12 cm   -> MEDIUM  (blue)
//     distance > 12 cm    -> LOW     (red + buzzer)
//     bad reading         -> INVALID (LED off + buzzer)

// ---------- Pin assignments ----------
// Index 0 = Tank 1, index 1 = Tank 2
const byte trig[] = {2, 4};       // TRIG pins: start a measurement
const byte echoPin[] = {3, 5};    // ECHO pins: return the pulse
// One row per tank, in the order {Red, Green, Blue}
const byte rgb[2][3] = {{8, 9, 10}, {11, 12, 13}};
const byte buzzer = A0;           // analog pin used as a digital output
// Level thresholds in cm, measured from the sensor to the water
const float fullLimit = 5.0, mediumLimit = 12.0;

// ---------- Runs once at power-up or reset ----------
void setup() {
  Serial.begin(9600);             // start Serial Monitor at 9600 baud
  for (byte i = 0; i < 2; i++) {  // configure both tanks
    pinMode(trig[i], OUTPUT);
    pinMode(echoPin[i], INPUT);
    for (byte j = 0; j < 3; j++)  // the three colour pins of this LED
      pinMode(rgb[i][j], OUTPUT);
  }
  pinMode(buzzer, OUTPUT);
}

// ---------- Measure one tank, set its LED, print its status ----------
// i = tank index (0 or 1)
// Returns true if this tank needs the alarm
bool checkTank(byte i) {
  // Send a clean 10 microsecond trigger pulse
  digitalWrite(trig[i], LOW);
  delayMicroseconds(2);
  digitalWrite(trig[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(trig[i], LOW);

  // Time how long ECHO stays HIGH (sound going down and back).
  // Gives up after 30000 us (30 ms) and returns 0.
  unsigned long us = pulseIn(echoPin[i], HIGH, 30000UL);

  // Convert time to distance: about 58 us per cm of one-way distance
  float cm = us / 58.0; // Wokwi HC-SR04 echo duration

  // Classify the reading
  bool valid = cm >= 2 && cm <= 400;          // sensor's usable range
  bool full = valid && cm <= fullLimit;       // water close to sensor
  bool low = valid && cm > mediumLimit;       // water far from sensor

  // Light one colour (all off if the reading is invalid)
  digitalWrite(rgb[i][0], low);                      // Red   = LOW
  digitalWrite(rgb[i][1], full);                     // Green = HIGH
  digitalWrite(rgb[i][2], valid && !full && !low);   // Blue  = MEDIUM

  // Report on the Serial Monitor, e.g. "Tank 1: 8.3 cm MEDIUM"
  Serial.print("Tank ");
  Serial.print(i + 1);            // show 1 and 2 instead of 0 and 1
  Serial.print(": ");
  if (valid) {
    Serial.print(cm, 1);          // one decimal place
    Serial.print(" cm ");
    Serial.print(full ? "HIGH" : low ? "LOW" : "MEDIUM");
  } else {
    Serial.print("INVALID");
  }

  // Alarm on a failed reading or a low tank
  return !valid || low;
}

// ---------- Repeats forever ----------
void loop() {
  bool alarm1 = checkTank(0);     // Tank 1
  delay(60);                      // let echoes fade so sensors don't interfere
  Serial.print(" | ");
  bool alarm2 = checkTank(1);     // Tank 2
  Serial.println();               // end the output line

  // One shared buzzer: sounds if either tank has a problem
  if (alarm1 || alarm2)
    tone(buzzer, 1500);           // 1500 Hz tone
  else
    noTone(buzzer);               // silence

  delay(500);                     // pause before the next reading
}
