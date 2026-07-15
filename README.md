# simple_car_game

A small free-roam car demo built with **C++**, **OpenGL** (fixed-function), **GLU**, and **freeglut**.

Originally a two-month school project for Visual Studio 2008 / Windows. It now builds with **CMake** on **Linux** and **Windows**.

## Controls

| Key | Action |
|-----|--------|
| ↑ / ↓ | Speed up / slow down |
| ← / → | Steer (while moving) |
| Space | Brake (speed = 0) |
| `k` | Toggle chase / top-down camera |
| `+` / `-` | Lower / raise camera |
| Esc | Quit |

## Dependencies

### Linux (Debian/Ubuntu)

```bash
sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev
```

### Windows

Install a C++ toolchain (MSVC or MinGW) and CMake, plus freeglut + OpenGL.

**Recommended:** [vcpkg](https://vcpkg.io/)

```bat
vcpkg install freeglut:x64-windows
```

Then pass the vcpkg toolchain file to CMake (see below).

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Run:

```bash
./build/car_game
```

On Windows (MSVC multi-config):

```bat
cmake -B build -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
build\Release\car_game.exe
```

## Project layout

```
CMakeLists.txt          Cross-platform build
src/main.cpp            Game source
.github/workflows/ci.yml  Ubuntu + Windows CI
```

## Design notes

- **No Visual Studio project files** — CMake generates Makefiles, Ninja, or VS solutions as needed.
- **Portable headers** — `#include <GL/glut.h>` (freeglut / system GLUT).
- **GLU quadric** is created only after `glutCreateWindow` (valid GL context).
- **Movement is delta-time based**, so speed feels similar at different frame rates.
- Still uses the classic fixed-function pipeline (immediate mode / GLUT solids). A GLFW + core-profile + shader port is a separate project, not required to run on Linux.

## License

See [LICENSE](LICENSE).
