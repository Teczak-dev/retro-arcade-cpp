# retro-arcade-cpp

A desktop collection of four classic logic games written in **C++17** using the **raylib** graphics library, featuring a persistent statistics and high-score system stored in **CSV** format without external parsing libraries.

Developed as an individual final project for the **Programming I** course (Computer Science, 1st Semester - Silesian University of Technology, Faculty of Applied Mathematics).

## Features

- **Main Menu & State Machine (`MenuManager`)** - smooth navigation between games and the statistics view (press `TAB` to return to the menu).
- **Persistent Statistics (`ScoreManager`)** - reads and writes game statistics to `data/scores.csv`, including input validation, error handling, and automatic default file creation if missing.
- **Tic Tac Toe (`STATE_TIC_TAC_TOE`)** - local 1v1 and 1vCPU modes with configurable board size (`3x3` / `5x5`) _(completed)_.
- **Minesweeper (`STATE_MINESWEEPER`)** - safe first-click mine generation, neighbor counting, and flood-fill reveal _(planned)_.
- **Battleships (`STATE_BATTLESHIPS`)** - 1v1 (with turn-transition screen) and 1vBot modes with adjacent-cell hunting strategy _(planned)_.
- **Mastermind (`STATE_MASTERMIND`)** - secret color-code deduction with exact and partial match evaluation _(in progress)_.

## Screenshots

|                  Main Menu                   |             Tic Tac Toe (3x3 / 5x5)              |
| :------------------------------------------: | :----------------------------------------------: |
| ![Main Menu](docs/screenshots/main_menu.png) | ![Tic Tac Toe](docs/screenshots/tic_tac_toe.png) |

## Requirements

- **Compiler:** Apple Clang (Xcode Command Line Tools), MSVC (Visual Studio 2022 / 2026), or MinGW-w64 with **C++17** support
- **Build System:** [Premake5](https://premake.github.io/) (bundled in `build/`)
- **Library:** [raylib](https://www.raylib.com/) (bundled in the repository build configuration)
- **Operating System:** macOS / Windows

## Project Structure

```
retro-arcade-cpp/
├── build/                        # Premake5 configuration and binaries
├── data/                         # Persistent application data (scores.csv)
├── docs/                         # Project documentation (PDF) and development notes (notes.md)
├── include/                      # Header files (.hpp)
├── src/                          # Source files (.cpp)
├── build.sh                      # macOS build script (Premake5 + Make)
├── run.sh                        # macOS build & run script
├── build-MinGW-W64.bat           # Windows MinGW-w64 Makefile generator
├── build-VisualStudio2022.bat    # Windows Visual Studio 2022 solution generator
├── build-VisualStudio2026.bat    # Windows Visual Studio 2026 solution generator
├── raylib.make                   # Generated Makefile for raylib
├── retro-arcade-cpp.make         # Generated Makefile for the main project
└── README.md
```

## Documentation

- **Project Documentation:** Available in the [`docs/`](./docs/) directory _(final university project report in PDF format, written in Polish)_.
- **Development Notes:** Technical notes and cross-platform troubleshooting logs are maintained in [`docs/notes.md`](./docs/notes.md) _(written in Polish)_.
- **Game Rules & Controls:** Detailed rules and keybindings for implemented games are available in [`docs/games-rules.md`](./docs/games-rules.md) _(written in Polish)_.

## Getting Started (Build & Run)

### 1. Clone the repository

```
git clone https://github.com/Teczak-dev/retro-arcade-cpp.git
cd retro-arcade-cpp
```

> **Note:** Make sure the working directory is set to the **root repository folder** (`retro-arcade-cpp/`) when running the binary so that the application can properly locate and update `data/scores.csv`.

### 2. macOS

The repository includes helper shell scripts (`build.sh` and `run.sh`) that automatically generate Makefiles via Premake5 and compile the project for Apple Silicon (`debug_arm64`).

1. **Grant execution permissions (first time only):**

   ```
   chmod +x build.sh run.sh
   ```

2. **Build and run the application:**

   ```
   ./run.sh
   ```

   _(If you only want to compile without launching the binary, run `./build.sh` - the executable will be placed in `bin/Debug/retro-arcade-cpp`)._

### 3. Windows (Visual Studio / MinGW-w64)

The repository includes batch scripts in the root directory to generate project files via `premake5.exe`:

1. **Generate the project files:**
   - **Visual Studio 2022:** Double-click **`build-VisualStudio2022.bat`** to generate the `.sln` solution.
   - **Visual Studio 2026:** Double-click **`build-VisualStudio2026.bat`** to generate the `.sln` solution.
   - **MinGW-w64:** Run **`build-MinGW-W64.bat`** to generate Makefiles, then compile using `mingw32-make`.

2. **Configure Working Directory in Visual Studio:**
   - Open the generated `.sln` file in Visual Studio.

3. **Build and run:**
   - Select `Debug` or `Release` configuration (`x64`) and press `F5` (or `Ctrl + F5`).

## CSV Data Format (`data/scores.csv`)

Statistics are saved in a semicolon-separated (`;`) text file:

```
game;played;wins;best_score;last_score
tic_tac_toe;0;0;0;0
minesweeper;0;0;0;0
battleships;0;0;0;0
mastermind;0;0;0;0
```

- `played` - total number of finished games
- `wins` - total number of victories
- `best_score` - best recorded score (highest points/wins or lowest time/attempts depending on the game)
- `last_score` - result of the most recently finished match

## Author

[**Mikołaj Sobczak**](https://github.com/Teczak-dev)

Silesian University of Technology - Faculty of Applied Mathematics, Computer Science (2026/2027)
