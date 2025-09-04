# SIT210 Task 4.3D – Arduino Project

This project is made for SIT210 Task 4.3D using Arduino Nano 33 IoT.

## Hardware Used
- Arduino Nano 33 IoT
- 3 LEDs with resistors
- Push Button
- PIR Motion Sensor
- Ultrasonic Sensor (HC-SR04)

## Connections
- Button → Pin 2  
- PIR Sensor → Pin 3  
- Ultrasonic: TRIG → Pin 6, ECHO → Pin 7  
- LED1 → Pin 9  
- LED2 → Pin 10  
- LED3 → Pin 11  

## Features
- LED1 toggles when button is pressed  
- LED2 turns on when PIR detects motion  
- LED3 blinks every 1 second  
- Ultrasonic sensor prints distance every second  

## Note
At first, I tried to use the SAMD Timer library as written in the task sheet, but my board had port and upload issues. I used the `millis()` function instead. This gave the same one-second timing in a simpler and more reliable way.
