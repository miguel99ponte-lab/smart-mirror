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
2. **Energy Efficiency & Safety:** Automatically powers down the monitor's HDMI output when no user is present in front of the mirror and triggers both local audible buzzer alerts and a visual **Red Alert** (flashing the display red) whenever unusual gas, temperature, or humidity levels are detected.

---

## System Architecture & Hardware

| Node / Subsystem | Hardware | Role & Communication |
| :--- | :--- | :--- |
| **Central Hub** | **Raspberry Pi 3 Model B+** | Hosts the **Mosquitto MQTT Broker**, runs **MagicMirror²** (UI with **Red Alert** visual warning), executes the **Python** face-detection & HDMI control script, handles a physical power button, and applies a delayed boot refresh (`F5`). |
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
* **Setup Steps:**
  1. Clone this repository onto the Raspberry Pi:
     ```bash
     git clone [https://github.com/miguel99ponte-lab/smart-mirror.git](https://github.com/miguel99ponte-lab/smart-mirror.git)
     cd smart-mirror
     ```
  2. Copy the MagicMirror² configuration files and MQTT module settings into your `~/MagicMirror/config/` directory.
  3. Enable the Mosquitto service on boot (`sudo systemctl enable mosquitto`).
  4. Configure the autostart script to launch the MagicMirror² server, Chromium in kiosk mode with a **delayed `F5` refresh** (preventing Chromium from loading before the local server is ready), the Python face-detection script, and the GPIO physical power button listener.

### 2. ESP32 Sensor Nodes & ESP32-CAM
* **IDE & Board Package:**
  * Arduino IDE with **`esp32` by Espressif Systems (`v3.3.12`)** installed via Board Manager.
* **Required Libraries & Directives (Installed via Library Manager):**
  * **`DHT sensor library` by Adafruit (`v1.4.7`)** — `#include <DHT.h>`
  * **`Adafruit Unified Sensor` by Adafruit (`v1.1.15`)** — required dependency for Adafruit sensor drivers
  * **`ArduinoJson` by Benoit Blanchon (`v7.4.3`)** — `#include <ArduinoJson.h>` (JSON payload formatting for MQTT messages)
  * **`PubSubClient` by Nick O'Leary** — `#include <PubSubClient.h>` (MQTT client communication with Mosquitto)
  * **`WiFi.h`**, **`esp_camera.h`**, and **`WebServer.h`** (built into the ESP32 core for Wi-Fi connectivity and ESP32-CAM HTTP video streaming)
  * *Additional environment libraries installed during development/testing:* `Adafruit NeoPixel` (`v1.15.6`), `DallasTemperature` (`v4.0.6`), `OneWireNg` (`v0.14.1`)
* **Flashing:**
  1. Open the respective `.ino` sketches in the `esp32/` folder.
  2. Configure your Wi-Fi credentials and room parameters (see [Available Parameters](#available-parameters)).
  3. Flash each of the 3 sensor nodes and the ESP32-CAM board.

---

## Getting Started & Functioning Modes

### Execution Instructions
1. **Power on the Sensor Nodes & ESP32-CAM:** Ensure all 3 sensor boxes and the camera module connect to the local Wi-Fi network and start publishing to the Raspberry Pi's IP address.
2. **Start the Smart Mirror:** Press the **physical power button** connected to the Raspberry Pi GPIO.
3. **Automatic Boot Sequence:**
   * Mosquitto starts in the background.
   * MagicMirror² initializes the local web server.
   * Chromium opens the dashboard and triggers a delayed `F5` refresh once the server is active.
   * The Python vision module connects to the ESP32-CAM HTTP stream.

### Functioning Modes
* **Active Display Mode:** When a face is detected by the ESP32-CAM stream, the HDMI output remains ON, displaying time, Coimbra weather, and live room telemetry
