# ⚡ ESP32 Dual Core — 10 Sensors + OLED Parallel Processing

![ESP32](https://img.shields.io/badge/ESP32-Dual%20Core-blue)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-Tasks-green)
![Wokwi](https://img.shields.io/badge/Wokwi-Simulation-purple)
![Arduino](https://img.shields.io/badge/Arduino-IDE-orange)

**Use both cores of the ESP32 at the same time.** Core 0 reads 10 sensors continuously, Core 1 updates the OLED display — in parallel, without blocking each other. A mutex protects the shared sensor data between cores.

> 🔍 Keywords: esp32 dual core, esp32 freertos, esp32 multitasking, esp32 oled, esp32 sensors, wokwi esp32, arduino esp32 project, iot sensor monitoring

## ✨ How it works

- 🧠 **Core 0 — Sensor Task:** reads all sensors 10 times per second
- 🖥️ **Core 1 — Display Task:** updates OLED + Serial Monitor
- 🔒 **Mutex semaphore:** safe data sharing between cores
- 📟 **OLED 128×64 (SSD1306)** over I2C

## 📡 Sensors

| Sensor | Pin | Measures |
|---|---|---|
| DHT22 | GPIO 4 | Temperature + Humidity |
| Gas sensor | GPIO 34 | Gas (analog) |
| LDR | GPIO 35 | Light |
| Potentiometer ×5 | GPIO 32, 33, 25, 26, 27 | Pressure, Flow, Level, Vibration, Current (simulated) |
| HC-SR04 | Trig 5, Echo 18 | Distance |
| PIR | GPIO 19 | Motion |

## 🚀 How to run

**Wokwi:** create an ESP32 project, paste `esp32_dual_core.ino`, use `diagram.json` for wiring, add libraries Adafruit GFX, Adafruit SSD1306, DHT.

**Real hardware:** open in Arduino IDE, select your ESP32 board, install the same libraries, upload.

## 🏷️ Topics

`esp32` `dual-core` `freertos` `oled` `sensors` `wokwi` `arduino` `iot` `dht22` `embedded`

## 📜 License

Free to use and share.
