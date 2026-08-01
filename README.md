# ⏰ StepForce Alarm Clock

> **An IoT-powered alarm clock that forces you to wake up by playing a reaction game — no more snoozing!**

[![Demo Video](https://img.shields.io/badge/🎥_Demo-Watch_on_YouTube-red?style=for-the-badge&logo=youtube)](https://youtu.be/2bU5vq-iXmU?si=O9KtWNYG1P1IdhdN&t=319)
[![Platform](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif)](https://www.espressif.com/)
[![IDE](https://img.shields.io/badge/IDE-Arduino-teal?style=for-the-badge&logo=arduino)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)

---

## 🧠 The Problem

Traditional alarm clocks are **too easy to ignore**. You hit snooze, roll over, and fall back asleep. Studies from *Neuropsychology Review (2011)* show that **physical movement immediately after waking significantly boosts alertness** by increasing blood flow and triggering neurotransmitter activity (dopamine & norepinephrine).

**StepForce solves this** by turning your alarm into an interactive challenge you *must* physically engage with to turn off.

---

## 💡 How It Works

StepForce is a **reaction-based game alarm system**. When the alarm goes off, you don't just press a button — you play a game:

```
🔔 Alarm Rings → 🟢 Green LED Lights Up → 👋 Press the Force Sensor Within 1 Second → ✅ Win Round
```

### Game Rules
| Rule | Detail |
|------|--------|
| **Total Rounds** | 10 |
| **Wins Needed** | 5 out of 10 to turn off alarm |
| **Reaction Window** | 1 second per round |
| **Random Delay** | 2–6 seconds between rounds (unpredictable!) |
| **Cheat Detection** | Holding the sensor = **1-minute penalty** |
| **Lose All Rounds** | Alarm stays ON, 10-sec penalty, then retry |

### 🎮 Game Flow

```
                    ┌─────────────────┐
                    │  Alarm Triggers  │
                    └────────┬────────┘
                             │
                    ┌────────▼────────┐
                    │  Start Game      │
                    │  (Buzzer Beeps)  │
                    └────────┬────────┘
                             │
              ┌──────────────▼──────────────┐
              │  Random Delay (2-6 seconds)  │
              └──────────────┬──────────────┘
                             │
                    ┌────────▼────────┐
                    │  🟢 Green LED ON │
                    │  "PRESS NOW!"    │
                    └────────┬────────┘
                             │
                   ┌─────────▼─────────┐
                   │  User Presses FSR? │
                   └──┬─────────────┬──┘
                      │             │
               ✅ YES (< 1s)    ❌ NO
                      │             │
               ┌──────▼──────┐  ┌──▼──────────┐
               │  Win Round   │  │  Lose Round  │
               │  🌈 RGB LED  │  │  🔴 Red LED  │
               └──────┬──────┘  └──┬──────────┘
                      │             │
                      └──────┬──────┘
                             │
                    ┌────────▼────────┐
                    │ Cheat Check:     │
                    │ Still pressing?  │
                    └──┬──────────┬───┘
                       │          │
                    NO │      YES │
                       │   ┌─────▼──────────┐
                       │   │ 🚨 PENALTY!     │
                       │   │ 1-min cooldown   │
                       │   └────────────────┘
                       │
              ┌────────▼────────┐
              │  5+ Wins?        │
              └──┬───────────┬──┘
                 │           │
              YES │        NO │
        ┌────────▼──────┐  ┌─▼──────────────┐
        │ 🏆 ALARM OFF!  │  │ Continue or     │
        │ 🌈 RGB Glow    │  │ retry after     │
        │ Win Sound 🎵   │  │ penalty         │
        └───────────────┘  └────────────────┘
```

---

## 🔧 Hardware Components

| Component | Purpose | GPIO Pin |
|-----------|---------|----------|
| **ESP32 Dev Board** | Microcontroller / brain | — |
| **Force-Sensitive Resistor (FSR)** | Detects user press | GPIO33 |
| **Relay Module** | Controls external alarm | GPIO5 |
| **Buzzer** | Audio feedback (start, win, lose, cheat) | GPIO12 |
| **Green LED** | Signals "Press Now!" | GPIO2 |
| **Red LED** | Signals failure / cheating | GPIO13 |
| **RGB LED** | Signals victory | GPIO15 |
| **Breadboard + Jumper Wires** | Circuit connections | — |
| **Analog Alarm Clock** | The actual alarm being controlled | — |

---

## 📸 Project Photos

<p align="center">
  <img src="hardware_setup.jpg" alt="StepForce Hardware Setup" width="500"/>
  <br>
  <em>The StepForce circuit — ESP32, FSR sensors, relay, buzzer, and LEDs on a breadboard</em>
</p>

---

## 🚀 Getting Started

### Prerequisites
- [Arduino IDE](https://www.arduino.cc/en/software) (with ESP32 board support)
- ESP32 board package installed via Board Manager

### Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/ChiragSimepurushkar/StepForce-Alarm-Clock.git
   cd StepForce-Alarm-Clock
   ```

2. **Open in Arduino IDE**
   - Open `code.cpp` in Arduino IDE
   - Select **Board**: `ESP32 Dev Module`
   - Select the correct **COM Port**

3. **Wire up the circuit** as per the pin configuration table above

4. **Upload & Run**
   - Click **Upload** in Arduino IDE
   - Open **Serial Monitor** (9600 baud) to see game logs

### Configuration

Tweak these values in `code.cpp` to adjust difficulty:

```cpp
#define FORCE_THRESHOLD 100   // Sensitivity (lower = easier)
#define GAME_ATTEMPTS   10    // Total rounds
#define WIN_THRESHOLD   5     // Wins needed to stop alarm
#define PENALTY_TIME    60000 // Cheat penalty in ms (60s)
```

---

## 🎥 Demo Video

This project was showcased at **Technix 2025** — the Computer Science Department's Project Exhibition — and was covered by a news reporter!

📺 **[Watch the demo on YouTube →](https://youtu.be/2bU5vq-iXmU?si=O9KtWNYG1P1IdhdN&t=319)**

---

## 🔊 Audio Feedback System

The buzzer plays distinct sound patterns for each game state:

| State | Sound Pattern |
|-------|--------------|
| 🎮 **Game Start** | 5 short beeps (1 kHz) |
| 🏆 **Win** | Triple beeps × 6 sets (1.5 kHz) |
| 💀 **Lose** | Paired low beeps × 10 (500 Hz) |
| 🚨 **Cheat Detected** | Alternating tones × 10 (800/1200 Hz) |

---

## 📚 The Science Behind It

This project is grounded in **sleep science research**:

- **Sleep Inertia**: The groggy feeling upon waking is caused by residual adenosine and reduced cortical activity. Physical movement accelerates its dissipation.
- **Neurotransmitter Activation**: Standing up and engaging in a task triggers **dopamine** and **norepinephrine** release, boosting alertness.
- **Cognitive Engagement**: The reaction game requires **quick decision-making**, pulling the prefrontal cortex out of sleep mode.

> *"Physical activity immediately after waking up helps overcome sleep inertia faster."*
> — Neuropsychology Review, 2011

---

## 🛠️ Tech Stack

- **Microcontroller**: ESP32
- **Language**: C++ (Arduino Framework)
- **IDE**: Arduino IDE
- **Sensors**: Force-Sensitive Resistor (FSR)
- **Actuators**: Relay Module, Buzzer, LEDs

---

## 🤝 Contributing

Contributions, issues, and feature requests are welcome! Feel free to open an issue or submit a PR.

Some ideas for future features:
- 📱 Bluetooth app control for setting alarms
- 📈 Adjustable difficulty levels
- 🌐 Wi-Fi sync for time & alarm scheduling
- 📊 Sleep analytics dashboard

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

---

## 👤 Author

**Chirag Simepurushkar**

- GitHub: [@ChiragSimepurushkar](https://github.com/ChiragSimepurushkar)

---

<p align="center">
  <strong>⭐ If you found this project interesting, give it a star!</strong>
  <br><br>
  <em>Built with 💪 frustration at traditional alarm clocks and ❤️ for IoT</em>
</p>
