# SUBH - Surveyor Robot

An indoor surveying robot using Decawave DWM1000 UWB (Ultra-Wideband) modules for precise centimetre-level positioning and mecanum wheels for omnidirectional movement.

The idea was to use ultra-wideband beacons for indoor localization — like GPS but indoors. The robot navigates autonomously, surveys a room, and maps it out.

**Built:** 2017–2018

---

## 🔧 Hardware

| Component | Description |
|---|---|
| **NodeMCU (ESP8266)** | Main microcontroller / Wi-Fi module running the robot firmware |
| **Decawave DWM1000** (×4 anchors + 1 tag) | UWB ranging modules for indoor positioning. 4 anchors are fixed at known positions; 1 tag is mounted on the robot |
| **MPU-6050** | 6-axis IMU (gyroscope + accelerometer) for orientation and motion sensing |
| **Mecanum wheel chassis** | 4-wheel omnidirectional drive; allows movement in any direction without rotating the chassis |
| **Bluetooth module** | Enables manual control via the Android joystick app |

---

## 💾 Software Stack

| Tool | Purpose |
|---|---|
| **Arduino IDE** | Compiling and flashing Arduino/NodeMCU firmware |
| **NodeMCU firmware** (`nodemcuFor512.bin`) | Lua runtime flashed onto the ESP8266 |
| **ESPlorer** | IDE for writing/uploading Lua scripts to NodeMCU over serial |
| **MIT App Inventor** (`BluetoothJoystick.aia`) | Android app for manual Bluetooth joystick control |
| **SketchUp** (`SUBHRobot.skp`, `Controllers.skp`) | 3D models of the robot chassis and controller mounts |
| **Arduino DW1000 library** (`arduino-dw1000-master/`) | Open-source Arduino driver for the DWM1000 UWB module |

---

## 📂 Folder Map

```
subh-surveyor-robot/
│
├── DWM1000/                    UWB module resources
│   ├── Application Notes/      Decawave technical app-notes (PDFs): ranging, power, NLOS, etc.
│   ├── DWM1000-Datasheet-V1.6.pdf
│   ├── dw1000_user_manual_2.13.pdf
│   └── decawave_software_package_0.exe
│
├── arduino-dw1000-master/      Arduino library for DWM1000 (SPI driver + examples)
│   ├── src/                    Library source files
│   ├── examples/               Example sketches (ranging, TWR, TDoA)
│   └── extras/                 Additional docs and utilities
│
├── MPUCode/
│   └── Code.ino                Arduino sketch for MPU-6050 IMU (gyro + accel readings)
│
├── Movement/
│   └── move/
│       └── move.ino            Mecanum wheel motor control sketch (4-wheel omnidirectional drive)
│
├── sketch_mar31a/
│   └── sketch_mar31a.ino       Main Arduino sketch integrating UWB ranging + movement
│
├── ESPlorer/                   ESPlorer IDE for NodeMCU Lua scripting
│   ├── ESPlorer.jar
│   ├── ESPlorer.bat
│   ├── _lua/                   Lua scripts for NodeMCU
│   └── _micropython/           MicroPython scripts (alternative firmware)
│
├── SUBHRobot.skp / .skb        SketchUp 3D model of the robot chassis
├── Controllers.skp / .skb      SketchUp 3D model of controller mounts
├── Untitled.skp                Extra SketchUp model
│
├── BluetoothJoystick.aia       MIT App Inventor source for the Android BT joystick app
├── nodemcuFor512.bin           NodeMCU firmware binary (for 512KB flash ESP8266)
│
├── BASIC-SURVEYING-THEORY-AND-PRACTICE.pdf   Reference textbook on surveying
├── Kinematic Model of a Four Mecanum Wheeled Mobile Robot.pdf
├── thaker2016.pdf              Research paper on UWB indoor positioning
│
├── Surveyor Robot Parts List (With Prices).gsheet
├── EKT List.gsheet / EKT Plan B.gsheet       Component planning sheets
├── Items List.gsheet
├── Project timeline.gsheet / Project timeline - Project Timeline.pdf
│
├── Capture1-3.PNG / Picture1-2.png / WiFiBeacons.png / Screenshot_*.png
│   (Photos and diagrams of the build and UWB/Wi-Fi beacon layout)
│
└── VIMERT1.2_22-5-2018.exe     External tool (VIMERT surveying software)
```

---

## 📡 How UWB Indoor Positioning Works

The robot uses **Time-of-Flight (ToF) ranging** with Decawave DWM1000 UWB modules and **trilateration** to determine its position inside a room.

### Setup
- **4 anchors** are placed at known, fixed positions in the room (e.g. four corners).
- **1 tag** is mounted on the robot and moves with it.

### Ranging — Two-Way Ranging (TWR)
Each anchor exchanges precisely timestamped UWB radio pulses with the tag. Because UWB pulses are extremely short (sub-nanosecond), the round-trip time-of-flight can be measured very accurately, giving a **distance** between each anchor and the tag (typically ±10 cm accuracy indoors).

### Trilateration
With distances `d1, d2, d3` to at least 3 anchors at known coordinates `(x1,y1), (x2,y2), (x3,y3)`, the tag's position `(x, y)` is the intersection of three circles:

```
(x - x1)² + (y - y1)² = d1²
(x - x2)² + (y - y2)² = d2²
(x - x3)² + (y - y3)² = d3²
```

A **4th anchor** over-determines the system, improving accuracy, enabling 3D height estimation, and allowing outlier/error rejection.

### Why UWB over Wi-Fi or BLE?
| Technology | Typical Accuracy |
|---|---|
| Wi-Fi RSSI | 1–3 m |
| Bluetooth BLE | 0.5–2 m |
| **UWB (DWM1000)** | **~10 cm** |

UWB works at nanosecond timing resolution and is robust to multipath interference from walls and furniture.

### Data Flow
```
Anchors (×4, fixed positions)
   │  Two-Way Ranging (UWB radio pulses)
   ▼
Tag on robot  →  measured distances [d1, d2, d3, d4]
   │
   ▼
NodeMCU  →  trilateration algorithm  →  (x, y) position
   │
   ▼
Motor control  →  mecanum wheels  →  autonomous navigation
```

---

## 📸 Screenshots

| Robot chassis | UWB / Wi-Fi beacon layout |
|---|---|
| ![Chassis](Capture1.PNG) | ![Beacons](WiFiBeacons.png) |

---

## References

- Decawave DWM1000 Datasheet & User Manual (`DWM1000/`)
- [arduino-dw1000 library](https://github.com/thotro/arduino-dw1000)
- *Kinematic Model of a Four Mecanum Wheeled Mobile Robot* (PDF included)
- Thaker et al. 2016 — UWB indoor positioning paper (`thaker2016.pdf`)
- *Basic Surveying Theory and Practice* (PDF included)
