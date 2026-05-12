# Claw Machine 3D

A fully **3D claw machine arcade game** built with **C++ and OpenGL**, featuring a free-look camera, 3D-modeled plush toys loaded via Assimp, Phong lighting, and a complete state-machine-driven gameplay loop.


---

## About

This is a 3D evolution of the classic claw machine concept. The player inserts a virtual coin into a slot, controls a procedurally-rendered claw through a free-look camera, descends into the machine to grab one of three 3D toy models (a stuffed dog, a teddy bear, or an elephant), and guides it into the winning hole. The game features a full state machine, Phong lighting with specular highlights, texture toggling, transparency mode, and a blinking win-celebration lamp.

---

## Tech Stack

| Component | Technology |
|-----------|-----------|
| **Language** | C++17 |
| **Graphics API** | OpenGL 3.3 Core Profile |
| **Math Library** | GLM 1.0.2 |
| **3D Model Loading** | Assimp 3.0 |
| **Windowing & Input** | GLFW 3.4 |
| **OpenGL Extension Loading** | GLEW 2.2 |
| **Image Loading** | `stb_image.h` (single-header) |
| **Shaders** | GLSL (vertex + fragment, Phong lighting) |
| **Build System** | Visual Studio (MSVC, `.sln` / `.vcxproj`) |

---

## Project Structure

```
ClawMachine3D/
├── main.cpp              # Entry point, game loop, input callbacks, state transitions
├── ClawMachine.cpp/.h    # All draw calls: machine body, claw, lever, cursor, toys
├── GameLogic.cpp/.h      # Collision detection, raycasting, win/token checks
├── Model.h               # Assimp-based Model & Mesh classes (load + draw .obj files)
├── Name.cpp/.h           # Overlay sprite (author signature) rendered in 2D ortho space
├── Util.cpp/.h           # Shader compilation, texture/cursor loading utilities
│
├── basic.vert/.frag      # Main GLSL shader: MVP transforms + Phong lighting model
├── name.vert/.frag       # Separate shader for the 2D name overlay
│
├── res/
│   ├── dice1-6.png                        # Dice face textures
│   ├── slot.png / slot2.png               # Coin slot UI textures
│   ├── nadja2.png                         # Author signature sprite
│   ├── model/   → stuffed dog (.obj + .mtl + .jpg)
│   ├── model1/  → teddy bear (.obj + .mtl + baked texture)
│   └── model2/  → elephant toy (.obj + .mtl + .jpg)
│
├── Sablon.sln            # Visual Studio solution
├── Sablon.vcxproj        # Visual Studio project
└── packages.config       # NuGet packages (Assimp, GLEW, GLFW, GLM)
```

---

## Gameplay

### Flow

1. **IDLE** — The machine is waiting. The lamp is off, the claw is closed.
2. **Insert coin** — Aim the camera at the coin slot and press `E`. The game activates (`PLAYING` state), the lamp turns blue, and the claw opens.
3. **Move the claw** — Use `W/A/S/D` to reposition the claw horizontally.
4. **Drop** — Press `SPACE` (`CLAW_DESCENDING`). The claw descends at a fixed speed.
5. **Grab** — If the claw reaches a toy (3D distance check), it grabs it (`TOY_GRABBED`), closes, and rises back up (`CLAW_ASCENDING`).
6. **Release** — The toy is dropped. If it lands in the winning hole (`TOY_FALLING` → `TOY_WON`), the lamp starts blinking.
7. **Collect** — Aim at the won toy and click to collect it (`GAME_OVER` → reset).

### Toys
Three 3D models loaded via Assimp:
-  **Stuffed dog** (`model/`) — diffuse texture `.jpg`
-  **Teddy bear** (`model1/`) — baked texture `.png`  
-  **Elephant** (`model2/`) — diffuse texture `.jpg`

---

## Core Systems

### State Machine (`MachineState`)

```
IDLE → PLAYING → CLAW_DESCENDING → CLAW_ASCENDING
                       ↓
                  TOY_GRABBED → TOY_FALLING → TOY_WON → GAME_OVER → IDLE
```

All state transitions are driven by input events and per-frame physics checks in the main game loop.

### Claw Rendering

The claw is built procedurally from `drawPart()` calls (each part is a scaled cube drawn with `GL_TRIANGLE_FAN`). The `clawOpenAmount` float (`0.0` = closed, `1.0` = open) drives finger spread, with connector pieces that scale proportionally — giving a smooth open/close animation.

### Camera

Free-look FPS camera controlled by mouse movement (`mouse_callback`). Yaw/pitch are clamped to ±90°. Scroll wheel controls FOV (1°–45°). The game checks camera position and look direction to determine valid interaction zones (must be in front of the machine and looking toward it).

### Collision & Raycasting (`GameLogic.cpp`)

- **Claw ↔ Toy**: 3D Euclidean distance threshold check (`checkClawToyCollision`)
- **Toy ↔ Hole**: AABB check on X/Z axes plus Y-depth check (`checkToyInHole`)
- **Camera raycast ↔ Toy**: dot-product alignment + distance range check (`raycastToToy`) — used for clicking grabbed toys
- **Token ↔ Slot**: computes token world position from camera position + front vector, checks distance to slot (`isTokenOnSlot`)

### Lighting

The fragment shader (`basic.frag`) implements the full **Phong model**:
- **Ambient** — constant 50% contribution from light color
- **Diffuse** — Lambertian dot product with light direction
- **Specular** — Blinn-style reflection with shininess exponent 32

Light position, color, and intensity are passed as uniforms. Works on both solid colors and textured meshes.

### 3D Model Loading (`Model.h`)

A self-contained Assimp wrapper with `Model` and `Mesh` classes. Each mesh stores `Vertex` structs (position + normal + UV), uploads to GPU on load, and renders via indexed `GL_TRIANGLES`. Textures are loaded from the material's diffuse map and bound per draw call.

### Debug Toggles (runtime keys)

| Key | Action |
|-----|--------|
| `G` | Toggle texture mode on/off |
| `T` | Toggle transparency/alpha blending |
| `ESC` | Quit |

---

## Getting Started

### Prerequisites

- Windows (MSVC toolchain)
- [Visual Studio 2022](https://visualstudio.microsoft.com/) with **Desktop development with C++**
- NuGet packages restore automatically from `packages.config`:
  - `Assimp 3.0.0` + `Assimp.redist 3.0.0`
  - `glew-2.2.0`
  - `glfw 3.4.0`
  - `glm 1.0.2`

### Build & Run

1. Open `Sablon.sln` in Visual Studio
2. Allow NuGet to restore all packages
3. Set configuration to **Debug** or **Release**
4. Press **F5** to build and launch

The window opens at **1000×1000** pixels.

---

## Key World Coordinates

| Object | Position (x, y, z) |
|--------|-------------------|
| Claw start | (0.0, 0.8, 0.0) |
| Toy 1 (dog) | (-0.4, -0.18, 0.0) |
| Toy 2 (bear) | (0.0, -0.18, 0.0) |
| Winning hole | x: 0.4–0.7, z: 0.2–2.0 |
| Coin slot | (-0.4, -0.5, 0.81) |

---

## Differences from the 2D Version

| Feature | 2D Version | 3D Version |
|---------|-----------|-----------|
| Rendering | 2D sprites (PNG textures) | 3D geometry + Assimp `.obj` models |
| Camera | Fixed orthographic | Free-look FPS (mouse-controlled) |
| Lighting | None | Full Phong (ambient + diffuse + specular) |
| Toy models | SpongeBob & Patrick sprites | Stuffed dog, teddy bear, elephant |
| Collision | Circle/ellipse math | 3D distance + AABB + raycast |
| State machine | Implicit (bool flags) | Explicit `enum class MachineState` |
| Coin insert | Automatic | Player must aim & interact with slot |
| Dependencies | GLEW, GLFW | GLEW, GLFW, GLM, Assimp |

---

## License

Created as a university assignment. All 3D models and textures in `res/` are used for educational purposes.
