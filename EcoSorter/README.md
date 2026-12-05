# EcoSorter – AI-Based Waste Segregation System

## 1. Project Overview

EcoSorter is an automated waste segregation system developed as part of **PRITHVI FORGE**, a school-level environmental sustainability project.

The system uses computer vision and machine learning to identify waste as biodegradable or non-biodegradable and directs it towards the corresponding compartment using an automated lid mechanism.

The project explores how artificial intelligence, embedded systems and automation can contribute to more efficient waste management.

## 2. Problem Statement

Improper waste segregation makes recycling and waste treatment more difficult. Manual segregation can also be time-consuming and inconvenient.

EcoSorter explores an automated approach that identifies waste and assists in separating it at the point of disposal.

## 3. How It Works

The prototype combines an ESP8266 NodeMCU, an ultrasonic sensor, a servo motor, a camera and a laptop-based classification system.

The working process is:

1. **Waste Detection:** An ultrasonic sensor detects when an object is placed near the bin.
2. **Communication:** The NodeMCU notifies the laptop that an object has been detected.
3. **Image Capture:** A camera provides a live video stream to the laptop.
4. **Image Classification:** Python, OpenCV and a TensorFlow Lite model process the image and classify the waste.
5. **Result Transmission:** The classification result is sent back to the NodeMCU through HTTP communication.
6. **Automated Sorting:** The servo motor moves the lid towards the corresponding compartment.

The prototype distinguishes between two categories:
- Biodegradable
- Non-Biodegradable

## 4. Technologies Used

### Hardware
- ESP8266 NodeMCU
- Ultrasonic sensor
- Servo motor
- Camera
- Laptop for image processing and classification

### Software
- Python
- OpenCV
- NumPy
- TensorFlow Lite
- Arduino IDE
- ESP8266 Wi-Fi communication
- HTTP communication

## 5. Repository Structure

```text
EcoSorter/
│
├── Documentation/
│   └── ECO SORTER PROJECT REPORT.docx
│
├── Images/
│   └── Prototype photographs
│
├── ML-Models/
│   ├── waste_classification.keras
│   └── waste_classification.tflite
│
├── Source-Code/
│   ├── NodeMCU_ECO_SORTER.ino
│   └── script.py
│
└── Videos/
    └── Prototype demonstration videos
```

## 6. Implementation

The prototype integrates machine learning with an embedded hardware system.

The NodeMCU handles object detection and servo control, while the laptop performs image processing and waste classification.

The TensorFlow Lite model is used by the Python application for classification. The NodeMCU and laptop communicate over Wi-Fi using HTTP requests.

## 7. Future Scope

The project can be further developed through:

- Improved classification accuracy and support for additional waste categories.
- Fill-level monitoring.
- Moisture and temperature sensing.
- Remote monitoring and notifications.
- Improved mechanical design and sorting efficiency.
- Integration with IoT-based waste management platforms.

These are proposed improvements and should not be confused with features implemented in the original prototype.

## 8. Project Significance

EcoSorter demonstrates how machine learning and embedded systems can be combined to address an everyday environmental challenge.

It represents an exploration of technology-driven waste segregation and the potential of automation in sustainable waste management.

---

**Project:** PRITHVI FORGE  
**Component:** EcoSorter  
**Project Type:** School Project  
**Focus Areas:** Machine Learning | Embedded Systems | Computer Vision | Environmental Sustainability