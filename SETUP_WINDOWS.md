# Windows Setup Guide (MSYS2 UCRT64 + MinGW-w64 + raylib + VS Code)

This guide sets up your Windows laptop with everything needed for all 5 games: **gcc/g++**, **gdb**, **make**, **cmake**, **raylib**, **git**, and **VS Code**.

Follow each step in order and don't skip the verification commands.

## 1. Install MSYS2

1. Download the installer from [https://www.msys2.org/](https://www.msys2.org/).
2. Run the installer and keep the **default path**: `C:\msys64` (avoid folders with spaces or special characters).
3. At the end of the installer, leave **Run MSYS2 now** checked, or open **MSYS2 UCRT64** from the Windows Start Menu.

> **Important:** MSYS2 installs several terminals (MSYS, MINGW64, UCRT64, CLANG64). Always use **MSYS2 UCRT64** (yellow/gold icon). Do not mix environments.

## 2. Update MSYS2 Packages

In the **MSYS2 UCRT64** terminal, run:

```bash
pacman -Syu
```

- When prompted `Proceed with installation? [Y/n]`, type `Y` and press **Enter**.
- If MSYS2 tells you it must close the terminal to finish updating core packages, click **OK** / close the window.
- Reopen **MSYS2 UCRT64** from the Start Menu and run:

```bash
pacman -Su
```

Repeat until it says `there is nothing to do`.

## 3. Install the C/C++ Toolchain, raylib, and Git

In the **MSYS2 UCRT64** terminal, run this single command:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-gdb \
  mingw-w64-ucrt-x86_64-make \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-raylib \
  make \
  git
```

Press **Enter** to accept the default selection (`all`) and `Y` to confirm.

What this installs:
- `gcc` and `g++`: C and C++ compilers
- `gdb`: Debugger for inspecting crashes and stepping through code
- `mingw32-make` and `make`: Build automation tools
- `cmake`: Cross-platform build generator (used in Game 5)
- `raylib`: 2D game programming library (`mingw-w64-ucrt-x86_64-raylib`)
- `git`: Version control

> **Note on Git:** Installing `git` via MSYS2 makes `git` available inside the MSYS2 UCRT64 terminal. If you also want `git` to work in standard PowerShell or Command Prompt, install [Git for Windows](https://git-scm.com/download/win) as well (optional if you use the MSYS2 UCRT64 terminal in VS Code).

## 4. Add UCRT64 to Your Windows PATH

Adding UCRT64 to `PATH` lets Windows, PowerShell, and VS Code find `gcc`, `g++`, `gdb`, `cmake`, and raylib's DLLs automatically.

1. Press the **Windows key** and type: `Edit environment variables for your account`.
2. Open it. In the top box (**User variables**), click **Path**, then click **Edit...**.
3. Click **New** and paste:
   ```text
   C:\msys64\ucrt64\bin
   ```
4. Click **OK** on both windows to save.
5. **Close and reopen** any open terminals or VS Code windows so they pick up the new PATH.

### Verify Your Toolchain

Open a fresh **PowerShell** (or **MSYS2 UCRT64**) window and run:

```bash
gcc --version
g++ --version
gdb --version
cmake --version
mingw32-make --version
```

Each command should print a version number without any "not recognized" error.

## 5. Set Up VS Code

1. Install [Visual Studio Code](https://code.visualstudio.com/) if you haven't already.
2. Open VS Code, go to **Extensions** (`Ctrl+Shift+X`), and install:
   - **C/C++** by Microsoft (`ms-vscode.cpptools`)
   - *(Optional, for Months 10–12)* **CMake Tools** by Microsoft (`ms-vscode.cmake-tools`)

### Add MSYS2 UCRT64 as a VS Code Terminal Profile

1. Press `Ctrl+Shift+P`, type **Preferences: Open User Settings (JSON)**, and press **Enter**.
2. Add the following entries inside the outer `{ ... }` braces (make sure commas between JSON entries are valid):

```json
"terminal.integrated.profiles.windows": {
    "MSYS2 UCRT64": {
        "path": "C:\\msys64\\usr\\bin\\bash.exe",
        "args": ["--login", "-i"],
        "env": {
            "MSYSTEM": "UCRT64",
            "CHERE_INVOKING": "1"
        }
    }
},
"terminal.integrated.defaultProfile.windows": "MSYS2 UCRT64"
```

3. Open a new terminal in VS Code (`Ctrl+` `~`). Your prompt should say `UCRT64` and start in your project folder.

### Fix Red Squiggles on `#include "raylib.h"` (IntelliSense)

If VS Code underlines `#include "raylib.h"` even though your code compiles:
1. Press `Ctrl+Shift+P` and run **C/C++: Edit Configurations (UI)**.
2. Set **Compiler path** to:
   ```text
   C:\msys64\ucrt64\bin\gcc.exe
   ```
3. Set **IntelliSense mode** to `windows-gcc-x64`.

## 6. Day-1 Verification: `hello_raylib.c`

Create a temporary test file named `hello_raylib.c` with this 15-line program:

```c
#include "raylib.h"

int main(void) {
    InitWindow(800, 450, "Hello raylib - Day 1");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("It works! Ready to build games.", 190, 200, 24, DARKBLUE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
```

### Compile and Run

In the VS Code **MSYS2 UCRT64** terminal:

```bash
gcc hello_raylib.c -o hello_raylib.exe -Wall -Wextra -lraylib -lopengl32 -lgdi32 -lwinmm
./hello_raylib.exe
```

*(If running in PowerShell, use `.\hello_raylib.exe` to launch it.)*

A white window with blue text should appear. Press `Esc` or close the window—your setup is complete! You can delete `hello_raylib.c` and `hello_raylib.exe` afterward.

## 7. Windows Troubleshooting

### `'gcc' is not recognized as an internal or external command`
- Double-check that `C:\msys64\ucrt64\bin` is in your **User PATH** (Step 4) with no typos or trailing quotes.
- **Restart VS Code completely** after changing PATH—existing terminals keep the old PATH.
- Run `where.exe gcc` in PowerShell. It should print `C:\msys64\ucrt64\bin\gcc.exe`. If another `gcc.exe` appears above it, move `C:\msys64\ucrt64\bin` higher in your PATH list.

### Windows Defender Deletes or Blocks Your `.exe` (False Positive)
Windows Security sometimes flags freshly compiled C/C++ `.exe` files as suspicious (`Trojan:Win32/...`) because they aren't digitally signed.
1. Open **Windows Security** -> **Virus & threat protection**.
2. Under **Virus & threat protection settings**, click **Manage settings**.
3. Scroll to **Exclusions** -> **Add or remove exclusions** -> **Add an exclusion** -> **Folder**.
4. Select the parent folder where you keep this repository (for example, `C:\Users\<YourName>\dev`).

> Only exclude your own local coding folder—never exclude `Downloads` or your whole `C:\` drive.

### Missing DLL Error (`libraylib.dll`, `libgcc_s_seh-1.dll`, or `libwinpthread-1.dll` was not found)
- **Cause:** The executable dynamically links against MSYS2 UCRT64 DLLs, and Windows couldn't find them on `PATH`.
- **Fix for your own machine:** Confirm `C:\msys64\ucrt64\bin` is in your Windows PATH (Step 4) and restart Explorer/VS Code.
- **If sharing an `.exe` with someone else:** Copy the required DLLs from `C:\msys64\ucrt64\bin` into the same folder as your `.exe`, or link statically (`-static`) when preparing a release build.

### `fatal error: raylib.h: No such file or directory`
- Make sure you opened **MSYS2 UCRT64** (not `MSYS2 MSYS` or `MSYS2 MINGW64`).
- Re-run `pacman -S --needed mingw-w64-ucrt-x86_64-raylib` in **MSYS2 UCRT64** and verify the file exists at `C:\msys64\ucrt64\include\raylib.h`.
