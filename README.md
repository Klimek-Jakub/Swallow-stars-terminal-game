# Swallow Stars

A terminal arcade game written in C++ with the **ncurses** library. You control a swallow that collects falling stars while dodging hunters across 5 levels.

Created as a project for *Basics of Computer Programming* at Gdańsk University of Technology.

## ⚠️ Before you start: enlarge the terminal

The game uses the full terminal window and the stats bar at the bottom needs about **150 columns**. In a default-size terminal (80×24) the stats are cut off and the game does not display correctly.

**Maximize the terminal window (or make it full screen) before running the game.**

## Gameplay

- Collect the required number of **stars** to advance to the next level.
- Avoid **hunters**: they fly towards the bird, bounce off walls and sometimes stop and dash at high speed. A hit takes away health.
- Call the **albatross** – it carries the bird safely across the screen, and hunters cannot hurt you while you ride it.
- The game ends when you finish all 5 levels, run out of time or lose all health.
- Points are awarded for stars, remaining time and remaining health. The **top 5 scores** are saved in `ranking.txt`.

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` | Change flight direction |
| `P` / `O` | Speed up / slow down |
| `R` | Call the albatross |
| `E` | Jump off the albatross |
| `Q` | Quit |

## Levels

All levels are defined in `config.txt`: number of stars to collect, time limit, bird speed range, hunter spawn rate, scoring multipliers and hunter templates (shape, size, speed, bounces, damage, colour). Difficulty also increases during a level – more hunters appear and they bounce more times.

## Build and run

Requires a C++ compiler and ncurses (preinstalled on macOS; on Ubuntu/Debian: `sudo apt install libncurses-dev`).

```bash
clang++ *.cpp -o main -lncurses
./main
```

Run the game from the project folder, because it reads `config.txt` and writes `ranking.txt` there.

## Project structure

| File | Contents |
|---|---|
| `main.cpp` | Game loop |
| `config.h` | Constants: controls, appearance, timing, colours |
| `structures.h` | Data structures: bird, star, hunter, albatross, level |
| `config_use.cpp` | Loading levels from `config.txt` |
| `actors.cpp` | Creating and spawning game objects |
| `FIZYKA.cpp` | Movement, collisions, timer and level changes |
| `drawing.cpp` | Drawing with ncurses |
| `points.cpp` | Scoring |
| `rank.cpp` | Ranking and game-over screen |
