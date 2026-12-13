# ShadyWoods - commands and build

Night forest explored in first person: terrain, procedural trees, a wooden shed (OBJ) with a table inside, fences along the border (OBJ), moon + lantern lights and a cubemap sky.

## Requirements

- Windows 10/11, Visual Studio 2022 (toolset v143) with "Desktop development with C++"
- GPU with OpenGL 3.3 core
- configuration x64 (Debug or Release)

All the libraries are already inside the repository, nothing to install:

| Library | Version | Where | License |
|---|---|---|---|
| GLFW | 3.4 | `dependencies_GL_GLFW/include/GLFW`, `lib/glfw3.lib` | zlib/libpng |
| GLAD | OpenGL 3.3 core | `dependencies_GL_GLFW/glad.c`, `include/glad` | MIT |
| Dear ImGui | 1.91.5 | `dependencies_GL_GLFW/ImGui` | MIT |
| GLM | 1.0.3 | NuGet package (`packages/glm.1.0.3`) | MIT |
| Assimp | vc142 | `dependencies_GL_GLFW/include/assimp`, `lib`, `bin` (dll) | BSD 3-clause |
| stb_image | - | `dependencies_GL_GLFW/include/stb_image.h` | MIT / public domain |
| PerlinNoise | Ryo Suzuki | `dependencies_GL_GLFW/include/PerlinNoise.hpp` | MIT |

## Build and run

1. open `ShadyWoods.sln` with Visual Studio 2022
2. if GLM is missing: right click on the solution -> "Restore NuGet Packages"
3. choose x64 and press F5

The post build step copies the Assimp dll next to the exe.
Shaders, models and textures are loaded with relative paths (`shaders/`, `models/`, `textures/`), so the working directory must be the `ShadyWoods/` project folder (the default when starting from Visual Studio). If you start the exe by hand, start it from that folder.

If a shader is missing or does not compile the program writes the error on the console and closes. If a model or a texture is missing it writes the error and goes on without it (the skybox uses a plain color).

## Commands

The program starts in play mode with the mouse captured.

| Key | Action |
|---|---|
| Mouse | look around (still works when the player is blocked by an obstacle) |
| W A S D | walk forward / left / back / right |
| SHIFT | run |
| SPACE | jump |
| R | reset the visit (player back to the start, start orientation) |
| TAB | open / close the settings menu (cursor released) |
| ESC | quit |

In the menu, with "Free camera (fly)" checked:

| Key | Action |
|---|---|
| W A S D | move |
| Q / E | up / down |
| arrows or right mouse drag | rotate the view |

The free camera is only for debugging: it does NOT collide with the obstacles. For the demo of the collisions keep it unchecked.

Clicking an object in menu mode selects it and opens the "Objects" tab (parts and transforms) and "Materials" tab.

## Rendering controls (menu, "Scene" tab)

- **Skybox**: cubemap on / off (on by default)
- **Moon direction**: direction of the moon (directional light, so it has a direction and not a position); the visible disc moves with it
- **Lights**: checkbox to turn each light on / off
  - **Lantern**: "Follow camera" checked = the lantern stays in the player's hand. Unchecked = three sliders **X, Y, Z** move the lantern in the world
- **Specular model**: Phong / Blinn-Phong
- **Shading mode**: Flat / Gouraud / Phong, applied to every object
- **Reset visit**: same as R
- Wireframe, background color, mouse sensitivity

"Materials" tab (selected object): lighting on/off, shading mode of the single part, diffuse and specular color, shininess, UV tiling, texture on/off.

## What to look at for each requirement

- **collisions**: walk into the shed walls (enter from the door on the front), the table inside it, the tree trunks and the fences. Walking diagonally against a wall the player slides along it, in the corners it stops
- **compound object**: the table (top, 4 legs and a ball, each with its own local transform and material) and the trees
- **Flat / Gouraud / Phong**: change "Shading mode" and look at the round trees and the ball on the table with the lantern close
- **Phong / Blinn-Phong**: look at the blue ball on the table (shininess 96) with the lantern, then switch "Specular model": with Blinn-Phong the highlight is bigger and softer
- **two lights**: turn off the lantern or the moon to see the contribution of the other one
- **textures and UV tiling**: walls, floor and roof of the shed (the UVs of `shed.obj` go up to 4.5, the texture is repeated with `GL_REPEAT`); the moon
- **skybox**: walk, the sky does not move with the camera and stays behind every object
- **OBJ**: shed (with textures) and fences (colors from `fence.mtl`, the model is loaded once and the other fences reuse its geometries)

## Implementation notes

- **Collision**: obstacles are axis-aligned boxes (AABB) computed from the bounds of their geometry transformed in world space (shed: one box for each wall piece so the door stays free; trees: only the trunk). The player is a vertical cylinder (radius 0.35, height 1.8). Every frame the desired movement is split in small steps (half the radius) and each step is tried first on X and then on Z: if the cylinder would intersect a box that axis is cancelled.
- **Camera**: yaw / pitch angles, view matrix with `lookAt(position, position + front, up)`, perspective projection (fov 90, near 0.1, far 600) with the aspect ratio read every frame from the framebuffer. The movement uses the time between frames (fixed physics step of the PhysicsWorld). The eyes are 1.7 above the feet; gravity keeps the feet on the ground.
- **Flat shading**: the lighting is computed per fragment, but with the face normal (cross product of `dFdx` and `dFdy` of the world position), so the color is not constant on the triangle when there is a point light.
- **Gouraud**: lights computed in the vertex shader, the diffuse and specular sums are interpolated.
- **Phong shading**: normal interpolated and normalized again in the fragment shader.
- **Normals**: transformed with the normal matrix `transpose(inverse(mat3(model)))`, correct also with non uniform scale (tree trunks, table legs).

## Assets

| File | Source |
|---|---|
| `models/shed.obj`, `models/fence.obj` (+ .mtl) | TODO |
| `textures/shed/*.png` | TODO |
| `textures/moon.png` | TODO |
| `textures/skybox/*` | TODO |
