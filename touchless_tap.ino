/*
  WATER-SAVING TOUCHLESS TAP (safe model) - MIS Project 12 - version 2 (steady, no flicker)
  Board: Arduino Uno.  Sensor: HC-SR04 ultrasonic distance sensor.  Output: one LED = "tap ON".
  NO real water, NO valve, NO mains wiring. USB power only.

  Wiring:  HC-SR04 VCC  -> 5V          HC-SR04 GND  -> GND
           HC-SR04 TRIG -> D9          HC-SR04 ECHO -> D10
           D13 -> 220 ohm resistor -> LED long leg (+)      LED short leg (-) -> GND
  No library is needed.

  WHY VERSION 2?  Version 1 sent its sound pulses only 8 ms apart. Echoes from the previous pulse
  were still bouncing around, so the sensor sometimes "saw" a hand that was not there and the LED
  flickered ON and OFF. Version 2:
    1. waits 40 ms between pulses so old echoes die away,
    2. takes the MIDDLE value (median) of 3 readings, so one wild reading is ignored,
    3. needs the hand to be near for 3 checks in a row (about 0.4 s) before the tap turns ON,
    4. needs the hand to be away for 0.8 s before the tap turns OFF.

  Serial: 115200 baud. Lines sent (about 8 per second and on every change):
     D,time_ms,distance_cm,tap        tap = 1 ON / 0 OFF     (distance -1 = no echo / out of range)
     ON,time_ms                       the tap has just turned ON
     OFF,time_ms,on_time_ms           the tap has just turned OFF, and how long it was ON
  Commands:  T15 = set threshold to 15 cm    ? = settings
*/
const uint8_t TRIG = 9, ECHO = 10, LED = 13;
float thresholdCm = 15.0;
const float HYST = 3.0;                 // the hand must move 3 cm further away to count as "away"
const uint8_t NEAR_NEEDED = 3;          // near in 3 checks in a row -> ON
const unsigned long OFF_DELAY = 800;    // away for 0.8 s -> OFF
const unsigned long PING_GAP = 40;      // ms between pulses (let the old echoes fade)
bool tapOn = false;
uint8_t nearCount = 0;
unsigned long onSince = 0, awaySince = 0;
String cmd = "";

float readOnce() {
  digitalWrite(TRIG, LOW); delayMicroseconds(4);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 25000UL);     // 25 ms timeout = about 4 m
  if (us == 0) return -1;                              // no echo
  float d = us * 0.0343 / 2.0;                         // speed of sound 343 m/s, there and back
  if (d < 2 || d > 300) return -1;                     // outside what the HC-SR04 can measure
  return d;
}

float readMedian() {                                   // middle of 3 readings: one wild value is ignored
  float r[3];
  for (int i = 0; i < 3; i++) { r[i] = readOnce(); delay(PING_GAP); }
  // sort the 3 values (no echo = -1 sorts first)
  for (int i = 0; i < 2; i++) for (int j = 0; j < 2 - i; j++) if (r[j] > r[j + 1]) { float t = r[j]; r[j] = r[j + 1]; r[j + 1] = t; }
  return r[1];
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT); pinMode(LED, OUTPUT);
  digitalWrite(TRIG, LOW); digitalWrite(LED, LOW);
  Serial.begin(115200);
  Serial.println(F("# Touchless tap v2 ready (LED only, no water). T<cm>=threshold ?=settings"));
}

void handle(String c) {
  c.trim(); if (!c.length()) return;
  char k = toupper(c.charAt(0));
  if (k == 'T') { float t = c.substring(1).toFloat(); if (t >= 3 && t <= 60) thresholdCm = t; }
  Serial.print(F("# threshold_cm=")); Serial.println(thresholdCm);
}

void loop() {
  while (Serial.available()) { char ch = Serial.read(); if (ch == '\n' || ch == '\r') { handle(cmd); cmd = ""; } else if (cmd.length() < 12) cmd += ch; }

  float d = readMedian();
  unsigned long now = millis();
  bool handNear = (d > 0 && d < thresholdCm);
  bool handAway = (d < 0 || d > thresholdCm + HYST);

  if (!tapOn) {
    nearCount = handNear ? nearCount + 1 : 0;          // must be near several times in a row
    if (nearCount >= NEAR_NEEDED) {
      tapOn = true; onSince = now; awaySince = 0; nearCount = 0; digitalWrite(LED, HIGH);
      Serial.print(F("ON,")); Serial.println(now);
    }
  } else {
    if (handAway) { if (awaySince == 0) awaySince = now; } else awaySince = 0;
    if (awaySince && now - awaySince >= OFF_DELAY) {
      tapOn = false; digitalWrite(LED, LOW);
      Serial.print(F("OFF,")); Serial.print(now); Serial.print(','); Serial.println(now - onSince);
      awaySince = 0;
    }
  }
  Serial.print(F("D,")); Serial.print(now); Serial.print(','); Serial.print(d, 1); Serial.print(','); Serial.println(tapOn ? 1 : 0);
}
