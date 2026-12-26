# 🚀 Astrobond 2026 (V 3.70)

**30-in-1 Retro Handheld Console** (25 single-player games + 5 wireless ESP-NOW multiplayer games) designed for the **T-Display ESP32 1,14 inches** board (135×240 px TFT screen).

![License: GPL v3](https://shields.io)
![Platform: ESP32](https://shields.io)

---

## 🎮 Included Games (30 Titles)

### 🟢 Easy Mode (10 Games)
* **BREAKOUT** — Classic brick-breaker
* **CENTIPEDE** — Arcade shooter against the centipede
* **DARTS** — Darts target game
* **DOODLE** — Endless platform jumper
* **FLAPPY** — Obstacle flying game
* **PINBALL** — Retro arcade pinball
* **PONG** — Classic table tennis
* **SNAKE** — Classic snake game
* **S.SPRINT** — Top-down arcade racing
* **TETRIS** — Falling blocks puzzle

### 🔴 Hard Mode (15 Games)
* **1943** — Vertical aerial shoot 'em up
* **ARKANOID** — Advanced brick-breaker with power-ups
* **ASTEROIDS** — Space asteroid shooter
* **BATTLEZNE** — 3D wireframe tank combat
* **D.KONG** — Barrel-dodging platformer
* **FROGGER** — Road and river crossing
* **GALAXIAN** — Space formation shoot 'em up
* **L.LANDER** — Precision lunar landing
* **MISSILE C** — Anti-missile city defense
* **PAC-MAN** — Maze chase and ghosts
* **QIX** — Geometric area capture
* **S.INVADER** — Alien invasion shooter
* **STUNT 3D** — 3D stunt racing
* **TEMPEST** — Tube shooter
* **ZEROVECTR** — Vector space combat

### 🟠 2-Player Wireless Mode via ESP-NOW (5 Games)
*(Direct peer-to-peer Wi-Fi ESP-NOW connection between two consoles, no router required)*
* **PONG DUEL**
* **ARKANOID VS**
* **SNAKE TRON**
* **TETRIS VS**
* **S.SPRINT 2J**

---

## ✨ System Features

* **Per-Game Arcade Top 10**: Persistent Non-Volatile Storage (NVS) high scores with 3-letter arcade initial entry and fireworks celebration on new #1 records.
* **Battery Management**: Real-time voltage readout, charging icon animation, low-battery alert, and automatic Deep Sleep shutdown when battery is critically low.
* **Power Saving**: Automatic backlight dimming after 10 seconds of inactivity in menus.
* **Persistent Mute Mode**: Quick audio toggle saved across reboots.

* ### 🔧 Hidden Service Menu (Battery Calibration & Custom Name)
A hidden service menu is built into the main category screen (`MENU_CATEGORIE`) to calibrate the battery voltage reading and personalize the console's display name:

1. **Access**: On the main category selection screen, press and hold **`[D]` for 4 seconds** (with `[G]` released).
2. **Secret Code**: Within 6 seconds, enter the sequence **`[G]` → `[D]` → `[G]` → `[G]`** (`Left, Right, Left, Left`).
3. **Select Option**: Use **`[G]`** to switch between options and **`[D]`** to confirm:
   * **`CALIB. BATTERIE`**: Unplug the USB cable so the console runs solely on a fully charged LiPo battery (target: **4.150V**). The console automatically computes and saves the new calibration factor to NVS.
   * **`PRENOM CONSOLE`**: Set a custom display name (up to 10 characters) shown on the main menu:
     * **`[G]`** (short press or hold): Cycle through characters (automatic title-case capitalization).
     * **`[D]`** (short press): Move to the next character slot.
     * **`[D]`** (long press > 0.7s): Save the custom name to NVS.
     * **`[G + D]`**: Reset back to the default name (`Astrobond`).

---

## 🛠️ Hardware & Pinout

* **Board**: T-Display ESP32 (CH9102) — ST7789V 135×240 px TFT display
* **Audio**: Passive buzzer (required for PWM tones and melodies)

| Component | Pin (GPIO) | Notes |
| **Passive Buzzer** | `GPIO 32` | Driven via ESP32 Core 3.x LEDC API |

---

## ⚙️ Installation & Build (Arduino IDE)

1. **ESP32 Board Package**: Install **esp32 by Espressif Systems** (version **3.x** required for `ledcAttach` / `ledcWriteTone`).
2. **Graphics Library**: Install **TFT_eSPI** (by Bodmer) via the Arduino Library Manager.
3. **Display Setup**:
   * Open your `Arduino/libraries/TFT_eSPI/` folder.
   * Edit `User_Setup_Select.h`.
   * Comment out `#include <User_Setup.h>` and uncomment:
     ```cpp
     #include <User_Setups/Setup25_TTGO_T_Display.h>
     ```
4. **Upload**:
   * Open `TTGO-T-Display-X30-game-console.ino` in Arduino IDE.
   * Select **ESP32 Dev Module** as your board.
   * Compile and upload.

---

## 🕹️ Controls & Shortcuts

### In Menus
* **`[G]` (short press)**: Navigate / Cycle game modes or games
* **`[G]` (long press ~0.9s)**: Toggle mute (main menu) or Go back (game list)
* **`[D]` (short press)**: Confirm / Enter / Start game
* **`[G + D]` (hold 3s on Top 10 screen)**: Reset the Top 10 leaderboard for the selected game
* **`[G + D]` (hold 5s at boot or 10s on main menu)**: **Factory Reset** (clears all high scores while preserving your custom console name and battery calibration)

### In-Game
* **`[G]` & `[D]`**: Game-specific controls
* **`[G + D]` (hold 2.5s, or 5s in Stunt 3D)**: Quit current game and return to menu

---

## 📜 License

This project is licensed under the **GNU General Public License v3.0 (GPL-3.0)**.  
You are free to use, study, modify, and redistribute this software under the terms of the GPLv3. See the [LICENSE](LICENSE) file for the full license text.
