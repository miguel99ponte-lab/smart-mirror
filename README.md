# 🪞 IoT Smart Mirror Prototype

An IoT **Smart Mirror prototype** designed to monitor the home environment and display key real-time daily information—such as the current time, local weather, and temperature (configured for **Coimbra, Portugal**)—alongside indoor sensor telemetry and automated presence-based display control.

---

## 📋 Table of Contents
- [Overview & Architecture](#-overview--architecture)
- [Hardware & Components](#-hardware--components)
- [Raspberry Pi 3 Model B+ (Central Hub)](#-raspberry-pi-3-model-b-central-hub)
- [ESP32 Nodes (Sensors & Camera)](#-esp32-nodes-sensors--camera)
- [Physical Build & Mirror Frame](#-physical-build--mirror-frame)
- [Configuration & Startup Notes](#-configuration--startup-notes)

---

## 🏗️ Overview & Architecture

The system follows a distributed multi-node architecture:
1. **ESP32 Sensor Nodes (3 Enclosures):** Three separate sensor boxes are deployed to monitor different rooms in the house. Each enclosure is equipped with an **MQ-2 gas sensor**, a **DHT11 temperature and humidity sensor**, and a **passive buzzer** (for local audible alerts), collecting indoor environmental data and publishing it over Wi-Fi using **MQTT**.
2. **ESP32-CAM:** Streams live video over **HTTP** to the central unit for presence detection.
3. **Raspberry Pi 3 Model B+:** Acts as the central server, hosting the **Mosquitto MQTT broker**, running **MagicMirror²** for the UI, and processing the camera stream in **Python** for face detection and power management.

---

## 🧩 Hardware & Components

| Component / Subsystem | Role in the Project | Key Details & Configuration |
| :--- | :--- | :--- |
| **Raspberry Pi 3 Model B+** | Central hub, UI & automation | Runs **MagicMirror²**, **Mosquitto** (MQTT broker), **Python** face detection & HDMI power control (turns off after **1 min** without face detection), physical power button support, and delayed autostart refresh (`F5`). |
| **ESP32 Sensor Enclosures (×3)** | Multi-room environmental monitoring | Each of the 3 boxes includes an **MQ-2** gas sensor, a **DHT11** temperature & humidity sensor, and a **passive buzzer**. Publishes data over MQTT with room-specific topics/IDs (e.g., `"esp/sala"`, `"ESP-SALA"`). |
| **ESP32-CAM** | Presence video feed | Streams live video over **HTTP** to the Raspberry Pi for Python face detection. |
| **Mirror & Frame Assembly** | Physical enclosure & display | **40 cm × 70 cm** glass (**4 mm** thick), wooden boards for the frame and glass support, mirror vinyl layer to hide internal parts, and a monitor behind the surface as the display. |

---

## 🖥️ Raspberry Pi 3 Model B+ (Central Hub)

The Raspberry Pi 3B+ manages the user interface, network messaging, and hardware automation:

* **MagicMirror² Interface:** Renders the visual dashboard on the mirror, displaying real-time clock data, local weather/temperature for Coimbra, and live indoor telemetry received from the sensor nodes.
* **Mosquitto (MQTT Broker):** Runs locally to handle messaging and data routing between the ESP32 sensor nodes and the MagicMirror² display modules.
* **Python Face Detection & HDMI Power Saving:** Executes a custom Python module that reads the camera feed to detect user presence. If no face is detected for **1 minute**, the script automatically turns off the HDMI output to save power, waking the screen back up as soon as presence is detected.
* **Physical Power Button:** Integrated GPIO code to support a hardware power button for safe system startup and shutdown.
* **Startup Boot Fix (Auto-Refresh):** During development, we encountered a race condition at boot where Chromium loaded faster than the local MagicMirror² server, resulting in a blank or error screen. To solve this, we configured the autostart script to trigger a delayed automatic refresh (`F5`) shortly after boot, ensuring the interface loads cleanly once the server is ready.

---

## 📡 ESP32 Nodes (Sensors & Camera)

Distributed ESP32 microcontrollers handle remote data acquisition and video streaming:

* **Firmware & Libraries:** Configured with the necessary board directives and sensor libraries to initialize and read the environmental sensors (**MQ-2** and **DHT11**), trigger the **passive buzzer**, and operate the camera hardware reliably.
* **HTTP Camera Streaming:** The ESP32-CAM hosts a local HTTP video stream, allowing the Raspberry Pi to capture frames over the network for real-time face detection.
* **MQTT Telemetry:** The 3 sensor boxes connect to the Raspberry Pi's Mosquitto broker to transmit real-time room readings (gas levels, temperature, and humidity) for display on the mirror.
* **Multi-Room Identification:** To distinguish between the 3 sensor enclosures placed in different rooms of the house, the firmware uses configurable MQTT topics and device identifiers. By simply editing two lines in the code—such as setting the topic to `"esp/sala"` and the client ID to `"ESP-SALA"`—each sensor box can be easily assigned to and identified by its specific room.

---

## 🛠️ Physical Build & Mirror Frame

The physical enclosure was custom-built to blend electronics seamlessly behind a functional mirror:

* **Mirror Glass:** A **40 cm × 70 cm** glass panel with **4 mm thickness**.
* **Wooden Frame:** Constructed using wooden boards to securely hold the glass in place and form the structural outer frame.
* **Reflective Vinyl Layer:** Applied a mirror vinyl film to conceal the internal wiring, microcontroller boards, and monitor hardware behind the glass when the screen is off.
* **Integrated Display:** Mounted a monitor directly behind the mirror surface to project the high-contrast MagicMirror² interface through the glass.

---

## ⚙️ Configuration & Startup Notes

* **Adding or Renaming a Sensor Room:** Update the MQTT topic and client identifier in the corresponding ESP32 sketch before flashing (for example, `"esp/sala"` and `"ESP-SALA"`), then make sure MagicMirror² subscribes to that topic so readings appear under the right room.
* **Boot Timing (`F5` Auto-Refresh):** Because Chromium can load before the local MagicMirror² server finishes starting, the autostart setup includes a delayed refresh (`F5`) after boot so the dashboard loads properly once the server is up.
* **HDMI Power Saving:** The Python face-detection script monitors the camera stream and turns off the HDMI output after **1 minute** without detecting a face, turning it back on when presence returns.
* **Local Weather & Time:** Configured to display current time and local weather/temperature for **Coimbra, Portugal**.
