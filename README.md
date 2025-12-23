# Rock Paper Scissors 5 / 7 (RPS-5 & RPS-7)

A C-based implementation of an extended **Rock–Paper–Scissors** game supporting both **RPS-5** and **RPS-7** variants.  
The program supports multiple play modes and uses a lookup table to determine round outcomes efficiently.

---

## Features

- Supports **RPS-5** and **RPS-7**
- Three gameplay modes:
  1. Human vs Human  
  2. Human vs Computer  
  3. Computer vs Computer
- Fixed **3 rounds per game**
- Automatic replay on tied rounds
- Winner determination using **2D lookup tables**
- Randomized computer moves using `rand()` and system time

---

## Game Variants

### RPS-5 Gestures
| Index | Gesture |
|------:|--------|
| 0 | Rock |
| 1 | Paper |
| 2 | Scissors |
| 3 | Spock |
| 4 | Lizard |

### RPS-7 Gestures
(Rules adapted from https://www.umop.com/rps7.htm)

| Index | Gesture |
|------:|--------|
| 0 | Rock |
| 1 | Water |
| 2 | Air |
| 3 | Paper |
| 4 | Sponge |
| 5 | Scissors |
| 6 | Fire |

---

## Scoring System

Each round outcome is determined using a predefined lookup table:

- `1`  → Player 1 wins  
- `-1` → Player 2 wins  
- `0`  → Draw  

This approach avoids long `if-else` chains and keeps the logic clean and efficient.

---

## Gameplay Flow

1. User selects **RPS-5 or RPS-7**
2. User selects a **game mode**
3. The game runs for **3 rounds**
4. Each round:
   - Players choose gestures (or are randomly assigned for computers)
   - Tied rounds are replayed
   - Round winner is announced
5. Final scores are compared and the overall winner is displayed

---

## Compilation & Execution

### Requirements
- C compiler (e.g., `gcc`)
- CS50 library installed
