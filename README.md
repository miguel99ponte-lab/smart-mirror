# IoT Smart Mirror Prototype

* **Authors:** Miguel Ponte, Hugo Berto
* **Version:** `v1.5` (December 2026)
* **Repository URL:** `https://github.com/miguel99ponte-lab/smart-mirror.git`

---

## Table of Contents
- [Description & Overall Functionality](#description--overall-functionality)
- [System Architecture & Hardware](#system-architecture--hardware)
- [Prerequisites & Installation](#prerequisites--installation)
- [Getting Started & Functioning Modes](#getting-started--functioning-modes)
- [Available Parameters](#available-parameters)
- [Physical Build & Mirror Frame](#physical-build--mirror-frame)
- [Contributing & Version Control Guidelines](#contributing--version-control-guidelines)

---

## Description & Overall Functionality

This project consists of an IoT **Smart Mirror prototype** designed to monitor indoor home conditions and display key real-time daily information—such as the current time, local weather, and outdoor temperature (configured for **Coimbra, Portugal**)—alongside multi-room environmental telemetry and automated presence-based display power control.

The system addresses two main objectives:
1. **Centralized Daily & Home Telemetry:** Aggregates gas, temperature, and humidity readings from three separate rooms into a clean mirror interface.
2. **Energy Efficiency & Safety:** Automatically powers down the monitor's HDMI output when no user is present in front of the mirror and triggers local audible buzzer alerts on sensor nodes when gas thresholds are exceeded.

---

## System Architecture & Hardware

| Node / Subsystem | Hardware | Role & Communication |
| :--- | :--- | :--- |
| **Central Hub** | **Raspberry Pi 3 Model B+** | Hosts the **Mosquitto MQTT Broker**, runs **MagicMirror²** (UI), executes the **Python** face-detection & HDMI control script, handles a physical power button, and applies a delayed boot refresh (`F5`). |
| **Sensor Enclosures (x3)** | **ESP32** + **MQ-2** (gas) + **DHT11** (temp/humidity) + **Passive Buzzer** | Three independent room boxes collecting indoor metrics and publishing JSON telemetry over Wi-Fi via **MQTT**. |
| **Camera Node** | **ESP32-CAM** | Streams live video frames over **HTTP** to the Raspberry Pi for real-time face detection. |
| **Physical Enclosure** | **40 cm x 70 cm** glass (**4 mm** thick), wooden frame, mirror vinyl film, LCD monitor | Conceals internal electronics behind reflective mirror vinyl while allowing high-contrast UI elements to shine through. |

---

## Prerequisites & Installation

### 1. Raspberry Pi 3 Model B+
* **OS:** Raspberry Pi OS (with Desktop / Chromium)
* **Dependencies:**
  * [MagicMirror²](https://magicmirror.builders/)
  * Mosquitto MQTT Broker & Client (`sudo apt install mosquitto mosquitto-clients`)
  * Python 3 with OpenCV and GPIO/display control libraries (`pip install opencv-python requests` or system packages)
