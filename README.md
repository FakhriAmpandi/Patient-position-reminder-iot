# Patient Position Reminder System Using IoT

An IoT-based patient position reminder system designed to assist caregivers in reminding bedridden or immobile patients to change their position at scheduled intervals.

## Project Overview

The system uses a NodeMCU ESP8266 as the main controller and integrates a potentiometer, slide switch, OLED display, RGB LED, and piezo buzzer to provide local reminders. The system is also connected to the Blynk IoT platform for remote monitoring and notification.

## Features

- Adjustable reminder duration using a potentiometer
- OLED display for system status, current position, and remaining time
- RGB LED status indication
- Piezo buzzer alarm when the reminder time expires
- Automatic recommended position sequence
- Blynk IoT dashboard for remote monitoring
- Remote notification when a position change is required
- Local operation even without internet connectivity

## Hardware and IoT Dashboard

![Patient Position Reminder System](images/project-overview.jpg)

The image above shows the physical hardware prototype together with the Blynk IoT platform used for remote monitoring.

## Components

- NodeMCU ESP8266
- OLED Display
- Potentiometer
- Slide Switch
- RGB LED
- Piezo Buzzer
- Resistors
- Breadboard
- Jumper Wires

## Technologies Used

- Arduino IDE
- C/C++
- ESP8266 Wi-Fi
- Blynk IoT

## System Operation

The system operates in three main modes:

1. **Set Mode** – The caregiver sets the reminder duration using the potentiometer.
2. **Run Mode** – The system counts down the selected duration while displaying the current position and remaining time.
3. **Alarm Mode** – When the timer expires, the RGB LED and piezo buzzer provide an alert, while the OLED displays the next recommended position.

At the same time, important system information is transmitted to the Blynk dashboard for remote monitoring.

## Future Improvements

Future improvements may include pressure sensors for automatic position detection, data logging for patient care analysis, mobile application customization, and automated bed positioning.

## Disclaimer

This project is developed as an educational IoT prototype and is not intended to replace professional medical equipment or clinical procedures.
