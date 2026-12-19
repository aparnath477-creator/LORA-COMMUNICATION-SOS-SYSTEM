# 🚨 RESCUE LoRa
### GPS-Based Emergency Communication Device

**A proposed low-cost emergency communication system using ESP32, LoRa and GPS technology.**

> **Project status:** Academic prototype under development. Features and performance are described as verified only when supporting test evidence is available.

## Overview

RESCUE LoRa is designed to send an SOS alert and available geographical coordinates between two units using a direct LoRa radio link. It is intended for situations where cellular coverage or mobile internet may be unavailable.

The proposed system has:
- **Sender unit:** ESP32, GPS receiver, LoRa transceiver and SOS push button.
- **Receiver unit:** ESP32, LoRa transceiver and OLED display.

When SOS is activated, the sender prepares an emergency packet using available GPS information and transmits it over LoRa. The receiver is designed to display the alert and location information.

## Problem

In remote or disaster-affected locations, cellular communication may be unavailable. This can make it difficult to send a distress alert and communicate a person's location. RESCUE LoRa explores a direct, low-power radio link as an alternative for short emergency data messages.

## Objectives

1. Develop a sender and receiver architecture using ESP32.
2. Acquire GPS coordinates at the sender when a valid GPS fix is available.
3. Provide a simple SOS activation interface.
4. Transmit emergency information over a LoRa radio link without relying on mobile internet.
5. Display received alert information on an OLED screen.
6. Evaluate communication reliability, range, GPS behaviour and battery performance through testing.

## System Architecture

```text
                 SENDER UNIT
       ┌────────────────────────────┐
       │        SOS Button          │
       │             │              │
       │        ESP32 Board         │◄──── GPS Receiver
       │             │              │
       │        LoRa Module         │
       └─────────────┬──────────────┘
                     │
              LoRa Radio Link
                     │
       ┌─────────────▼──────────────┐
       │        LoRa Module         │
       │             │              │
       │        ESP32 Board         │
       │             │              │
       │        OLED Display        │
       └────────────────────────────┘
                RECEIVER UNIT
```

**Data flow:** SOS activation → GPS data availability check → emergency packet preparation → LoRa transmission → receiver processing → OLED display.

## Hardware

| Component | Intended role |
|---|---|
| ESP32 DevKit V1 | Main controller for sender and receiver |
| SX1278 / RA-02 LoRa module | Wireless data transmission and reception |
| GPS receiver | Provides geographical coordinates |
| I²C OLED display | Displays received alert and location |
| SOS push button | Triggers the emergency alert |
| Suitable LoRa antenna | Radio communication |
| Rechargeable battery and regulation | Portable power (design to be finalised) |

**Important:** Confirm the exact module models, supply requirements, antenna compatibility and final pin connections against the actual hardware before building or reproducing the circuit.

## Software and Interfaces

- Arduino IDE
- ESP32 board support package
- Embedded C/C++
- SPI — ESP32 to LoRa transceiver
- UART — ESP32 to GPS receiver
- I²C — ESP32 to OLED display
- Compatible LoRa, GPS parsing and OLED libraries (record the exact libraries and versions used in the final build)

## Working Principle

1. The sender is powered on and the GPS receiver attempts to obtain a position fix.
2. The ESP32 monitors the SOS push button.
3. When SOS is activated, the sender prepares an emergency packet.
4. If valid GPS coordinates are available, they are included; otherwise, the packet should clearly indicate that location is unavailable.
5. The LoRa module transmits the packet to the receiver.
6. The receiver ESP32 processes the received packet and displays the alert and available location on the OLED.

## Technology Readiness Level (TRL)

**Provisional assessment from the current project report: TRL 2 — Technology concept formulated.**

The project report documents the concept and proposed architecture. It does not provide verified end-to-end SOS transmission, measured communication range, GPS accuracy or battery-runtime results. Therefore, a higher TRL should not be claimed from the report alone.

**Evidence needed to reassess TRL:**
- Completed sender and receiver hardware.
- Final, tested firmware for both units.
- Demonstration of an SOS packet transmitted and received.
- Test records, photographs or video.
- Measured range and packet-delivery results under stated conditions.
- GPS and battery test results.

If a working experimental proof of concept has already been demonstrated, the team may be able to justify TRL 3 with evidence. TRL should be updated only after reviewing that evidence.

## Current Development Status

| Item | Status stated in the project report |
|---|---|
| Project concept and architecture | Defined |
| ESP32 DevKit V1 platform | Available to project |
| Receiver SPI and OLED pin mapping | Recorded as reference; verify against final build |
| SX1278 / RA-02 hardware | Planned / exact module to confirm |
| GPS module and sender wiring | Planned / exact model and pins to confirm |
| Sender and receiver firmware | Final tested sketches need to be added |
| End-to-end SOS transmission | Not claimed as verified in the report |
| 15–20 km communication distance | Target only; not measured |
| Portable battery system | Design stage |
| Relay/repeater node | Future extension |
| 3D-printed enclosure | Planned |

## Validation Plan

Record the test setup and actual results before publishing performance claims.

| Test | What to record |
|---|---|
| SOS activation | Whether the sender detects the button press |
| Packet reception | Whether the receiver receives and displays the alert |
| GPS | Fix availability and coordinate error against a suitable reference |
| Range | Distance, terrain, antenna setup and radio settings |
| Reliability | Packets sent, packets received and packet delivery ratio |
| Battery | Runtime under a defined operating condition |

Do not describe target values as achieved results. Do not use this educational prototype as a substitute for certified emergency or life-safety equipment.

## Limitations

- Actual communication range has not been established in the report.
- GPS availability and accuracy depend on satellite visibility and the selected GPS module.
- Battery runtime and power behaviour require testing.
- Acknowledgement and retry functions are future work unless implemented and tested.
- Relay/repeater communication is a proposed extension, not a completed feature.

## Future Enhancements

- Add receiver acknowledgement and sender retry logic.
- Develop a relay/repeater node with duplicate-packet protection.
- Complete a rechargeable battery subsystem with protection and battery-level monitoring.
- Design a compact enclosure.
- Add sender identification, timestamps and message sequence numbers.
- Develop a gateway or map interface for received coordinates.
- Conduct open-field, obstructed-path and battery-endurance tests and publish measured results.
- Add a false-trigger prevention mechanism.

## Team

| Team member | Register number | Role |
|---|---|---|
| Antony Amalesh J | 26EC019 | Project team |
| Aparnath | 26EC021 | Project lead |
| Shri Nishanth | 26EC301 | Project team |
| Pradeep C V | 26CB034 | Project team |

**Department:** Electronics and Communication Engineering  
**Institution:** KPR Institute of Engineering and Technology, Coimbatore  
**Event:** Fusion Hackathon — 24-hour hackathon  
**Date:** 5 December 2026

## Repository Structure

```text
RESCUE-LoRa/
├── README.md
├── Documentation/
│   └── Rescue_LoRa_Project_Report.pdf
├── Code/
│   ├── Sender/
│   └── Receiver/
├── Hardware/
└── Images/
```

Add the actual sender and receiver sketches, verified circuit diagrams and genuine project photographs to the relevant folders when available.

## References

The project report identifies the following technical references. Confirm the exact versions and links relevant to the components and libraries used in the final build:

- Semtech — SX1276/77/78/79 LoRa Transceiver Datasheet.
- Espressif Systems — ESP32 documentation and datasheets.
- Ai-Thinker — RA-02 module documentation.
- Arduino — Arduino IDE documentation: https://docs.arduino.cc/
- TinyGPSPlus — GPS parsing library documentation.
- LoRa Alliance — LoRa technology resources: https://lora-alliance.org/

---

**RESCUE LoRa — Exploring emergency communication beyond cellular coverage.**
