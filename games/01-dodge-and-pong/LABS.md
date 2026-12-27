# Game 1 — Math & Logic C Side-Quests

These are short (15–30 minute) standalone console C programs. No raylib window required—just pure C, math, and logic. Put them in a `labs/` folder and compile any lab with:

```bash
gcc lab1.c -o lab1.exe -Wall -Wextra && ./lab1.exe
```
*(For Lab 3, add `-lm` at the end to link the math library: `gcc lab3.c -o lab3.exe -Wall -Wextra -lm && ./lab3.exe`.)*

## Lab 1: Type Size & Limits Inspector
- **Unlock at:** M1.2 (Data Types & Delta-Time)
- **Time:** 15–20 minutes
- **Goal:** See directly how many bytes C allocates for each primitive type, witness integer overflow firsthand, and prove why `int` division traps beginners.

### Tasks
1. Include `<stdio.h>`, `<stdbool.h>`, `<limits.h>`, and `<float.h>`.
2. Print the size in bytes (using `sizeof(...)` with `%zu`) of `bool`, `char`, `unsigned char`, `short`, `int`, `long long`, `float`, and `double`.
3. Print `INT_MIN`, `INT_MAX`, and `UCHAR_MAX`.
4. **Overflow experiment:** Create `unsigned char channel = 255;`, add `1` to it, and print the result. Explain in a code comment *why* it wrapped around to `0` in 8-bit binary.
5. **Truncation experiment:** Print the result of `5 / 2` (as `int`) next to `5.0f / 2.0f` (as `float`).

### Example Output
```text
=== C Type Sizes (bytes) ===
bool          : 1
unsigned char : 1 (max: 255)
int           : 4 (min: -2147483648, max: 2147483647)
float         : 4
double        : 8

Overflow test: 255 + 1 as unsigned char = 0
Division test: int (5 / 2) = 2 | float (5.0 / 2.0) = 2.50
```

### Stretch Challenge
Write a tiny loop that simulates a slow object moving `0.4f` pixels per frame for 60 frames using an `int` position vs. a `float` position, and print the final distance difference.

## Lab 2: Hex-to-RGB Color Decoder
- **Unlock at:** M1.4 (Hexadecimal Colors)
- **Time:** 20–25 minutes
- **Goal:** Decode any `0xRRGGBB` hex color into its Red, Green, and Blue byte channels using bitwise operators, calculate its perceived brightness, and generate its complementary (inverted) color.

### Tasks
1. Ask the user to enter a 6-digit hex color using `scanf("%x", &hex);` (e.g., `1E90FF` or `0x1E90FF`).
2. Extract `r`, `g`, and `b` using bit shifting (`>>`) and bit masking (`& 0xFF`).
3. Print each channel in decimal (`0–255`) and as a percentage (`0.0%–100.0%`).
4. Compute **luminance (perceived brightness)** using the standard sRGB formula:
   $$\text{luminance} = 0.2126 R + 0.7152 G + 0.0722 B$$
   Print whether **white text** or **black text** would have better contrast on top of this color (threshold: `luminance < 128.0`).
5. Compute the inverted color (`inv_r = 255 - r`, etc.) and print it back in uppercase hex (`0x%02X%02X%02X`).

### Example Output
```text
Enter a hex color (e.g. 1E90FF): 1E90FF
Red   :  30 ( 11.8%)
Green : 144 ( 56.5%)
Blue  : 255 (100.0%)
Luminance: 127.8 -> Best overlay text: WHITE
Inverted : 0xE16F00
```

### Stretch Challenge
Write a helper function `void print_binary_byte(unsigned char val)` that prints the exact 8-bit binary pattern of each channel (e.g., `30 -> 00011110`).

## Lab 3: Bounce Angle & Trajectory Math Calculator
- **Unlock at:** M1.7 (Pong Bounce Angles)
- **Time:** 20–30 minutes
- **Goal:** Prototype and verify the exact trigonometry Pong uses to turn a paddle hit position into a clean outgoing velocity vector `(vx, vy)`—before putting it into your game.

### Math Breakdown
Suppose a paddle has center $y_p$ and height $H$, and the ball hits it at $y_b$:
1. Compute the normalized hit offset $t \in [-1, 1]$:
   $$t = \frac{y_b - y_p}{H / 2}$$
   *(Clamp $t$ to `[-1.0f, 1.0f]` so edge grazes never exceed your max angle.)*
2. Multiply by your max bounce angle (for example, $\theta_{\max} = 60^\circ = \frac{\pi}{3}$ radians):
   $$\theta = t \cdot \theta_{\max}$$
3. Convert speed $S$ and angle $\theta$ into velocity components (using `<math.h>`):
   $$v_x = S \cos(\theta), \quad v_y = S \sin(\theta)$$
   *(Multiply $v_x$ by `-1` if bouncing off the right paddle.)*

### Tasks
1. Write a function `void compute_bounce(float ball_y, float paddle_y, float paddle_h, float speed, float *out_vx, float *out_vy)` (or return a small `struct Vec2 { float x, y; }`).
2. Test it across 5 hit points on a 100px tall paddle centered at `y = 300` with `speed = 500.0f`:
   - Top edge (`y = 250`), upper quarter (`y = 275`), dead center (`y = 300`), lower quarter (`y = 325`), bottom edge (`y = 350`).
3. For every test case, print the hit offset `t`, angle in degrees, `vx`, `vy`, and the **reconstructed speed** $\sqrt{v_x^2 + v_y^2}$ to verify energy is conserved (`500.00`).

### Example Output
```text
Paddle center: 300.0 | Height: 100.0 | Speed: 500.0 px/s
Hit Y  | Offset  | Angle   |    vx   |    vy   | Check Speed
250.0  |  -1.00  |  -60.0° |  250.00 | -433.01 |   500.00
275.0  |  -0.50  |  -30.0° |  433.01 | -250.00 |   500.00
300.0  |   0.00  |    0.0° |  500.00 |    0.00 |   500.00
325.0  |   0.50  |   30.0° |  433.01 |  250.00 |   500.00
350.0  |   1.00  |   60.0° |  250.00 |  433.01 |   500.00
```

### Stretch Challenge
Given a starting position `(x, y)` and `(vx, vy)`, write a loop that predicts the exact `y` coordinate where the ball will cross the opposite paddle's `x` line—including reflecting off the top (`y = 0`) and bottom (`y = 600`) walls! (Bonus: you can later use this to build an "Impossible AI" difficulty mode.)
