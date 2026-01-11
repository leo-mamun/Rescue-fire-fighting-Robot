\# 🚒 Dual-Controller Fire Fighting Robot



\*\*An intelligent fire-fighting robot featuring a Master-Slave architecture using ESP32 and Arduino UNO.\*\*



!\[Project Status](https://img.shields.io/badge/Status-Completed-success)

!\[Language](https://img.shields.io/badge/Language-C%2B%2B%20(Arduino)-blue)

!\[Hardware](https://img.shields.io/badge/Hardware-ESP32%20%7C%20Arduino%20UNO-orange)



---



\## 📖 Table of Contents

\- \[Abstract](#-abstract)

\- \[Features](#-key-features)

\- \[System Architecture](#-system-architecture)

\- \[Hardware Components](#-hardware-requirements)

\- \[Software \& Libraries](#-software-setup)

\- \[How to Run](#-how-to-run)

\- \[Demo \& Paper](#-demo--documentation)



---



\## 📝 Abstract

This project presents a \*\*semi-autonomous fire-fighting robot\*\* designed to minimize human risk in hazardous environments. The system utilizes a \*\*Dual-Controller Architecture\*\*:

\- \*\*Master Unit (ESP32):\*\* Handles Bluetooth communication (Smartphone Control), environmental sensing (Gas, Temperature), and navigation logic.

\- \*\*Slave Unit (Arduino UNO):\*\* Dedicated to the fire suppression mechanism, controlling the Servo motor and Water Pump based on IR flame sensor data.



Communication between the two units is established via \*\*UART Serial Communication\*\*.



---



\## 🌟 Key Features

\* 📱 \*\*Smartphone Control:\*\* Manual navigation via Bluetooth (Dabble App).

\* 🔥 \*\*Auto Fire Detection:\*\* Uses IR Flame sensors to detect fire sources.

\* 💦 \*\*Smart Extinguisher:\*\* Auto-targeting using Servo Motor and Water Pump.

\* 📡 \*\*Master-Slave Communication:\*\* Efficient task distribution between ESP32 and Arduino.

\* 🚨 \*\*Environmental Monitoring:\*\* Detects smoke/gas using MQ-2 sensors.



---



\## ⚙️ System Architecture



\### Flowchart

!\[System Flowchart](Flowchart\_Image\_Name.png)

\*(Replace 'Flowchart\_Image\_Name.png' with your actual uploaded image filename)\*



\### Logic

The \*\*ESP32\*\* acts as the brain, processing user commands and sensors. If fire is detected, it sends a signal (`"F1"`) to the \*\*Arduino UNO\*\*, which then activates the fire-fighting mode to track and extinguish the flame.



---



\## 🛠 Hardware Requirements

1\.  \*\*Microcontrollers:\*\* ESP32 DOIT DevKit V1, Arduino UNO R3

2\.  \*\*Motors:\*\* DC Gear Motors (x2), Servo Motor (SG90)

3\.  \*\*Drivers:\*\* L298N Motor Driver

4\.  \*\*Sensors:\*\*

&nbsp;   \* IR Flame Sensors (x2)

&nbsp;   \* Ultrasonic Sensor (HC-SR04)

&nbsp;   \* Gas Sensor (MQ-2)

5\.  \*\*Power:\*\* Li-ion Batteries (12V for motors, 5V for MCUs)

6\.  \*\*Others:\*\* Water Pump, Chassis, Jumper Wires.



---



\## 💻 Software Setup

The firmware is written in \*\*C++\*\* using the \*\*Arduino IDE\*\*.



\### Required Libraries:

\* `DabbleESP32.h` (For Bluetooth Control)

\* `Servo.h` (Standard Arduino Library)


## 🚀 How to Run

1\.  \*\*Download\*\* the repository.

2\.  Open `Master\_ESP32.ino` in Arduino IDE and upload it to the \*\*ESP32\*\*.

3\.  Open `Slave\_Arduino.ino` in Arduino IDE and upload it to the \*\*Arduino UNO\*\*.

4\.  \*\*Connect\*\* the hardware components as per the circuit diagram.

5\.  Install the \*\*Dabble App\*\* on your smartphone and connect via Bluetooth.

6\.  Power on the robot!





