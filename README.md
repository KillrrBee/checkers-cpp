# Checkers Game (C++)

A fully functional two-player Checkers game that runs in the terminal, built in C++ as part of my Programming Fundamentals course.

## Features

- Two-player local gameplay
- Forced capture rule — you **must** capture an opponent's piece if a capture is available
- Multi-jump support — chain multiple captures in a single turn
- King promotion — reach the opponent's back row to become a King
- Save and load game — resume a game from where you left off
- Win detection — by capturing all pieces or blocking all moves
- Session statistics — tracks wins and win rates across multiple games

## How to Compile and Run

You need a C++ compiler (g++ recommended).

**Linux / macOS:**
```bash
g++ checkers.cpp -o checkers
./checkers
```

**Windows (MinGW):**
```bash
g++ checkers.cpp -o checkers.exe
checkers.exe
```

## How to Play

Pieces are entered as row and column numbers (0–7).

```
Enter move (fromRow fromCol toRow toCol): 2 1 3 2
```

### Board Layout

```
  +---+---+---+---+---+---+---+---+
0 | # | b | # | b | # | b | # | b |
  +---+---+---+---+---+---+---+---+
1 | b | # | b | # | b | # | b | # |
  ...
```

| Symbol | Meaning       |
|--------|---------------|
| `b`    | Black piece   |
| `B`    | Black King    |
| `r`    | Red piece     |
| `R`    | Red King      |
| `.`    | Empty square  |
| `#`    | Invalid square |

### Rules

- **Regular pieces** move diagonally forward only
- **Kings** move diagonally in any direction
- **Captures** — jump over an opponent's piece to remove it; you must capture if possible
- **Multi-jump** — if another capture is available after jumping, you may continue with the same piece
- **Win** by capturing all opponent pieces, or leaving them with no legal moves

## Project Structure

All code is in a single file `checkers.cpp`, organised into three logical sections:

- **Board & Piece Management** — initialising the board, moving/removing pieces, king promotion
- **Move Validation & Game Logic** — validating moves, enforcing rules, checking win conditions
- **UI & File I/O** — menus, display functions, saving and loading games

## Author

Mohsin Zaidi — BSc Computer Science, AIR University
