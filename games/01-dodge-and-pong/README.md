# Game 1: Dodge-the-Blocks & Pong

Welcome to your first C + raylib project. Over Months 1–2, you will go from moving a single square on Day 1 to shipping two classic arcade games: **Dodge-the-Blocks** and **Pong** (with both 2-player local mode and an AI opponent).

This repo is built around a **game-first** approach. You do not need to memorize a C textbook before writing code. Every milestone adds a playable feature, and each time the game needs a new computer science concept—like floating-point math, hexadecimal colors, or collision geometry—you will unlock that section in [`CONCEPTS.md`](./CONCEPTS.md) and sharpen it in [`LABS.md`](./LABS.md).

## Pacing & Workflow

- **Daily baseline:** 30 minutes a day. Each milestone (`M1.1`–`M1.8`) is sized for 1–3 short sessions, so skipping a day never breaks your momentum.
- **Marathon days:** When you are in the zone and want to keep coding for hours, jump into the **Bonus Quests** at the bottom of this file.
- **Git habit:** Treat every milestone like a real software project. Create a branch (for example, `git checkout -b m1.1-moving-square`), commit small working steps, and open a Pull Request when all acceptance criteria for that milestone are checked off.

## What You Will Learn

- **C fundamentals:** variables, primitive types (`int`, `float`, `bool`, `char`), conditionals, loops, arrays, structs, and functions.
- **Game engineering:** the 60 FPS game loop, delta-time movement, game states (menu, playing, paused, game over), AABB collision detection, bounce angle trigonometry, and simple game AI.
- **Under-the-hood CS:** how bytes, binary, and hexadecimal represent colors; how the CPU, RAM, and frame buffer draw 60 frames per second; and how boolean algebra simplifies collision logic.

## Compile & Run (Windows + MSYS2 UCRT64)

1. Open **MSYS2 UCRT64** (or your VS Code terminal configured to use the UCRT64 shell).
2. Navigate to your starter or project folder:
   ```bash
   cd games/01-dodge-and-pong/starter
   ```
3. Compile `main.c` with `gcc` and link `raylib` plus the required Windows libraries:
   ```bash
   gcc main.c -o game.exe -lraylib -lopengl32 -lgdi32 -lwinmm
   ```
4. Run your game:
   ```bash
   ./game.exe
   ```

> Tip: Add `-Wall -Wextra` right after `gcc` whenever you want the compiler to catch subtle bugs early.

## Pull Request Milestones

### Part A: Dodge-the-Blocks (`M1.1`–`M1.4`)

#### M1.1 — First Window & Clamped Movement
Start from `starter/main.c`, get the window running, and stop the square from escaping off-screen.
- **Unlock:** [`CONCEPTS.md` §3 — The 60 FPS Game Loop](./CONCEPTS.md#3-how-your-pc-runs-a-60-fps-game-loop)
- **Acceptance Criteria:**
  - [ ] `starter/main.c` compiles cleanly and opens an `800x600` window.
  - [ ] Player square responds to Arrow Keys (and optionally `WASD`).
  - [ ] Player position is clamped so the square can never move past any of the 4 window edges.
  - [ ] Window title and colors are customized to your own style.

#### M1.2 — Smooth Delta-Time Movement
Upgrade player movement from integer pixels-per-frame to floating-point pixels-per-second so the game runs at the exact same speed on any monitor.
- **Unlock:** [`CONCEPTS.md` §1 — Data Types & Delta-Time](./CONCEPTS.md#1-primitive-data-types-and-delta-time) · [`LABS.md` Lab 1](./LABS.md#lab-1-type-size--limits-inspector)
- **Acceptance Criteria:**
  - [ ] Player position (`x`, `y`) and speed use `float` instead of `int`.
  - [ ] Movement multiplies by `GetFrameTime()` (e.g., `x += speed * dt;`).
  - [ ] Diagonal movement does not feel uncontrollably faster than horizontal/vertical movement (or is explicitly normalized by multiplying by `0.7071f`).
  - [ ] Testing with `SetTargetFPS(30)` vs `SetTargetFPS(120)` moves the player across the screen in the same real-world time.

#### M1.3 — Falling Hazard & Collision Detection
Add a single falling block, detect when it hits the player, and transition to a Game Over screen with instant restart.
- **Unlock:** [`CONCEPTS.md` §4 — Boolean Logic & AABB Collision](./CONCEPTS.md#4-boolean-logic-branching-functions-and-aabb-collision)
- **Acceptance Criteria:**
  - [ ] A hazard rectangle spawns at the top of the screen at a random `x` coordinate (`GetRandomValue`) and falls downward using `dt`.
  - [ ] When the hazard passes the bottom of the screen, it respawns at the top with a new random `x`.
  - [ ] You write your own `bool rects_overlap(...)` AABB function (instead of only relying on a built-in helper) to detect player-hazard hits.
  - [ ] On collision, gameplay freezes into a Game Over state displaying a message, and pressing `R` cleanly resets positions and restarts.

#### M1.4 — Full Dodge-the-Blocks
Scale up to a wave of falling hazards, add a survival score, and ramp up difficulty over time.
- **Unlock:** [`CONCEPTS.md` §2 — Binary, Bytes & Hex Colors](./CONCEPTS.md#2-binary-bytes-and-hexadecimal-rgb-colors) · [`LABS.md` Lab 2](./LABS.md#lab-2-hex-to-rgb-color-decoder)
- **Acceptance Criteria:**
  - [ ] At least 6–10 falling blocks are managed using arrays (or an array of `struct`s) and `for` loops.
  - [ ] Survival time or blocks-dodged score is tracked and drawn on screen with `TextFormat`.
  - [ ] Hazard fall speed gradually increases as the player survives longer.
  - [ ] At least 2 custom colors are defined using hexadecimal values (`GetColor(0xRRGGBBAA)`).
  - [ ] High score persists across restarts within the same session.

### Part B: Pong (`M1.5`–`M1.8`)

#### M1.5 — Pong Arena & Two-Player Paddles
Create the Pong playfield (either in a new `pong.c` file or as a selectable game mode) with two responsive paddles.
- **Acceptance Criteria:**
  - [ ] `800x600` dark arcade court with a dashed center line.
  - [ ] Left paddle moves vertically with `W` / `S`; right paddle moves vertically with `Up` / `Down`.
  - [ ] Both paddles use `float` + `GetFrameTime()` movement and are clamped inside the top and bottom screen edges.

#### M1.6 — Ball Physics & Clean Collisions
Add the Pong ball with velocity components `(vx, vy)`, wall reflections, paddle bounces, and serving resets.
- **Acceptance Criteria:**
  - [ ] Ball moves smoothly using `ball.x += ball.vx * dt` and `ball.y += ball.vy * dt`.
  - [ ] Ball reflects cleanly off the top and bottom walls without getting stuck in the border.
  - [ ] Ball bounces off both paddles using your AABB collision function and pushes out of the paddle so it never "vibrates" inside a paddle.
  - [ ] Passing the left or right edge resets the ball to the center with a brief serve pause (e.g., 0.8 seconds) before moving.

#### M1.7 — Bounce Angles, Speed Scaling & Scoring
Make Pong feel strategic: hitting the edge of a paddle sends the ball at a sharper angle, and every rally speeds up the ball.
- **Unlock:** [`LABS.md` Lab 3 — Bounce Angle & Trajectory Calculator](./LABS.md#lab-3-bounce-angle--trajectory-math-calculator)
- **Acceptance Criteria:**
  - [ ] Paddle collision calculates normalized hit offset in `[-1.0f, 1.0f]` from paddle center and computes outgoing `(vx, vy)` using `cosf` / `sinf` (capped around 45°–60°).
  - [ ] Ball speed increases slightly on every paddle hit (up to a sensible max cap) and resets on each new serve.
  - [ ] Both players' scores are displayed clearly at the top of the screen.
  - [ ] First player to reach the target score (e.g., 7) triggers a Win Screen announcing the winner, with `ENTER` or `R` to play again.

#### M1.8 — Single-Player AI & Game Polish
Add a title menu, a pause button, and a fair AI opponent so Pong is fun solo or with a friend.
- **Acceptance Criteria:**
  - [ ] Clean game-state flow (`STATE_MENU`, `STATE_PLAYING`, `STATE_PAUSED`, `STATE_GAMEOVER`) using an `enum`.
  - [ ] Menu lets you pick **1P vs AI** or **2P Local**.
  - [ ] AI tracks the ball smoothly with a speed cap and small dead-zone (so it feels natural and beatable, not an impossible teleporting wall).
  - [ ] Pressing `P` or `ESC` toggles pause during gameplay without losing scores or ball state.

## Bonus Quests (For Marathon Coding Days)

Finished early or want to push further? Pick any of these in any order:

1. **Arcade Juice Pack:** Add a fading motion trail behind the Pong ball (store its last 8 positions in a small array), a brief screen-shake offset when someone scores, and a 0.1s flash when a paddle makes contact.
2. **Retro Sound Effects:** Use raylib's audio module (`InitAudioDevice`, `LoadSound`, `PlaySound`) to add paddle hits, wall thuds, and score jingles.
3. **Dynamic Hex Themes:** Build a theme switcher (press `T`) that cycles between 3–4 custom `0xRRGGBBAA` palettes (e.g., Game Boy Green, Synthwave Neon, Classic Monochrome).
4. **Chaos Mode:** In Pong, spawn a second ball whenever a rally hits 10 consecutive volleys—or in Dodge-the-Blocks, add rare green "shield" pickups that let you survive one hit.
