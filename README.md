# Typing Speed Game (C + Raylib)

Typing Speed Game is a desktop application written in **C11** using **Raylib**.
The player types random prompts as quickly and accurately as possible before the timer ends.

## Features

- Main menu with Start Game and Exit
- Difficulty selection: Easy, Medium, Hard
- Random words/sentences based on difficulty
- Real-time typing input
- Countdown timer system
- Score calculation:
  - Words per minute (WPM)
  - Error count
  - Accuracy percentage
- End screen with final statistics
- Replay, back to menu, or exit options
- High score (best WPM) saved to file (`highscore.txt`)
- Built-in sound effects (submit and result) generated in code
- Simple background and title animations

## Project Structure

```text
typing-speed-game/
  src/
    main.c      # App loop and screen flow
    game.h      # Game session and statistics declarations
    game.c      # Timer, typing state, and scoring logic
    ui.h        # UI action structures and draw API
    ui.c        # Menu/game/result rendering and button handling
    audio.h     # Audio module declarations
    audio.c     # Procedural sound generation and playback
    utils.h     # Difficulty enum and helper declarations
    utils.c     # Prompt data, scoring formulas, and high score I/O
  Makefile      # Cross-platform Make build
  build.bat     # Windows MinGW build helper
  build.sh      # Linux/macOS build helper
  README.md
```

## Academic Constraints Checklist

- Language: C only (C11)
- Platform: Desktop app
- Graphics library: Raylib
- Modular architecture: multiple `.c/.h` files
- Memory management: no dynamic allocation used (`malloc/free` not required)
- Build files provided: `Makefile` + helper scripts

## How Scoring Works

- **Errors**: character mismatch count between typed input and target prompt
- **Correct characters**: matching characters in the same positions
- **WPM**:
  \[
  \text{WPM} = \frac{\text{correctChars}/5}{\text{elapsedSeconds}/60}
  \]
- **Accuracy**:
  \[
  \text{Accuracy} = \frac{\text{correctChars}}{\text{typedChars}} \times 100
  \]

## Compilation Instructions

### Option 1: Makefile (recommended)

From the project root:

```bash
make
```

Windows notes:
- The Makefile auto-detects bundled Raylib at `../zombie-survival-game/raylib-3.7/raylib-3.7.0_win32_mingw-w64`.
- If needed, you can force settings manually:

```bash
make RAYLIB_ROOT=../zombie-survival-game/raylib-3.7/raylib-3.7.0_win32_mingw-w64 RAYLIB_LIB=-lraylibdll
```

### Option 2: Windows helper script

```bat
build.bat
```

Notes:
- If you have Raylib installed in a custom path, define `RAYLIB_ROOT` before building.
- If `RAYLIB_ROOT` is not set, the script tries the bundled Raylib from:
  `../zombie-survival-game/raylib-3.7/raylib-3.7.0_win32_mingw-w64`

### Option 3: Linux/macOS helper script

```bash
sh build.sh
```

## Execution Instructions

After successful compilation:

- Linux/macOS with Makefile:

```bash
./typing_speed_game
```

- Windows with `build.bat`:

```bat
build\typing_speed_game.exe
```

## Controls

### Menu
- Mouse click: choose difficulty and buttons
- Keyboard:
  - `1`, `2`, `3` for difficulty
  - `Enter` to start
  - `Esc` to exit

### Gameplay
- Type text normally
- `Backspace` to remove characters
- `Enter` to submit current line

### Results
- Mouse click buttons or keyboard shortcuts:
  - `R` replay
  - `M` back to menu
  - `Esc` exit

## Notes for Beginners

- `main.c` controls the application screens.
- `game.c` contains the logic and scoring rules.
- `ui.c` only draws and handles button actions.
- `audio.c` generates and plays simple sound effects.
- `utils.c` contains reusable helper functions and prompt data.
