# Iury's Pre-University Computer Science Journey (C, C++ & 2D Games)

Hi, I'm **Iury**. I'm 17 years old and preparing for a Computer Science university degree over the next year.

Instead of just reading textbooks, I'm learning **C**, **C++**, and **low-level CS fundamentals** (how PCs work, binary/hex, memory models, pointers, data structures, algorithms, Big-O, and software architecture) by building **5 progressive 2D games** from scratch using [raylib](https://www.raylib.com/) on Windows.

## How This Journey Works

- **Daily Baseline:** ~30 minutes of focused coding per day (flexible for busy school days, with occasional multi-hour deep-dive sessions).
- **Weekly Live Tutoring:** One 1–2 hour session per week to unpack tough concepts, debug together, and plan the next milestone.
- **Async Code Reviews:** Every feature, fix, and game milestone is submitted through a GitHub Pull Request for written feedback before merging into `main`.

## Progress Tracker

| # | Game | Timeline | Stack | Core CS Concepts | Status |
|---|---|---|---|---|---|
| 01 | [Dodge & Pong](games/01-dodge-and-pong/) | Months 1–2 | C + raylib | Primitive types, binary/hex RGB, 60 FPS CPU/RAM loop, delta time, AABB collision | `In Progress` |
| 02 | [Arcade Space Shooter](games/02-arcade-space-shooter/) | Months 3–4 | C + raylib | Structs & padding, pointers, stack vs. heap (`malloc`/`free`), integer underflow, multi-file C | `Planned` |
| 03 | [Maze & Dungeon Explorer](games/03-maze-dungeon-crawler/) | Months 5–6 | C + raylib | 1D-backed 2D grids & cache locality, bitwise flags, file I/O, recursive DFS, Queue & BFS | `Planned` |
| 04 | [Strategy / Puzzle AI & Perf Sandbox](games/04-strategy-puzzle-ai/) | Months 7–9 | C++20 + raylib | References, classes, RAII, STL containers, Big-O spatial hash grid, Minimax & Alpha-Beta | `Planned` |
| 05 | [Capstone 2D Indie Game](games/05-capstone-2d-game/) | Months 10–12 | C++20 + raylib | Finite state machines, 2D vector physics, `gdb` debugging, profiling, CMake & release packaging | `Planned` |

## Repository Structure

```text
.
├── .github/
│   └── pull_request_template.md   # Template used for every PR review
├── games/
│   ├── 01-dodge-and-pong/         # Months 1–2 (C + raylib)
│   ├── 02-arcade-space-shooter/   # Months 3–4 (C + raylib)
│   ├── 03-maze-dungeon-crawler/   # Months 5–6 (C + raylib)
│   ├── 04-strategy-puzzle-ai/     # Months 7–9 (C++20 + raylib)
│   └── 05-capstone-2d-game/       # Months 10–12 (C++20 + raylib)
├── .gitignore                     # Keeps compiled binaries & build files out of Git
├── README.md                      # You are here
└── SETUP_WINDOWS.md               # Step-by-step Windows + MSYS2 + VS Code setup
```

## Getting Started

If you're setting up a new machine or want to compile any game in this repo on Windows (VS Code + MSYS2 UCRT64 + MinGW-w64 + raylib), follow [SETUP_WINDOWS.md](SETUP_WINDOWS.md).

## Daily Git & Pull Request Workflow

Every coding session follows the same simple loop so `main` always stays clean and runnable.

### 1. Start from an up-to-date `main`

```bash
git checkout main
git pull origin main
```

### 2. Create a new branch for one small feature or fix

Use a short, clear name with a prefix (`feat/`, `fix/`, `refactor/`, or `docs/`):

```bash
git checkout -b feat/01-paddle-movement
```

### 3. Code, compile, test, and commit small steps

Check what changed before committing:

```bash
git status
git diff
```

Stage only the files you intentionally edited (never commit `.exe` or build folders):

```bash
git add games/01-dodge-and-pong/starter/main.c
git commit -m "Add keyboard movement and screen bounds for player paddle"
```

> **Tip:** Commit at the end of every 30-minute session—even if the feature is still in progress. Small commits are much easier to debug and revert.

### 4. Push your branch to GitHub

```bash
git push -u origin feat/01-paddle-movement
```

### 5. Open a Pull Request for review

1. Open this repository on GitHub and click **Compare & pull request**.
2. Fill out the Pull Request template (what you built, how to compile/test, and your short reflection).
3. Request a review. If the feature isn't ready yet, open it as a **Draft PR** so you can ask questions early.

### 6. Address feedback, merge, and clean up

Push any requested fixes to the **same branch**—the PR updates automatically. Once approved and merged on GitHub, switch back to `main` and delete the old local branch:

```bash
git checkout main
git pull origin main
git branch -d feat/01-paddle-movement
```
