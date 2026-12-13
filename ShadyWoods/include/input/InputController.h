#pragma once

#include <glm/glm.hpp>

struct GLFWwindow;
class Camera;
class Scene;
class GuiLayer;
class Picker;
class ViewportManager;

// Handles user interaction; it does not own Scene, Camera or GuiLayer.
// main() handles the OpenGL loop and the scene construction.
//
// Two modes, toggled with TAB:
//  - PLAY mode (default): the mouse is captured like in a first-person game.
//    Mouse = look around, WASD = walk, SHIFT = run. The GUI is hidden.
//  - MENU mode: the cursor is released, the ImGui panel is shown and the
//    camera stays still. Clicking an object in the scene selects it.
class InputController {
public:
    void update(GLFWwindow* window, Camera& camera, Scene& scene,
                GuiLayer& gui, const Picker& picker,
                ViewportManager& viewportManager, float dt);

    // After update() and before drawing the viewports:
    // applies the pending selection and returns the Object under the mouse.
    int updateSelectionAndHover(GLFWwindow* window, Scene& scene,
                                Camera& camera, GuiLayer& gui,
                                const Picker& picker,
                                ViewportManager& viewportManager);

    // Overlay with the name of the Object under the pointer.
    static void drawHoveredLabel(const Scene& scene, int hoveredIndex);

    // True while the ImGui menu is open (cursor released).
    bool menuMode() const { return state_.menuMode; }

    // Tunable navigation parameters (editable from the GUI).
    float mouseSensitivity = 0.10f; // degrees per pixel
    // Free camera (fly mode): no fixed eye height, Q/E move up/down.
    // Unchecked: the observer walks on the floor at camera.eyeHeight.
    bool freeCamera = false;
    float flySpeed = 9.0f;          // world units per second in fly mode
    float flyRunMultiplier = 2.0f;    // speed factor while SHIFT is held in fly mode

    // Set by R (or by the GUI button): main() puts the visit back to the start.
    bool resetRequested = false;

private:
    void setMenuMode(GLFWwindow* window, bool enabled);
    void updateMenuMouse(GLFWwindow* window);
    // Fly movement shared by play mode and menu mode (free camera).
    void updateFlyMovement(GLFWwindow* window, Camera& camera, float dt);
    // Menu mode + free camera: arrows or right-drag rotate the view.
    void updateMenuLook(GLFWwindow* window, Camera& camera, float dt);

    struct InputState {
        bool initialized = false;
        bool menuMode = false;
        bool previousTab = false;
        bool previousEscape = false;
        bool previousReset = false;
        // Mouse look: last cursor position, reset when entering play mode
        // so that the first frame does not produce a large jump.
        bool firstMouse = true;
        double lastX = 0.0;
        double lastY = 0.0;
        // Menu mode: short click = pick an object.
        bool mouseDown = false;
        bool canPick = false;
        bool pickPending = false;
        double pressedX = 0.0, pressedY = 0.0;
        double pickX = 0.0, pickY = 0.0;
        // Menu mode: right mouse button drag to look around.
        bool rightDown = false;
        double rightLastX = 0.0, rightLastY = 0.0;
    };

    InputState state_;
};
