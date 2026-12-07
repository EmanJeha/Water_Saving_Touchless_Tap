/*
  WATER-SAVING TOUCHLESS TAP (safe model) - MIS Project 12
  Board: Arduino Uno.  Sensor: HC-SR04 ultrasonic distance sensor.  Output: one LED = "tap ON".
  NO real water, NO valve, NO mains wiring. USB power only.

  Wiring:  HC-SR04 VCC  -> 5V          HC-SR04 GND  -> GND
           HC-SR04 TRIG -> D9          HC-SR04 ECHO -> D10
           LED long leg (+) -> 220 ohm resistor -> D13      LED short leg (-) -> GND
  No library is needed.

  The sketch averages 5 distance readings, turns the "tap" ON when a hand is closer than the
  threshold (15 cm) and OFF again when the hand moves away (with 2 cm hysteresis and a short
  delay so the LED does not flicker).

  Serial: 115200 baud. Lines sent (every 100 ms and on every change):
     D,time_ms,distance_cm,tap        tap = 1 ON / 0 OFF     (distance -1 = no echo / out of range)
     ON,time_ms                       the tap has just turned ON
     OFF,time_ms,on_time_ms           the tap has just turned OFF, and how long it was ON
  Commands:  T15 = set threshold to 15 cm    ? = settings
*/
const uint8_t TRIG = 9, ECHO = 10, LED = 13;
float thresholdCm = 15.0;
const float HYST = 2.0;                 // must move 2 cm further away to switch OFF
const unsigned long OFF_DELAY = 400;    // ms the hand must be away before switching OFF
bool tapOn = false;
unsigned long onSince = 0, awaySince = 0, nextReport = 0;
String cmd = "";

float readOnce() {
  digitalWrite(TRIG, LOW); delayMicroseconds(3);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 25000UL);     // 25 ms timeout = about 4 m
  if (us == 0) return -1;                              // no echo
  return us * 0.0343 / 2.0;                            // speed of sound 343 m/s, there and back
}

float readAveraged() {                                 // average of 5 good readings (noise filter)
  float sum = 0; int n = 0;
  for (int i = 0; i < 5; i++) { float d = readOnce(); if (d > 1 && d < 400) { sum += d; n++; } delay(8); }
  return n ? sum / n : -1;
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT); pinMode(LED, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("# Touchless tap model ready (LED only, no water). T<cm>=threshold ?=settings"));
}

void handle(String c) {
  c.trim(); if (!c.length()) return;
  char k = toupper(c.charAt(0));
  if (k == 'T') { float t = c.substring(1).toFloat(); if (t >= 3 && t <= 60) thresholdCm = t; }
  Serial.print(F("# threshold_cm=")); Serial.println(thresholdCm);
}

void loop() {
  while (Serial.available()) { char ch = Serial.read(); if (ch == '\n' || ch == '\r') { handle(cmd); cmd = ""; } else if (cmd.length() < 12) cmd += ch; }

  float d = readAveraged();
  unsigned long now = millis();
  bool handNear = (d > 0 && d < thresholdCm);
  bool handAway = (d < 0 || d > thresholdCm + HYST);

  if (!tapOn && handNear) {
    tapOn = true; onSince = now; digitalWrite(LED, HIGH);
    Serial.print(F("ON,")); Serial.println(now);
  }
  if (tapOn) {
    if (handAway) { if (awaySince == 0) awaySince = now; } else awaySince = 0;
    if (awaySince && now - awaySince >= OFF_DELAY) {
      tapOn = false; digitalWrite(LED, LOW);
      Serial.print(F("OFF,")); Serial.print(now); Serial.print(','); Serial.println(now - onSince);
      awaySince = 0;
    }
  }
  if ((long)(now - nextReport) >= 0) {
    nextReport = now + 100;
    Serial.print(F("D,")); Serial.print(now); Serial.print(','); Serial.print(d, 1); Serial.print(','); Serial.println(tapOn ? 1 : 0);
  }
}
