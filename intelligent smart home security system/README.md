# 🛡️ SentinelX – Intelligent Smart Home Security System using ESP32

> An intelligent multi-sensor home security and monitoring system built using ESP32, Bluetooth, and multiple environmental sensors for real-time threat detection and user monitoring.

---

## 📌 Overview

SentinelX is an ESP32-based smart home security system designed to monitor different environmental conditions and security threats in real time.

The system integrates multiple sensors to detect events such as:

- 🔥 Fire
- 🚪 Door Opening
- 🪟 Window Opening
- 🚶 Obstacle Detection
- 🔊 Loud Sound Detection
- ⚽ Tilt Detection
- 🌡️ Temperature & Humidity Monitoring

All information can be accessed wirelessly using Bluetooth through an Android phone.

---

# ✨ Features

- 📱 Bluetooth Monitoring
- 🔥 Fire Detection
- 🚪 Door Security
- 🪟 Window Monitoring
- 📡 IR Obstacle Detection
- 🔊 Sound Detection
- ⚽ Ball Tilt Detection
- ☿ Mercury Tilt Detection
- 🌡️ Temperature & Humidity Monitoring
- 🔴 RGB Status Indicator
- 🔔 Buzzer Alarm
- 📜 Event History
- 📊 Live System Status
- 🎨 User-Friendly Bluetooth Interface

---

# 🛠 Hardware Used

| Component | Quantity |
|-----------|---------:|
| ESP32 Dev Board | 1 |
| DHT11 Sensor | 1 |
| Reed Switch Module | 1 |
| Mini Reed Switch | 1 |
| Flame Sensor | 1 |
| IR Obstacle Sensor | 1 |
| Sound Sensor | 1 |
| Ball Tilt Sensor | 1 |
| Mercury Tilt Sensor | 1 |
| RGB LED Module | 1 |
| Active Buzzer | 1 |
| Laser Module | 1 |
| Jumper Wires | As Required |
| Breadboard | 1 |

---

# 🔌 GPIO Connections

| Module | GPIO |
|---------|------|
| DHT11 | GPIO 15 |
| Mini Reed Switch | GPIO 13 |
| IR Obstacle Sensor | GPIO 14 |
| RGB Red | GPIO 18 |
| RGB Green | GPIO 19 |
| RGB Blue | GPIO 23 |
| Buzzer | GPIO 25 |
| Laser | GPIO 26 |
| Sound Sensor | GPIO 27 |
| Flame Sensor | GPIO 32 |
| Mercury Tilt | GPIO 33 |
| Ball Tilt | GPIO 34 |
| Reed Switch | GPIO 35 |

---

# 📱 Bluetooth Commands

| Command | Function |
|----------|----------|
| HELP | Show available commands |
| MENU | Display menu |
| STATUS | Complete system status |
| SYSTEM | System information |
| HISTORY | Event history |
| TEMP | Temperature & Humidity |
| DOOR | Door Sensor |
| WINDOW | Window Sensor |
| FIRE | Flame Sensor |
| IR | Obstacle Sensor |
| SOUND | Sound Sensor |
| BALL | Ball Tilt Sensor |
| MERCURY | Mercury Tilt Sensor |
| LASER | Laser Status |
| RGB RED | Red LED |
| RGB GREEN | Green LED |
| RGB BLUE | Blue LED |
| RGB WHITE | White LED |
| RGB OFF | Turn RGB Off |
| BUZZER ON | Activate Alarm |
| BUZZER OFF | Deactivate Alarm |

---

# 🚨 Working Principle

SentinelX continuously monitors all connected sensors.

Whenever a security event occurs:

- Fire is detected
- Door is opened
- Window is opened
- An obstacle is detected

The system automatically:

- Activates the buzzer
- Changes RGB LED status
- Stores the event
- Displays the event over Bluetooth

Users can also manually request sensor information through Bluetooth commands.

---

# 📷 Project Preview

> Add images of your hardware setup here.

```
images/
├── setup.jpg
├── wiring.jpg
├── bluetooth.jpg
└── dashboard.jpg
```

---

# 🚀 Future Improvements

- GSM SMS Alerts
- Mobile Application
- Wi-Fi Dashboard
- Cloud Data Logging
- ESP32 Camera Integration
- Voice Assistant Support
- AI-Based Risk Prediction
- MQTT Support
- Home Automation Integration

---

# 🧠 Technologies Used

- Embedded C++
- Arduino IDE
- ESP32
- Bluetooth Serial
- DHT Library
- Sensor Fusion
- Embedded Systems

---

# 📂 Project Structure

```
SentinelX/

│── SentinelX.ino
│── README.md
│── images/
│── circuit/
│── documentation/
│── LICENSE
```

---

# 🎯 Applications

- Smart Homes
- Hostels
- Apartments
- Laboratories
- Offices
- Warehouses
- Small Businesses

---

# 👨‍💻 Author

**Raghav Thakur**

Electronics and Communication Engineering (ECE)

GitHub: https://github.com/0raghavthakur0

LinkedIn: https://linkedin.com/in/raghav-thakur-24666639a

---

# ⭐ If you found this project helpful, consider giving it a Star!
