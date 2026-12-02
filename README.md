# Escape Engine

A lightweight C++ console-based escape room puzzle engine built with Object-Oriented Programming (OOP) principles. Players solve a sequence of puzzles—riddles, ciphers, and math challenges—within a limited number of attempts to escape.

## Features

- **Object-Oriented Puzzle Architecture:** Uses an abstract `Puzzle` base class with pure virtual `show()` and `check()` methods for polymorphic puzzle handling.
- **Multiple Puzzle Types:**
  - `RiddlePuzzle` — Text-based riddles with hints.
  - `CipherPuzzle` — Encoded message decoding challenges.
  - `MathPuzzle` — Arithmetic challenges validated against integer solutions.
- **Player Tracking:** Tracks the player's name and total attempts across all puzzles via the `Player` class.
- **Attempt Limit:** Grants up to 3 tries per puzzle before ending the game.
- **Session Logging:** Automatically records every submitted answer to `log.txt`.

## Project Structure

```text
Escape-Engine/
├── Escape Engine.cpp   # Main source file containing puzzle classes and game loop
├── .gitignore          # Ignores compiled binaries and generated log files
└── README.md           # Project documentation
```

## Prerequisites

A C++ compiler supporting C++11 or later (due to `std::to_string`), such as:
- `g++` (MinGW / GCC)
- `clang++`
- MSVC (`cl`)

## Getting Started

### Compile and Run

Using **g++**:
```bash
g++ -std=c++11 "Escape Engine.cpp" -o escape_engine
./escape_engine
```

On Windows PowerShell/CMD:
```powershell
g++ -std=c++11 "Escape Engine.cpp" -o escape_engine.exe
.\escape_engine.exe
```

Using **MSVC** (Developer Command Prompt):
```cmd
cl /EHsc /std:c++14 "Escape Engine.cpp" /Fe:escape_engine.exe
escape_engine.exe
```

## Gameplay Overview

1. Enter your name when prompted.
2. Read each puzzle and its hint, then type your answer.
3. You have **3 attempts** per puzzle:
   - Solve all puzzles to escape.
   - Run out of attempts on any puzzle and it's **Game over!**.
4. View your total attempt count at the end of the session, and inspect `log.txt` for a record of your guesses.

## Extending the Engine

To add a new puzzle type, inherit from `Puzzle` and implement `show()` and `check(string input)`:

```cpp
class CustomPuzzle : public Puzzle {
public:
    CustomPuzzle(string q, string h) : Puzzle(q, h) {}
    void show() override { /* display question and hint */ }
    bool check(string input) override { /* validate input */ }
};
```
