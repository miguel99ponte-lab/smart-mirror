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
* **Active Display Mode:** When a face is detected by the ESP32-CAM stream, the HDMI output remains ON, displaying time, Coimbra weather, and live room telemetry (gas, temperature, humidity).
* **Standby / Power-Saving Mode:** If **no face is detected for 1 minute**, the Python script cuts the HDMI signal so the unit behaves purely as a standard reflective mirror and saves energy. Detection of a face immediately wakes the HDMI output.
* **Red Alert Mode (Environmental Anomaly):** Whenever any sensor node detects unusual readings—such as excessively high temperature, abnormal humidity, or gas levels above the defined threshold—the mirror display **flashes red** to provide an immediate visual warning alongside the local **passive buzzer** alarm.
* **Safe Shutdown Mode:** Pressing the physical power button triggers a clean OS shutdown sequence on the Raspberry Pi.

---

## Available Parameters

Key parameters that can be configured directly in the source files before deployment:

| File / Node | Parameter / Variable | Example Value | Description |
| :--- | :--- | :--- | :--- |
| **ESP32 Sensor Firmware** | `MQTT_TOPIC` | `"esp/sala"` | Defines the MQTT topic used to route JSON data to a specific room on the display. |
| **ESP32 Sensor Firmware** | `CLIENT_ID` | `"ESP-SALA"` | Unique MQTT device identifier distinguishing each of the 3 sensor enclosures. |
| **ESP32 Sensor Firmware** | `MQTT_SERVER` | `"192.168.1.X"` | Local IP address of the Raspberry Pi running Mosquitto. |
| **ESP32 Sensor Firmware / UI** | `GAS_THRESHOLD` / `TEMP_THRESHOLD` / `HUMIDITY_THRESHOLD` | e.g., `400` / `35.0` / `80.0` | Anomaly thresholds for gas, temperature, and humidity that trigger the **Red Alert** flashing display and local passive buzzer. |
| **Python Vision Script** | `CAMERA_STREAM_URL` | `"http://192.168.1.Y/stream"` | HTTP endpoint served by the ESP32-CAM. |
| **Python Vision Script** | `NO_FACE_TIMEOUT` | `60` (seconds) | Inactivity duration (1 minute) before turning off the HDMI output. |
| **Boot / Autostart Script** | `REFRESH_DELAY` | `10` (seconds) | Delay before sending `F5` to Chromium so MagicMirror² finishes starting. |
| **MagicMirror² Config** | `location` / `locationID` | `"Coimbra, PT"` | Sets the city for real-time weather and temperature forecasts. |

---

## Physical Build & Mirror Frame

* **Mirror Glass:** **40 cm x 70 cm** glass panel with **4 mm thickness**.
* **Wooden Frame:** Custom wooden boards supporting the glass edges and housing the internal components.
* **Reflective Vinyl Layer:** Applied over the glass to hide internal wiring, boards, and the monitor bezel when the display is off.
* **Display:** Monitor mounted directly behind the mirror glass.

### Prototype & Interface Preview

* **Smart Mirror Prototype:**
  <img src="WhatsApp Image 2026-12-11 at 21.20.56.jpeg" alt="Smart Mirror physical prototype" width="600">

* **System / Interface Screenshot:**
  <img src="Captura de ecrã 2026-12-12 160333.png" alt="Smart Mirror interface or system screenshot" width="600">

---

## Contributing & Version Control Guidelines

To keep the repository clean, readable, and stable:
* The `main` branch holds the stable, working version of the project.
* Develop new features or bug fixes in separate branches and merge into `main` via **Pull Requests** after code review.
* Keep commits small, incremental, and focused strictly on project source code and documentation (avoid uploading compiled binaries or `.zip` archives).
