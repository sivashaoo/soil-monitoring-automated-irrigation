# Wiring
Arduino Uno, low-voltage DC pump only.

| Device | Connection |
|---|---|
| Capacitive moisture sensor AO | A0 (0–5 V maximum) |
| Active-LOW relay input | D7 |
| Float switch | D4 to GND when water is sufficient; open when low |
| Manual request pushbutton | D2 to GND |
| Sensor ground | Uno GND |

Power modules according to their datasheets. Use a relay with a suitable input pull-up so it stays off during reset. Use a separate fused DC pump supply, normally-open relay contacts rated for motor startup current, and a suitable flyback diode across the DC pump (cathode to positive). Never power a pump from the Uno. Verify switch orientation and relay polarity with pump disconnected. An open float-switch wire inhibits watering; a short can defeat this protection.

Calibrate dry/wet thresholds in actual soil. The rail-value check detects some faults only; an unplugged analog input can float to plausible readings. Add independent protection before unattended operation.
