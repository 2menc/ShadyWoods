# ShadyWoods 🌲

> **University Project** developed for the **Computer Graphics** course @ UNIBO.

**ShadyWoods** is an interactive 3D world and rendering engine built in **C++** and **OpenGL**. The project implements a modular graphics pipeline from scratch, combining custom GLSL shaders, procedural world generation, 3D model loading, collision detection, and real-time debug/UI controls.

## Key Features
* **Custom Rendering Pipeline:** Built on OpenGL with GLAD and GLFW, featuring custom vertex and fragment shaders, dynamic lighting and cubemap skyboxes.
* **Procedural World Generation:** Terrain heightmaps and forest distribution generated via Perlin Noise .
* **3D Assets & Geometry:** Procedural shape generation alongside external 3D model importing via Assimp.
* **Physics & Interaction:** AABB/collider-based collision world , object picking), and switchable player/free-camera controllers.
* **Real-Time UI:** Integrated Dear ImGui interface for inspecting and tuning scene parameters at runtime.

## Tech Stack
* **Language and IDE:** C++, Visual Studio
* **Graphics and UI:** OpenGL, GLSL, GLFW, GLAD, Dear ImGui
* **Asset Loading and Math:** Assimp, `stb_image`, Perlin Noise
