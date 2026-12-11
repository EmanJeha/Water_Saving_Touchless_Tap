WATER-SAVING TOUCHLESS TAP – v3 (the website controls the Arduino)

What changed
- No Arduino IDE needed. Press "Install on Arduino" on the website: it puts the tap program on the board through the USB cable (about 10 seconds, once per Arduino).
- The website decides when the tap opens and closes (distance, how many readings, OFF delay) and switches the LED. Change the rules on the page; they work at once.
- "Test LED" makes the LED blink twice, to check the wiring.
- Without a laptop, the Arduino runs the tap by itself: ON closer than 15 cm, OFF 0.8 s after the hand leaves. Power it from any USB charger.

Needs
- Chrome or Edge on a laptop (Web Serial). Not on phones or tablets.
- Arduino Uno R3 (or a Nano with ATmega328P). The Uno R4 is not supported.
- Close the Arduino IDE / Serial Monitor before Install or Connect.

Wiring (same as before, see wiring.jpg)
HC-SR04: VCC -> 5V, GND -> GND, TRIG -> D9, ECHO -> D10
LED: long leg -> 220 ohm resistor -> D13, short leg -> GND

Files
index.html          the website (upload to GitHub as before)
tap_program.hex     the program the website installs (also inside index.html)
touchless_tap.ino   optional: the v2 sketch for the Arduino IDE (the board decides by itself)
sample_tap_log.csv  example data for "Sample log"
wiring.jpg          wiring diagram
