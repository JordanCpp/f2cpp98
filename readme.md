# Fallout 2 Engine Reimplementation

A clean-room reimplementation of the **Fallout 2** game engine, written from scratch in classic **C++98** using **SDL2**.

<p align="center">
  <img src="screenshots/klamath.jpg" width="49%" alt="Klamath Town Map Rendering" />
  <img src="screenshots/klamath1.jpg" width="49%" alt="Klamath Town Map Rendering 2" />
</p>

## About the Project

The primary goal of this project is to provide a clean, readable, and easily modifiable architecture for a classic isometric RPG without relying on overly complex modern language features or heavy third-party frameworks.

### Key Architectural Highlights
* **Strict C++98:** The codebase adheres to the C++98 standard, ensuring straightforward code, predictable resource management (RAII), and easy compilation across virtually any compiler or platform (including retro hardware and niche operating systems).
* **Isolated Platform Layer (`Media`):** All SDL2 dependencies (window management, rendering, textures, fonts, and event polling) are encapsulated within an independent `Media` namespace. The core game logic and asset parsers (`Fallout`) have no direct dependency on SDL2 headers, making it simple to port the engine to other graphics backends and extend its features.
* **Native Asset Support:** Directly reads original Fallout 2 game data from archives and unpacked directories.

---

## Current Progress

- [x] **`Media` Module (SDL2 Abstraction Layer):**
  - Window management (`Window`), hardware-accelerated renderer (`Render`), and event loop (`EventManager`).
  - Texture creation (`Texture`), color handling (`Color`), and font/text caching (`FontManager`, `TextManager`).
- [x] **Virtual File System (VFS):**
  - Streaming `.DAT` archive header parser (`DatReader`).
  - Resource manager (`DatManager`) supporting `zlib` decompression, case-insensitive path resolution, and local `data/` directory priority over `master.dat` and `critter.dat`.
- [x] **Fallout 2 Graphics & Asset Parsers:**
  - 6-bit VGA palette loader `color.pal` (`PalReader`) with conversion to 8-bit RGBA.
  - `.FRM` sprite parser (`FrmReader`) supporting multi-directional sprites and animation frames.
  - Sprite caching manager (`SpriteManager`) and Frame ID resolver (`FrmIdResolver`).
  - Resource list `.LST` parser (`LstReader`) and prototype `.PRO` loader (`ProtoManager`).
- [x] **Maps & Isometric Rendering:**
  - `.MAP` file parser (`MapReader`): headers, elevations (0–2), `100×100` tile grids (floor and roof layers), script skipping, and map objects (walls, scenery, doors, items, critters, and inventories).
  - Isometric camera (`MapView`) with frustum culling, depth sorting (Z-order), and keyboard/edge-mouse scrolling.
- [ ] **In Progress / Planned:**
  - Sprite and map tile animations.
  - Screen-to-hex coordinate conversion (`ScreenToHex`) and interactive hex cursor.
  - A* pathfinding and character movement.
  - Virtual machine for executing original `.INT` scripts.

---

## Building & Running

### Dependencies
* Any **C++98**-compliant compiler (GCC, Clang, MSVC)
* **CMake** (3.10 or later)
* **SDL2**
* **SDL2_ttf**
* **zlib** (for decompressing packed entries inside `.DAT` archives)
* **OpenGL 1.2** *(optional, only required when building with `RenderGL1`)*

### Building with CMake

The engine supports three interchangeable rendering backends selected at configure time via `-DRENDER_BACKEND=<Backend>`:

| Backend | Description | Extra Dependencies |
| :--- | :--- | :--- |
| `RenderSDL` *(default)* | Hardware-accelerated 2D rendering via `SDL_Renderer` | None |
| `RenderGL1` | Legacy fixed-function **OpenGL 1.2** pipeline (`glBegin`/`glEnd`) | OpenGL (`opengl32` / `libGL`) |
| `RenderSoft` | Pure CPU software rasterizer writing directly to the window surface | None |

```bash
# Default build (SDL2 Renderer)
cmake -B build
cmake --build build

# OpenGL 1.2 backend
cmake -B build -DRENDER_BACKEND=RenderGL1
cmake --build build

# Pure Software backend
cmake -B build -DRENDER_BACKEND=RenderSoft
cmake --build build
```

### Running
To run the engine, you need the original **Fallout 2** data files. Place the following in the working directory next to the executable:
* `master.dat`
* `critter.dat`
* `data/` directory (optional, for unpacked assets or mods)

---

## License

This project is licensed under the **GNU General Public License v3.0 or later (GPL-3.0-or-later)**.  
Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp).
