# Community Dustbin System
### QR-Based Community Waste Management and Household Tracking

## Overview

The Community Dustbin System is a school-level environmental project proposing a technology-integrated approach to organised community waste disposal.

The idea uses unique QR codes to identify households, automate access to public dustbins and maintain digital records of household participation.

## Problem Statement

Improper waste disposal and the accumulation of garbage in public spaces are persistent challenges. The project explores how household-level tracking and incentive-based participation could encourage more responsible waste disposal.

## Original Prototype

A simplified physical prototype was developed using:

- Arduino Uno
- Servo motor
- Dustbin with an automated lid
- Four unique household QR codes
- Smartphone camera for QR scanning
- Laptop-based household status spreadsheet

### Demonstrated Working

1. Each of the four QR codes represented a different household.
2. The QR code was scanned using a smartphone.
3. The servo motor opened the dustbin lid automatically.
4. After a few seconds, the lid closed automatically.
5. The corresponding household's spreadsheet status changed from `Pending` to `Done`.

The Arduino was connected to the laptop through USB during the demonstration.

The exact original software and communication mechanism are unavailable.

## Proposed Features

The complete envisioned system included:

- Weekly household waste-disposal tracking.
- Identification of households missing disposal deadlines.
- Potential penalties for missed deadlines.
- Reward points for timely waste disposal.
- Redemption of reward points through participating establishments.
- Deployment of multiple community dustbins.

These were proposed features and were not implemented in the physical prototype.

## Project Structure

- `Documentation/` – Project report.
- `Images/` – Prototype photographs.
- `Videos/` – Demonstration videos.
- `Source-Code/` – Reconstructed software implementation.

## Future Scope

The concept could be developed into a centralised community waste-management platform with household records, automated reminders, reward management and multiple connected dustbins.

## Project Status

**Original school prototype:** Built and demonstrated.

**Software reconstruction:** To be developed and documented separately.

**Advanced community-management features:** Proposed; not implemented in the original prototype.