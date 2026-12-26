# IIoT-Based Pump Condition Monitoring System

An ESP32-based industrial pump condition monitoring system.

## Hardware

- ESP32 DevKit V1
- MPU6050 Vibration Sensor
- 10K B3950 NTC Temperature Sensor
- 1602 I2C LCD
- 12V DC Gear Motor

## Software

- Arduino C++
- Python
- Tkinter
- SQLite

## Features

- Real-time temperature monitoring
- Vibration monitoring
- Wi-Fi communication
- Fault detection
- Historical data visualization

## Hardware Architecture

### Circuit Wiring Diagram

![Pump Monitoring Circuit](hardware/diagrams/PumpWiringFinal.svg)

### Hardware Components

| Component | Specification | ESP32 Pin |
| ----------- | --------------- | ----------- |
| Microcontroller | ESP32 DevKit V1 | - |
| Temperature Sensor | NTC 10K B3950 | GPIO34 |
| Fixed Resistor | 9.73 kΩ | Voltage Divider |
| Vibration Sensor | SW-420 | GPIO19 |
| LCD Display | 1602 I2C | GPIO21, GPIO22 |
| Communication | Wi-Fi | Integrated |
