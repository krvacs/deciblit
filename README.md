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
