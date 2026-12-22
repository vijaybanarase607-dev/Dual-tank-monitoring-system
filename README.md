# 💧 Dual Water Tank Water Level Monitoring System

An Arduino Uno–based prototype that independently monitors the water level of two tanks using non-contact **HC-SR04** ultrasonic sensors, indicates each tank's status on its own **common-cathode RGB LED**, triggers a **buzzer alarm** on low or invalid readings, and logs live measurements over Serial.

> **B.Tech ECE Mini-Project (III Semester)** · TGPCET, Nagpur (RTMNU) · Session 2026-27  
> 📄 **Full Documentation**: [Project Synopsis (PDF)](assets/Dual_Water_Tank_Synopsis.pdf)

![Prototype Setup](assets/image-of-project.jpeg)

---

## ✨ Features

- **Independent Dual-Tank Monitoring**: Tracks Tank 1 and Tank 2 separately with dedicated sensors and status LEDs.
- **Non-Contact Ultrasonic Sensing**: Uses two HC-SR04 sensors mounted above each tank—no submerged probes or corrosion risk.
- **Cross-Talk Avoidance**: Inserts a `60 ms` delay between sequential sensor triggers to prevent acoustic interference.
- **Clear RGB LED Indication**: Shows each tank's water level band as **Green** (`HIGH`), **Blue** (`MEDIUM`), **Red** (`LOW`), or **Off** (`INVALID`).
- **Fail-Safe Audible Alarm**: Sounds the buzzer at `1500 Hz` whenever **either** tank is `LOW` or returns an `INVALID`/missing echo.
- **Serial Telemetry**: Prints real-time distances (in cm) and classified status for both tanks at `9600` baud.
- **Wokwi Simulation Ready**: Includes `diagram.json` and `wokwi-project.txt` for instant browser simulation before hardware assembly.

---

## 🏗️ System Architecture

The system follows a three-stage pipeline: **Input (Sensing)** → **Processing (Arduino Uno)** → **Output (Visual, Audible & Serial Indication)**.

```mermaid
flowchart LR
    T1[Tank 1] --> S1["HC-SR04 #1 (D2/D3)"]
    T2[Tank 2] --> S2["HC-SR04 #2 (D4/D5)"]
    S1 --> A[Arduino Uno]
    S2 --> A
    A -- D8-D10 --> L1["RGB LED 1 (220 Ω)"]
    A -- D11-D13 --> L2["RGB LED 2 (220 Ω)"]
    A -- A0 --> B[Buzzer]
    A -- USB --> SM["Serial Monitor (9600 baud)"]
```

### Monitoring Cycle Flow

```mermaid
flowchart TD
    A([Start loop]) --> B["Read Tank 1 (TRIG D2 / ECHO D3)"]
    B --> C["Delay 60 ms (avoid cross-talk)"]
    C --> D["Read Tank 2 (TRIG D4 / ECHO D5)"]
    D --> E{"Valid range? 2 ≤ d ≤ 400 cm"}
    E -->|No| F["LED OFF · INVALID · Alarm ON"]
    E -->|"d ≤ 5.0 cm"| G["LED Green · HIGH"]
    E -->|"5.0 < d ≤ 12.0 cm"| H["LED Blue · MEDIUM"]
    E -->|"d > 12.0 cm"| I["LED Red · LOW · Alarm ON"]
    F --> J["Print Serial Status & Update Buzzer (A0)"]
    G --> J
    H --> J
    I --> J
    J --> K["Delay 500 ms"]
    K --> B
```

---

## 🧰 Components

| Component | Qty | Specification / Purpose |
|---|---|---|
| **Arduino Uno R3** | 1 | ATmega328P microcontroller board |
| **HC-SR04 Ultrasonic Sensor** | 2 | Non-contact distance measurement (2–400 cm) |
| **Common-Cathode RGB LED** | 2 | Independent per-tank level indicator |
| **Resistors** | 6 | 220 Ω current-limiting resistors (one per RGB channel) |
| **Buzzer** | 1 | Audible alert driven via `tone()` on `A0` (5 V active buzzer noted in synopsis) |
| **Breadboard & Jumper Wires** | — | Prototyping connections and shared 5 V / GND rails |
| **5 V USB Power Supply** | 1 | Low-voltage power for the Arduino Uno |

---

## 🔌 Pin Connections

From [`diagram.json`](diagram.json) and [`sketch.ino`](sketch.ino):

| Component | Signal / Pin | Arduino Uno Pin | Notes |
|---|---|---|---|
| **Tank 1 HC-SR04** | `TRIG` | **D2** | Trigger output pulse (10 µs) |
| **Tank 1 HC-SR04** | `ECHO` | **D3** | Echo pulse input (`30 ms` timeout) |
| **Tank 2 HC-SR04** | `TRIG` | **D4** | Trigger output pulse (10 µs) |
| **Tank 2 HC-SR04** | `ECHO` | **D5** | Echo pulse input (`30 ms` timeout) |
| **Tank 1 RGB LED** | `R` / `G` / `B` | **D8 / D9 / D10** | Each via a 220 Ω resistor |
| **Tank 1 RGB LED** | `COM` | **GND** | Common cathode |
| **Tank 2 RGB LED** | `R` / `G` / `B` | **D11 / D12 / D13** | Each via a 220 Ω resistor |
| **Tank 2 RGB LED** | `COM` | **GND** | Common cathode |
| **Buzzer** | Positive (`2`) | **A0** | Used as digital/tone output |
| **Buzzer** | Negative (`1`) | **GND** | Common ground |
| **Sensors Power** | `VCC` / `GND` | **5V / GND** | Shared power and ground rails |

### Wokwi Circuit Diagram

![Wokwi Circuit Diagram](assets/design-with-ideal.png)

---

## ⚙️ How It Works

Each HC-SR04 sensor is mounted above the water surface facing downward, so a **smaller measured distance means a fuller tank**.

1. **Ultrasonic Trigger**: Pull `TRIG` low for `2 µs`, high for `10 µs`, then low.
2. **Echo Timing**: Measure the high pulse duration on `ECHO` using `pulseIn(echoPin[i], HIGH, 30000UL)`.
3. **Distance Calculation** ([`sketch.ino`](sketch.ino)):
   $$\text{Distance (cm)} = \frac{\text{Echo Duration } (\mu\text{s})}{58.0}$$
   *(This corresponds to $\frac{t \times 0.0343}{2}$ using the speed of sound in air at room temperature, ~343 m/s.)*
4. **Validation & Classification**:
   Valid readings satisfy $2\text{ cm} \le d \le 400\text{ cm}$. Default thresholds in `sketch.ino` are set for the small bottle-model tanks:

| Measured Distance (`d`) | Status | RGB LED | Buzzer |
|---|---|---|---|
| `d ≤ 5.0 cm` | `HIGH` (Full) | 🟢 **Green** | OFF (unless other tank alarms) |
| `5.0 cm < d ≤ 12.0 cm` | `MEDIUM` | 🔵 **Blue** | OFF (unless other tank alarms) |
| `d > 12.0 cm` | `LOW` | 🔴 **Red** | **ON** (`1500 Hz`) |
| No echo / `d < 2 cm` / `d > 400 cm` | `INVALID` | ⚫ **Off** | **ON** (`1500 Hz`) |

5. **Sample Serial Output** (`9600` baud, using default Wokwi distances `4 cm` and `9 cm`):
   ```text
   Tank 1: 4.0 cm HIGH | Tank 2: 9.0 cm MEDIUM
   ```

---

## 🚀 Setup & Running

### Option 1: Simulate in Wokwi
1. Open [Wokwi](https://wokwi.com/projects/new/arduino-uno) (or load this folder in the Wokwi VS Code/IDE extension).
2. Load [`sketch.ino`](sketch.ino) and [`diagram.json`](diagram.json).
3. Start the simulation and adjust the **Tank 1** (`tank1`) and **Tank 2** (`tank2`) HC-SR04 distance sliders to observe LED, buzzer, and Serial Monitor responses.

### Option 2: Upload to Physical Hardware
1. Clone the repository:
   ```bash
   git clone https://github.com/vijaybanarase607-dev/Dual-tank-monitoring-system.git
   cd Dual-tank-monitoring-system
   ```
2. Open [`sketch.ino`](sketch.ino) in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Adjust the level thresholds for your actual tank height:
   ```cpp
   const float fullLimit = 5.0, mediumLimit = 12.0;
   ```
4. Wire the circuit according to the [Pin Connections](#-pin-connections) table (verify common-cathode RGB pin order and ensure all grounds are tied together).
5. Select **Board: Arduino Uno**, pick the correct COM port, and click **Upload**.
6. Open the **Serial Monitor** at `9600` baud to view live readings.

---

## 📁 Repository Structure

```text
Dual-tank-monitoring-system/
├── README.md                         # Project documentation
├── sketch.ino                        # Arduino Uno dual-tank monitoring sketch
├── diagram.json                      # Wokwi circuit schematic & wiring
├── wokwi-project.txt                 # Wokwi project reference link
└── assets/
    ├── design-with-ideal.png         # Wokwi diagram editor screenshot
    ├── image-of-project.jpeg         # Physical prototype photograph
    └── Dual_Water_Tank_Synopsis.pdf  # Full 13-page mini-project synopsis
```

---

## 📝 Notes & Future Scope

- **Active vs. Passive Buzzer**: `sketch.ino` uses `tone(buzzer, 1500)` / `noTone(buzzer)` (best for passive buzzers and Wokwi simulation). If using a 5 V active buzzer on hardware as listed in the synopsis, `digitalWrite(buzzer, HIGH/LOW)` is also sufficient.
- **Calibration**: `fullLimit` (`5.0 cm`) and `mediumLimit` (`12.0 cm`) are sample values for the prototype bottles and should be recalibrated for real tanks.
- **Planned Enhancements**: LCD/OLED readout, percentage calculation, multi-sample median filtering for ripple noise, wireless/IoT alerts, data logging, and isolated automatic pump control.

---

## 👥 Project Team

- **Yashvant Ramesh Rathod** — [GitHub (`@yashvantr768-coder`)](https://github.com/yashvantr768-coder)
- **Vijay Bandu Banarase**
- **Tejas Rajesh Bargat**
- **Pratik Devrao Mahajan** — [GitHub (`@mahajanpratik2007-del`)](https://github.com/mahajanpratik2007-del)
- **Sahebrao Datta Salgar**

**Guide**: Prof. Mayuri Harde  
**Head of Department (ECE)**: Prof. Chetan Jambulkar  
**Institution**: Tulsiramji Gaikwad-Patil College of Engineering & Technology (TGPCET), Nagpur  
**Affiliated to**: Rashtrasant Tukadoji Maharaj Nagpur University (RTMNU) · Session 2026-27
