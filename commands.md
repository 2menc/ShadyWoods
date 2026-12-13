# ShadyWoods - commands and build

Night forest explored in first person: terrain, procedural trees, a wooden shed (OBJ) with a table inside, fences along the border (OBJ), moon + lantern lights and a cubemap sky.

## Requirements

- Windows 10/11, Visual Studio 2022 (toolset v143) with "Desktop development with C++"
- GPU with OpenGL 3.3 core
- configuration x64 (Debug or Release)

All the libraries are already inside the repository, nothing to install:

| Library | Version | Where | License |
|---|---|---|---|
| GLFW | 3.4 | 
| GLAD | OpenGL 3.3 core |
| Dear ImGui | 1.91.5 | 
| GLM | 1.0.3 | 
| stb_image | - | 
| PerlinNoise | Ryo Suzuki | `dependencies_GL_GLFW/include/PerlinNoise.hpp` | MIT |

## Commands

| Key | Action |
|---|---|
| Mouse | look around (still works when the player is blocked by an obstacle) |
| W A S D | walk forward / left / back / right |
| SHIFT | run |
| SPACE | jump |
| R | reset (player back to the start, start orientation) |
| TAB | open / close the settings menu (cursor released) |
| ESC | quit |

In the menu, with "Free camera (fly)" checked:

| Key | Action |
|---|---|
| W A S D | move |
| Q / E | up / down |
| arrows or right mouse drag | rotate the view |

The free camera is only for debugging: it does NOT collide with the obstacles. For the demo of the collisions keep it unchecked.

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