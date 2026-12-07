WATER-SAVING TOUCHLESS TAP (safe model) - SETUP (MIS Science + Math + ICT, Grade 10 Project 12)

Files: index.html, touchless_tap.ino, sample_tap_log.csv
Website: upload index.html and sample_tap_log.csv, side by side (no folders).
1. Create a GitHub repository, e.g. TouchlessTap, and upload the files.
2. Settings > Pages > Deploy from a branch > main > / (root) > Save.
3. Open https://emanjeha.github.io/TouchlessTap/ in Chrome or Edge on a laptop.

Arduino (HC-SR04 + LED):
   HC-SR04 VCC -> 5V   GND -> GND   TRIG -> D9   ECHO -> D10
   LED (+) -> 220 ohm -> D13, LED (-) -> GND
Open touchless_tap.ino, choose Arduino Uno and the port, Upload. No library needed. Close the Serial Monitor.
Mount the sensor under a cardboard tap model, pointing down.

How to use:
1. Connect (or "Simulation" with a slider if there is no Arduino, or load the sample log).
2. Threshold: the tap turns ON when a hand is closer than 15 cm (change it and "Send to Arduino").
   The sketch averages 5 distance readings and waits 0.4 s before switching OFF (less flicker).
3. Pretend to wash your hands: wet, take the hand away to soap (about 20 s), come back to rinse.
4. The page logs every ON time and estimates the water: water = ON time x flow rate.
   The flow rate is a STATED EXAMPLE (6 L/min) - measure your own tap with a jug and a stopwatch if you
   can, and say which value you used. It compares with a tap left running from the first ON to the
   last OFF. Download the ON times and the distance log.

Safety: simulated tap only - USB power and low-voltage parts. No water and no mains wiring.

Sample files are DEMONSTRATION data: label them as demonstration data in reports.
