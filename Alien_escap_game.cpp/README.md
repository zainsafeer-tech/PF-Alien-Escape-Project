# 👾 Alien Escape Mission

[![C++](https://img.shields.io/badge/Language-C%2B%2B-blue.svg?style=for-the-badge&logo=c%2B%2B)](https://isocpp.org/)
[![Course](https://img.shields.io/badge/Course-PF%20(1st%20Semester)-success.svg?style=for-the-badge)](https://en.wikipedia.org/wiki/Computer_programming)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D6.svg?style=for-the-badge&logo=windows)](https://microsoft.com/windows)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](https://opensource.org/licenses/MIT)

A retro 2D console-based grid survival maze game developed in **C++** using native Windows Console APIs as a **1st Semester Programming Fundamentals (PF)** project. Dodge hostile alien patrols, collect coins scattered throughout the complex, unlock the escape gate, and survive!

---

## 🎓 Academic Context & PF Concepts Demonstrated

This project was built as a capstone term project for **Programming Fundamentals (PF)** in the 1st semester. It demonstrates mastery of fundamental procedural programming concepts:

- **2D Arrays / Matrices:** Used to construct, store, and manipulate the grid-based maze layout (`char gameMap[ROWS][COLS]`).
- **Modular Programming & Functions:** Clean division of responsibilities with separate function prototypes and definitions (`drawMap`, `movePlayer`, `moveAliens`, `canMove`).
- **Pass by Reference:** Efficient state sharing and position updates using reference parameters (`int &px, int &py, int &s, bool &quit`).
- **Looping & Decision Structures:** While/for loops and conditional branches powering the real-time game loop and entity interaction.
- **Random Number Generation:** Used with `rand()` and `srand(time(0))` to introduce non-deterministic alien movement.
- **Low-level Hardware & Console APIs:** Utilizing Windows API (`SetConsoleCursorPosition`, `SetConsoleTextAttribute`, `Beep`) for flicker-free rendering and audio.

---

## 📸 Game Interface Preview

```text
------------------------------------
 HP: 3 | Score: 20/50
------------------------------------
▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
▓P.......▓..........$............▓
▓.▓▓▓▓..▓..▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓..▓▓▓▓.▓
▓.....▓..▓.........▓.........▓...▓
▓▓▓▓..▓..▓▓▓▓▓▓▓▓▓.▓..▓▓▓▓▓▓▓▓...▓
▓$....▓...A........▓.........$...▓
▓.▓▓▓▓▓▓▓▓▓▓..▓▓▓▓▓▓▓▓▓▓▓▓..▓▓▓▓▓▓
▓..........▓..$..........▓.......▓
▓▓▓▓▓▓▓..▓▓▓▓▓▓▓▓▓▓▓▓..▓▓▓▓▓▓▓...▓
▓........▓........$..........▓...▓
▓.▓▓▓▓▓▓▓▓..▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓.▓...▓
▓.▓........$.................▓...▓
▓.▓..▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓...▓
▓.$............................E.▓
▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓
```

---

## 🎮 Gameplay & Rules

### 🎯 Objective
Your mission is to collect enough coins (`$`) to unlock the exit portal (`E`) and escape while avoiding the patrolling aliens (`A`).

### 🕹️ Characters & Map Elements
| Symbol | Entity | Color | Description |
|:---:|:---|:---|:---|
| **`P`** | **Player** | Cyan | Your character. Starts at `(1, 1)` with **3 Lives (HP)**. |
| **`A`** | **Alien** | Red | Hostile creatures patrolling the maze. Chases the player when in range. |
| **`$`** | **Coin / Crystal** | Yellow | Collectible items. Each coin gives **+10 points**. |
| **`E`** | **Exit Portal** | Gray / Green | Exit point at `(31, 13)`. **Locked (Gray)** until you reach 50 points, then **Active (Green)**. |
| **`▓`** | **Wall** | Blue | Impassable barriers shaping the maze. |

### 📜 Core Rules
1. **Coin Collection:**
   - There are **7 coins** scattered across the map.
   - Each coin awards **+10 Score** and produces an audio pickup cue (`Beep`).
   - You need a minimum score of **50 (5 coins)** to activate the Exit Portal.
2. **Alien Patrol & Damage:**
   - 3 aliens patrol the labyrinth with real-time tracking behavior.
   - Colliding with an alien causes:
     - **-1 HP** (Life lost).
     - Screen flashes red and an alarm sound triggers (`flashDamage`).
     - Player is teleported back to the starting checkpoint `(1, 1)`.
3. **Win / Loss Conditions:**
   - **Victory:** Reach the Exit portal (`E`) after earning 50+ points.
   - **Defeat:** Lose all 3 lives to the aliens.

---

## ⌨️ Controls

| Key | Action |
|:---:|:---|
| <kbd>W</kbd> | Move Up |
| <kbd>S</kbd> | Move Down |
| <kbd>A</kbd> | Move Left |
| <kbd>D</kbd> | Move Right |
| <kbd>Q</kbd> | Quit current game session |

---

## ⚡ Technical Highlights

- **Flicker-Free Rendering:** Instead of invoking slow and flickering `system("cls")` calls during gameplay, the game utilizes Windows Console API (`SetConsoleCursorPosition`) to reset the cursor to `(0, 0)` and redraw seamlessly.
- **Dynamic Colored Console Output:** Employs `SetConsoleTextAttribute` to render distinct retro colors for walls, coins, entities, and UI elements.
- **Audio Feedback:** Incorporates native Windows `Beep()` frequencies for coin pickups and damage alerts.
- **State Machine AI:** Aliens calculate spatial vector differences relative to the player to close distance dynamically while respecting wall boundaries.

---

## 🛠️ Prerequisites & Compilation

### Requirements
- **Operating System:** Windows 7 / 10 / 11 (requires `windows.h` and `conio.h`)
- **Compiler:** Any modern C++ compiler (MinGW GCC, Clang, or MSVC)

### 🚀 Build & Run via Command Line

Using **MinGW / GCC (g++)**:
```powershell
# 1. Clone repository
git clone https://github.com/<your-username>/Alien-Escape-Game.git
cd Alien-Escape-Game

# 2. Compile source code
g++ -O2 -Wall Alien_Escape.cpp -o Alien_Escape.exe

# 3. Run the game
.\Alien_Escape.exe
```

Using **MSVC (Developer Command Prompt)**:
```cmd
cl /EHsc Alien_Escape.cpp
Alien_Escape.exe
```

---

## 📁 Repository Structure

```text
Alien-Escape-Game/
├── .gitignore          # Ignores executables, build directories, and cache
├── README.md           # Project documentation and guide
└── Alien_Escape.cpp    # Complete C++ source code with game logic
```

---

## 📜 License

This project is licensed under the [MIT License](https://opensource.org/licenses/MIT) — feel free to modify, extend, and distribute.
