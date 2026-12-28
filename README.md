# Deciblit - Arduino-Based Noise Monitoring and Warning System

## About the Project

DECIBLIT is an Arduino-based noise monitoring system designed to measure the surrounding sound level and notify users when the environment becomes too noisy.

The system uses a microphone sensor to detect environmental noise, an LCD to display the estimated noise level, and LED indicators to communicate the current noise condition. An audible siren provides an additional warning when the detected noise reaches the configured critical level.

DECIBLIT aims to provide a simple and understandable way of monitoring noise in places such as classrooms, offices, libraries, and other environments where noise awareness is important.

## Features

- Noise Detection: Detects surrounding sound using a microphone sensor.
- LCD Display: Displays the estimated noise level and current status.
- LED Indicators: Uses green, yellow, and red LEDs to represent different noise conditions.
- Audible Warning: Activates an alarm when the noise reaches the critical threshold.
- Arduino-Based Operation: Uses an Arduino Uno as the main controller.

## Hardware Components

| Component | Purpose |
| -------- | -------- |
| Arduino Uno R3 | Main Controller |
| GY-MAX4466 | Detects surrounding sound |
| 16x2 I2C | Displays noise readings and status |
| Green LED | Indicates quiet conditions |
| Red LED | Indicates moderate noise |
| Yellow LED | Indicates excessive noise |
| 330-ohm Resistors | Limits LED current |
| Active Buzzer / 12V | Provides audible warning |
| MOSFET Driver Module | Controls the external 12V siren |
| 12V DC Power | Powers the external siren|

## Pin Configuration

| Component | Arduino Pin |
| -------- | -------- |
| Microphone OUT | A2 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Green LED | D9 |
| Yellow LED | D8 |
| Red LED | D10 |
| Buzzer / Siren Control | D11 |

You may check it pinning diagram in the figures

## System Requirements

- Arduino IDE
- LiquidCrystal_I2C library
- Arduino Uno board support

## How the System Works

1. The microphone sensor continuously detects surrounding sound.
2. The Arduino reads and processes the microphone signal.
3. The system estimates the noise level based on the sensor readings.
4. The LCD displays the estimated noise level and corresponding status.
5. The LED indicators change depending on the configured noise thresholds.
6. When the noise reaches the critical threshold, the audible warning is activated.

## Noise Level Indicators

| Green LED | Quiet | Noise is below the warning threshold |
| Yellow LED | Moderate | Noise has reached the warning threshold |
| Red LED | Too Loud | Noise has reached the critical threshold |
| Siren | Alarm | Provides an audible warning during critical noise conditions |

## Installation and Setup

1. Download or clone this repository.
2. Open the src/deciblit.ino file using Arduino IDE.
3. Install the required LCD library.
4. Connect the components according to the wiring diagram.
5. Select Arduino Uno as the target board.
6. Select the correct serial port.
7. Upload the program to the Arduino Uno.
8. Test the microphone, LCD, LEDs, and alarm system.

## Important Notes

The displayed noise values are currently estimated readings and should not be treated as certified sound pressure level measurements in decibels (dB). Proper calibration against a reference sound level meter is required for accurate dB measurements.

The system is intended for noise monitoring and awareness, not as a certified acoustic measurement instrument.


