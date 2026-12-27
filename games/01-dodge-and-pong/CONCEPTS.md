# Game 1 — Just-in-Time CS Concepts

Read each section **when your milestone unlocks it**, not all at once. Every concept here exists because your game directly needs it.

## 1. Primitive Data Types and Delta-Time
*Unlocked at: M1.2*

In C, you have to tell the computer exactly what kind of data each variable holds so it knows how much memory to reserve and how to do math on it.

| Type | Typical Size (64-bit Windows) | What It Stores | Example Use in Game 1 |
| :--- | :--- | :--- | :--- |
| `bool` (`<stdbool.h>`) | 1 byte | `true` or `false` | `bool is_paused = false;` |
| `char` / `unsigned char` | 1 byte | Small integer (`-128..127` or `0..255`) or ASCII letter | Single color channel (`r`, `g`, `b`) |
| `int` | 4 bytes | Whole numbers (`-2.1B` to `+2.1B`) | Player score, window width/height |
| `float` | 4 bytes | Decimal numbers (~7 digits precision) | Positions (`x`, `y`), velocities, timers |
| `double` | 8 bytes | High-precision decimals (~15 digits) | Heavy physics/scientific math |

### Why `int` Breaks Movement
In `starter/main.c`, you moved the square with:
```c
int x = 375;
x += 5; // 5 pixels per frame
```
Two hidden bugs live in that line:
1. **Frame-rate dependence:** At 60 FPS, `5 * 60 = 300` pixels/second. On a 144 Hz gaming monitor without a cap, the exact same code moves `5 * 144 = 720` pixels/second—over twice as fast!
2. **Integer truncation:** In C, `int` chops off everything after the decimal point. If a slow block needs to move `0.6` pixels this frame, `(int)(x + 0.6)` adds `0`. The block freezes completely.

### The Fix: `float` + Delta-Time (`dt`)
Instead of thinking in *pixels per frame*, think in *pixels per second*:
$$\text{distance} = \text{speed} \times \text{time}$$

raylib gives you the exact time elapsed since the previous frame in seconds via `GetFrameTime()` (at 60 FPS, `dt` is roughly `0.01667f`):
```c
float dt = GetFrameTime();
float speed = 300.0f; // 300 pixels per second
player_x += speed * dt;
```
Now, whether a computer runs at 30 FPS (`dt ≈ 0.0333s`) or 144 FPS (`dt ≈ 0.0069s`), `player_x` always travels 300 pixels every real-world second.

## 2. Binary, Bytes, and Hexadecimal RGB Colors
*Unlocked at: M1.4*

At the hardware level, your computer only stores **bits** (`0` or `1`). Eight bits grouped together make one **byte**. Because each bit has 2 states, 1 byte can represent:
$$2^8 = 256 \text{ distinct values (from } 0 \text{ to } 255\text{)}$$

### Why Hexadecimal Exists
Writing 8-bit binary numbers like `11111111` or `00110011` is painful for humans. **Hexadecimal** (base 16) uses digits `0–9` and `A–F` (where `A=10`, `B=11`, ..., `F=15`).
- 1 hex digit = exactly **4 bits** (`0` to `15`).
- 2 hex digits = exactly **8 bits** = **1 byte** (`0x00` to `0xFF`, i.e., `0` to `255`).

### How Colors Work in Memory & raylib
A pixel on your monitor mixes three light channels—**Red, Green, Blue**—plus **Alpha** (opacity), each stored in 1 byte (`0–255`). In C, a raylib `Color` struct is literally just 4 bytes sitting side by side:
```c
typedef struct Color {
    unsigned char r; // 0..255
    unsigned char g; // 0..255
    unsigned char b; // 0..255
    unsigned char a; // 0..255 (255 = solid)
} Color;
```
When you see a hex color like `0xFF3366`, split it into 2-digit byte pairs:
- `0xFF` = `15 * 16 + 15` = **255** (Red)
- `0x33` = `3 * 16 + 3` = **51** (Green)
- `0x66` = `6 * 16 + 6` = **102** (Blue)

In raylib, `GetColor()` expects **8 hex digits** (`0xRRGGBBAA`), so add `FF` at the end for full opacity:
```c
Color neon_pink = GetColor(0xFF3366FF);
```
You can also unpack any `0xRRGGBB` integer yourself using **bit shifting** (`>>`) and **bit masking** (`& 0xFF`):
```c
unsigned int hex = 0xFF3366;
unsigned char r = (hex >> 16) & 0xFF; // Shift right 16 bits -> 0xFF (255)
unsigned char g = (hex >> 8)  & 0xFF; // Shift right 8 bits  -> 0x33 (51)
unsigned char b =  hex        & 0xFF; // Keep lowest 8 bits  -> 0x66 (102)
```

## 3. How Your PC Runs a 60 FPS Game Loop
*Unlocked at: M1.1*

Every video game is an infinite `while` loop that paints pictures so fast your brain sees continuous motion—just like a flipbook.

```text
[ Read Input ]  --->  [ Update Math / State ]  --->  [ Draw to Frame Buffer ]
      ^                                                         |
      +-------------------- repeat 60x / sec -------------------+
```

### What Happens Inside Your Hardware Each Frame
1. **RAM (Main Memory):** Holds your program's variables (`player_x`, `ball.vx`, your array of falling blocks).
2. **CPU & Registers:** When your code executes `ball.x += ball.vx * dt;`, the CPU loads those floats from RAM into tiny, ultra-fast scratchpads inside the CPU called **registers**, performs the multiply-and-add in a few nanoseconds, and writes the result back.
3. **Frame Buffer & Double Buffering:** When you call `DrawRectangle(...)` between `BeginDrawing()` and `EndDrawing()`, raylib is not painting directly onto the pixels you are looking at right now—that would cause ugly flickering and screen tearing. Instead, it draws onto a hidden **back buffer** (a big grid of `800 x 600` RGBA pixels in memory). When `EndDrawing()` finishes, the GPU swaps the back buffer onto the screen in one instant.

### The 16.67 ms Budget
To hold a steady 60 frames per second, your entire loop—input, physics, AI, and drawing—must finish in:
$$\frac{1000\text{ ms}}{60\text{ frames}} \approx 16.67\text{ ms per frame}$$
If a frame finishes in 2 ms, `SetTargetFPS(60)` tells the program to sleep for the remaining ~14.6 ms. If a frame takes 25 ms (too much work), you miss the deadline and the game stutters.

## 4. Boolean Logic, Branching, Functions, and AABB Collision
*Unlocked at: M1.3*

### Boolean Operators & Short-Circuiting
C evaluates conditions to `true` (`1`) or `false` (`0`):
- `&&` (**AND**): true only if *both* sides are true.
- `||` (**OR**): true if *at least one* side is true.
- `!` (**NOT**): flips true to false and vice versa.

C also **short-circuits**: in `A && B`, if `A` is false, C does not even evaluate `B` because the whole expression can never be true.

### Functions Keep Your Loop Readable
When your `main()` function grows past ~60 lines, pull repeated logic into clean helper functions with clear inputs and return values:
```c
float clampf(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
```

### AABB Collision Math (Powered by De Morgan's Law)
An **Axis-Aligned Bounding Box (AABB)** is simply a rectangle that does not rotate—defined by its top-left corner `(x, y)` and size `(w, h)`.

Instead of trying to list every way two rectangles `A` and `B` *can* overlap, ask the opposite question: **when is it guaranteed that they do NOT overlap?**

There are only 4 cases where `A` and `B` are completely separated:
1. `A` is completely to the **left** of `B`: `A.x + A.w <= B.x`
2. `A` is completely to the **right** of `B`: `A.x >= B.x + B.w`
3. `A` is completely **above** `B`: `A.y + A.h <= B.y`
4. `A` is completely **below** `B`: `A.y >= B.y + B.h`

If *any* of those 4 is true, there is no collision (`C1 || C2 || C3 || C4`).
Therefore, a collision happens when **none** of them are true: `!(C1 || C2 || C3 || C4)`.

By **De Morgan's Law**, `!(C1 || C2 || C3 || C4)` flips every `||` to `&&` and inverts every inequality:
```c
bool rects_overlap(Rectangle a, Rectangle b) {
    return (a.x < b.x + b.width)  &&
           (a.x + a.width > b.x)  &&
           (a.y < b.y + b.height) &&
           (a.y + a.height > b.y);
}
```
Four comparisons, zero square roots, and it runs in nanoseconds. That is why AABB is the workhorse of 2D game physics.
