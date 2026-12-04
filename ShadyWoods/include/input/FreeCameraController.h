#pragma once

struct GLFWwindow;
class Camera;

// Free camera (fly / noclip) mode: moves the camera directly, ignoring the
// player, gravity and collisions. Used to inspect the scene from above.
//  - mouse (captured) or right-drag / arrows (menu open) -> look
//  - WASD -> horizontal movement, Q/E -> up / down, SHIFT -> faster
class FreeCameraController {
public:
    // 'cursorCaptured' selects mouse look (play mode) or right-drag look (menu mode).
    void update(GLFWwindow* window, Camera& camera, float dt, bool cursorCaptured);

    // Call when the cursor is captured again, to avoid a jump of the view.
    void resetMouse() { firstMouse_ = true; }

    float flySpeed = 9.0f;           // world units per second
    float runMultiplier = 2.0f;
    float mouseSensitivity = 0.10f;  // degrees per pixel

private:
    bool firstMouse_ = true;
    double lastX_ = 0.0;
    double lastY_ = 0.0;
    bool rightDown_ = false;
};
