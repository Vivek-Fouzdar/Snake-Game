👨‍💻 Author
Vivek Fouzdar
B.Tech CSE Student

# 🐍 Console Snake Game in C++

A fully functional **Snake Game** built using C++ and Windows Console API, featuring smooth rendering, pause system, dynamic difficulty, and persistent high score tracking.

---

## 🎯 Project Overview

This project is a classic implementation of the Snake Game with optimized console rendering techniques.  
Unlike basic implementations, this version avoids full-screen flickering and updates only required parts of the console for better performance.

---

## Preview

![alt text](Gameplay.gif)

## ✨ Features

- 🎮 Real-time movement using W, A, S, D controls
- ⏸️ Pause/Resume functionality with on-screen menu
- 📈 Dynamic difficulty (speed increases with score)
- 🏆 High score persistence using file handling
- 🔁 Screen wrapping (snake reappears from opposite side)
- ⚡ Optimized rendering (no full console clear every frame)
- 💀 Self-collision detection (Game Over system)

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| W   | Move Up |
| A   | Move Left |
| S   | Move Down |
| D   | Move Right |
| P   | Pause / Resume |
| ENTER | Start Game |
| R   | Restart Game |
| Q   | Quit |

---

## 🧠 Concepts Used

- Object-Oriented Programming (Classes: Snake, Board)
- Game Loop Design (Input → Update → Render)
- File Handling (`ifstream`, `ofstream`)
- Dynamic Memory Management (`new`, `delete`)
- Console Manipulation (Windows API)
- Collision Detection Algorithms

---

## 🛠️ Tech Stack

- Language: **C++**
- Libraries:
  - `<iostream>`
  - `<conio.h>`
  - `<windows.h>`
  - `<fstream>`

---

## ⚙️ How to Run

1. Clone the repository:
   ```bash
   git clone https://github.com/Vivek-Fouzdar/Snake-Game-CPP.git

2. cd Snake-Game-CPP

3. g++ main.cpp -o snake

4. snake.exe

---
##
🚀Future Enhancements
 🎨 Colored snake and UI
 🔊 Sound effects
 🧱 Obstacles / Walls mode
 🧠 AI-controlled snake
 🪟 GUI version using SFML or SDL

 
 