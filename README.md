# Soil Monitoring & Automated Irrigation
Arduino Uno prototype using capacitive soil sensing, hysteresis and a low-voltage pump.

![Wiring overview](hardware/circuit-diagram.svg)

## Components Required

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | Arduino Uno | Controller |
| 1 | Capacitive soil-moisture sensor (0–5 V analog output) | Moisture input |
| 1 | Active-LOW relay module with suitable input pull-up | Pump switch |
| 1 | Float switch | Low-water interlock |
| 1 | Normally-open pushbutton | Manual request |
| 1 each | Low-voltage DC pump, suitably rated flyback diode, separate fused DC supply | Pump and motor protection |
| 1 | USB cable / suitable USB power supply | Board power and programming |
| As needed | Breadboard and jumper wires | Low-voltage bench connections |

## Features
- Ten-sample moisture averaging; dry/wet thresholds 650/580 (calibrate).
- Float-switch water availability interlock.
- Manual watering request with safety interlocks retained.
- 30-second maximum continuous run and 60-second rest.
- Serial monitoring at 9600 baud.

## Setup
Open [SoilIrrigation.ino](SoilIrrigation/SoilIrrigation.ino) in Arduino IDE, select Uno and follow [connections](hardware/connections.md). Test without pump power first. Manual button toggles a watering request; automatic irrigation remains enabled. Manual requests cannot bypass the rest timer or water interlock.

## Limitations
No flow feedback or guaranteed dry-run detection; float switch checks tank level only. Analog fault detection is partial. Timing and thresholds are example settings. Compilation and physical testing pending. Temperature, humidity and OLED are not implemented in this version.

Author: Sivasahoo
