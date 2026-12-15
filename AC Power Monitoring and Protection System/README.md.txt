AC Power Monitoring and Protection System

Overview

This project is an Arduino-based AC power monitoring and protection system designed to monitor electrical parameters and protect connected loads against excessive current.

The system uses a PZEM-004T energy monitoring module to measure voltage, current, and power. The readings are displayed on a 16x2 LCD, while an overload protection mechanism disconnects the load when the current reaches the preset threshold.

Features

- Real-time AC voltage measurement.
- Real-time current measurement.
- Power measurement.
- LCD display for monitoring system readings.
- Overcurrent protection with a 10A trip threshold.
- Automatic load disconnection during an overload condition.
- Buzzer and LED status indicators.
- Manual reset button.

Components Used

- Arduino Uno
- PZEM-004T V3.0 energy monitoring module
- External CT clamp
- 16x2 I2C LCD
- Relay module
- Buzzer
- Red and green LEDs
- Push button
- 5V AC-DC power supply
- Fuse and other supporting components

How It Works

The PZEM-004T measures the electrical parameters of the connected AC load and sends the readings to the Arduino.

The Arduino processes the readings and displays the voltage, current, and power on the LCD.

When the measured current reaches or exceeds the preset 10A threshold, the system activates its protection mechanism. The relay disconnects the load, the buzzer sounds, and the red LED indicates a trip condition.

A reset button is provided to restore normal operation when the fault condition has been cleared.

Circuit Design

The circuit schematic was designed using KiCad.

The "Circuit_Design" folder contains the schematic files, custom symbol library, and exported schematic PDF.

Project Images

Completed System

"Completed System" (Images/Completed_System.jpg.png)

Internal Wiring

"Internal Wiring" (Images/Internal_Wiring.jpg.jpg)

Source Code

The Arduino source code is available in the "Code" folder.

Tools and Technologies

- Arduino IDE
- KiCad
- Embedded C/C++
- Circuit Design
- Electronic Prototyping

Project Status

Completed prototype.
