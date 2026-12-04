#pragma once

struct GLFWwindow;
class Camera;
class Player;

// Walk mode: turns keyboard and mouse into player commands.
//  - mouse         -> camera yaw / pitch
//  - WASD (+SHIFT) -> Player::setMoveVelocity, relative to the camera yaw
//  - SPACE         -> Player::jump
// The camera then follows the player's eyes. It reads input only:
// physics and collisions are handled by World.
class PlayerController {
public:
    void update(GLFWwindow* window, Camera& camera, Player& player,
                float gravityMagnitude, float dt);

    // Places the camera at the player's eye position.
    static void syncCamera(Camera& camera, const Player& player);

    // Call when the cursor is captured again, to avoid a jump of the view.
    void resetMouse() { firstMouse_ = true; }

    float mouseSensitivity = 0.10f;   // degrees per pixel

private:
    bool firstMouse_ = true;
    double lastX_ = 0.0;
    double lastY_ = 0.0;
    bool previousJump_ = false;
};
