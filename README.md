# 🎮 Simon Says — Arduino Edition

> A recreation of the classic Simon memory game, built from scratch on the Arduino Uno with a 1602 LCD, persistent high score, progressive difficulty, and a full buzzer audio experience.

![Platform](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino)
![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![Status](https://img.shields.io/badge/status-complete-success)

---

## 📺 Demo

[![Watch the demo](https://img.shields.io/badge/▶_Watch_Demo-red?style=for-the-badge&logo=youtube)](https://youtu.be/HuJ8rlX6Xxs)

---

## ✨ Features

- 🎵 **Buzzer audio** — unique tone per direction (A minor: E5/A4/E4/C5), startup jingle, ascending win melody, and a descending "game over" sweep
- 📺 **1602 LCD (I2C)** — live round counter, score, high score, and game state
- 💾 **Persistent high score** in EEPROM — survives power cycles, written only on a new record
- ⚡ **Progressive speed** — the sequence speeds up every round (down to a 150 ms floor)
- 🏆 **Win condition** at round 15 with a celebratory melody
- 🎛️ **Debounced 4-button input** with edge detection

---

## 🛠️ Hardware Required

| Component             | Quantity | Notes                                    |
| --------------------- | -------- | ---------------------------------------- |
| Arduino Uno R3        | 1        | Or compatible clone                      |
| 1602 LCD with I2C     | 1        | HW-61 backpack, address `0x27`           |
| Passive buzzer        | 1        | Active buzzer won't play melodies        |
| Push buttons          | 4        | One per direction                        |
| LEDs                  | 4        | Red, yellow, green, white                |
| Breadboard            | 1        | Half-size or larger                      |
| Jumper wires          | ~20      | Male-to-male                             |

---

## 🔌 Wiring

| Pin       | Connection         |
| --------- | ------------------ |
| A4 (SDA)  | LCD SDA            |
| A5 (SCL)  | LCD SCL            |
| D2–D5     | Buttons (1–4)      |
| D8–D11    | LEDs (1–4)         |
| D12       | Buzzer             |
| 5V / GND  | Power rails        |

---

## 📦 Installation

1. Clone the repo:
```bash
git clone https://github.com/Marto742/simon-says-arduino.git
```
2. Open `simon_says.ino` in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Install via **Library Manager**: `LiquidCrystal I2C` by Frank de Brabander.
4. Select **Board: Arduino Uno** and the correct **Port**.
5. Click **Upload**.

---

## 🎯 How to Play

1. Power on — a startup jingle plays and the LCD shows the high score.
2. Press any button to start.
3. Watch the sequence; each round adds one new step.
4. Repeat it by pressing the buttons in the same order.
5. The speed ramps up every round — reach round 15 to win.
6. New high scores are saved automatically.

---

## 🧠 Technical Highlights

- **EEPROM-backed high score** — written only on a new best, minimizing wear on the ~100,000 write-cycle limit.
- **State machine** — clean IDLE → SHOW → INPUT → GAME_OVER flow.
- **Edge-detected button input** — tracks last state per button so each press registers once.
- **Musical audio design** — directions map to an A minor chord, so even failure feedback feels intentional.

---

## 🗺️ Roadmap

- [ ] Custom LCD characters (CGRAM icons)
- [ ] `millis()`-based non-blocking timing
- [ ] Difficulty settings (easy / normal / hard)
- [ ] Lifetime stats (games played, longest streak)

---

## 📚 What I Learned

The capstone of my LCD learning track:

- I2C communication and library integration
- EEPROM read/write and wear considerations
- State machine design for game logic
- Audio synthesis with `tone()` and frequency-to-note mapping
- Button debouncing with edge detection

---

## 👤 Author

**Martin** — Plovdiv, Bulgaria
🔗 [GitHub](https://github.com/Marto742)

---

⭐ If you found this useful, consider starring the repo!