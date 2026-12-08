WATER-SAVING TOUCHLESS TAP (safe model) - SETUP (MIS Science + Math + ICT, Grade 10 Project 12) - VERSION 2

Files: index.html, touchless_tap.ino, sample_tap_log.csv, wiring.jpg
Website: upload ALL FOUR files to the repository, side by side (no folders). Replace the old files.
Open https://emanjeha.github.io/Water_Saving_Touchless_Tap/ in Chrome or Edge on a laptop.

WHAT CHANGED IN VERSION 2 (the LED kept switching ON and OFF):
 - The sketch waits 40 ms between sound pulses (version 1 waited only 8 ms, so old echoes were
   read as a "hand"), takes the middle of 3 readings, needs the hand near 3 times in a row before
   ON, and waits 0.8 s before OFF.
 - YOU MUST UPLOAD THE NEW touchless_tap.ino TO THE ARDUINO. The website shows a red warning if
   the old sketch is still running.
 - The website has a clear 3-step start, a big live tap display, a "Sensor health" card that says
   if the readings are steady or flickering (and why), a wiring picture and a problem finder.

Arduino (HC-SR04 + LED):
   HC-SR04 VCC -> 5V   GND -> GND   TRIG -> D9   ECHO -> D10
   D13 -> 220 ohm resistor -> LED long leg (+);  LED short leg (-) -> GND
Open touchless_tap.ino, choose Arduino Uno and the port, Upload. No library needed.
Close the Serial Monitor, then press Connect on the website.
Mount the sensor under a cardboard tap model, pointing down at open space (nothing closer than the
threshold except the hand).

If the LED still blinks every second with no hand: the sketch is NOT uploaded - a new Arduino runs
the "Blink" test program on pin 13.

Safety: model tap only - USB power and low-voltage parts. No water, no pump and no mains wiring.
Sample files are DEMONSTRATION data: label them as demonstration data in reports.
