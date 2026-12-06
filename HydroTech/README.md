# HydroTech – Automated Water-Surface Waste Collection Robot

## 1. Project Overview

HydroTech is a school-level environmental sustainability project that explores the use of automation and robotics to collect floating waste from local water bodies such as ponds and rivers.

The project was designed to reduce the effort involved in manual waste collection by developing a remotely controlled prototype with an automated conveyor mechanism.

The original prototype was developed as part of the broader PRITHVI FORGE initiative.

## 2. Problem Statement

Floating plastic waste and other debris accumulate in water bodies and negatively affect aquatic environments.

Manual collection can be time-consuming and requires continuous human effort. HydroTech explores how a small robotic system could assist in collecting floating waste more efficiently.

## 3. Objectives

- Develop a floating robotic platform for water-surface waste collection.
- Enable remote movement control.
- Detect objects in the robot's forward path.
- Automate the conveyor mechanism when an object is detected.
- Collect floating debris using a conveyor and mesh bag.
- Explore the possibility of adding navigation and environmental monitoring features.

## 4. Original Prototype

The school-level demonstration prototype consisted of:

- NodeMCU ESP8266 microcontroller
- L298N motor driver modules
- DC motors for paddle-wheel movement
- Two paddle wheels for propulsion
- An inclined conveyor mechanism
- J-shaped hooks attached to the conveyor belt
- HC-SR04 ultrasonic sensor
- Mesh collection bag
- Rechargeable lithium-ion battery pack
- Mobile phone hotspot and browser-based control interface

## 5. Working Principle

### 5.1 Movement

Two paddle wheels were positioned on opposite sides of the robot.

The wheels were independently controlled to achieve forward and backward movement and to turn left or right.

### 5.2 Object Detection

An ultrasonic sensor mounted at the front detected objects within its sensing range.

The sensor provided distance-based detection. It did not identify or classify the type of waste.

### 5.3 Waste Collection

The conveyor consisted of a continuous belt fitted with J-shaped hooks.

As the belt moved, the hooks caught floating objects and carried them upwards. At the upper end, the hooks turned over and released the collected material into a mesh bag.

### 5.4 Automatic Conveyor Activation

The ultrasonic sensor was used to trigger the conveyor when an object entered the detection range.

The conveyor could also be controlled manually through the mobile interface.

### 5.5 Remote Control

The NodeMCU connected to a mobile phone's Wi-Fi hotspot.

The user accessed a local webpage through a browser using the NodeMCU's local IP address.

The interface provided seven controls:

- Forward
- Backward
- Left
- Right
- Stop
- Conveyor ON
- Conveyor OFF

## 6. Software and Technologies

| Component | Purpose |
|---|---|
| NodeMCU ESP8266 | Main controller |
| Arduino IDE | Firmware development |
| Embedded C/C++ | Microcontroller programming |
| HTML | Control interface |
| CSS | Interface styling |
| JavaScript | Sending control commands |
| Wi-Fi | Communication between phone and robot |

## 7. Prototype Limitations

The original demonstration prototype implemented basic movement, ultrasonic object detection, remote control and conveyor-based collection.

It did not implement autonomous route navigation, GPS tracking, machine-learning-based waste classification, automatic return-to-shore functionality or water-quality monitoring.

These were part of the broader proposed system.

## 8. Proposed Advanced Features

The following features were envisioned for future development:

- Preset route navigation.
- Image processing and machine-learning-based waste classification.
- Differentiation between floating waste and natural materials such as leaves.
- Weight-based monitoring of the collection bag.
- Automatic return to shore when the collection capacity is reached.
- GPS-based location tracking.
- Fault detection and emergency notifications.
- Water-quality monitoring using suitable sensors.
- Solar energy integration.

These features represent the proposed direction of development and were not implemented in the original demonstration prototype.

## 9. Reconstructed Software

The original source code was not available during project recovery.

The software files in this repository are reconstructed implementations based on the remembered functionality and documented behaviour of the original prototype.

They are intended to preserve the project's core control logic and provide a foundation for further development. Physical hardware validation remains necessary.

## 10. Project Significance

HydroTech demonstrates how embedded systems, robotics and automation can be explored to address environmental challenges.

Although the original prototype implemented only a portion of the complete concept, it provided a foundation for exploring automated waste collection in local water bodies.

## 11. Project Team

**Original School Project Team:**
- Neha S
- Nakshatra Sudhakaran
- Adwaith S

**Project Guide:** Meera V, PGT Physics

---

Part of **PRITHVI FORGE – Integrated Waste Management and Environmental Sustainability Initiative**.