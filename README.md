

# FUHtris


https://github.com/user-attachments/assets/f5e76290-0bcb-4a6d-abca-551ec9993210



FUHtris is a C/OpenGL remake of NES Tetris. It recreates the A-Type gameplay loop with selectable starting levels, NES-style scoring, sound effects, textured graphics, a next-piece preview, statistics, and (pretty rough) animated score screens.

## Features

- NES-inspired A-Type gameplay
- Starting-level selection from 0 to 19
- Single, double, triple, and FUHTRIS line-clear scoring
- Increasing drop speed as the level advances
- Piece statistics and next-piece preview
- Sound effects for movement, rotation, placement, line clears, and game over
- Animated end-of-game score screens

## Requirements

- CMake 3.30 or newer
- A C11-compatible compiler
- An OpenGL 3.3 Core Profile implementation
- GLFW, GLAD, stb_image, and miniaudio

The CMake project currently expects the third-party dependencies to be
available in the following paths:

```text
external/
├── glfw/
├── glad/
├── stb_image/
└── miniaudio/
```

These dependencies are not included in this repository. Add them before configuring the project, or update `CMakeLists.txt` to use your platform's installed packages.

## Build and run

From the repository root:

```sh
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/fuhtris
```

On macOS, the executable may need to be launched from the repository root so
that the bundled shaders and resources can be found.

## Controls

### Level selection

| Key        | Action                                  |
| ---------- | --------------------------------------- |
| Arrow keys | Move the level cursor                   |
| Enter      | Start at the selected level             |
| X + Enter  | Start in the higher level range (10–19) |

### Gameplay

| Key          | Action                   |
| ------------ | ------------------------ |
| Left / Right | Move the current piece   |
| Down         | Soft drop                |
| X            | Rotate clockwise         |
| Z            | Rotate counter-clockwise |

Press **Enter** on the score screen to continue.

## Project layout

```text
src/
├── gfx/             OpenGL buffers, textures, shaders, and rendering
├── globalelements/  Shared backdrop and text rendering
├── logic/           Grid, pieces, randomization, levels, and scoring
├── scenes/          Level selection, gameplay, and score screens
├── sfx/             Audio initialization and sound effects
└── main.c           Window, renderer, audio, and scene lifecycle
```

Game resources live under [`src/resources`](src/resources), while shader
sources are in [`src/gfx/shaders`](src/gfx/shaders).
