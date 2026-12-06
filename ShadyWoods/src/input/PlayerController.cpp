#include "input/PlayerController.h"

// No OpenGL header from GLFW: the project loads OpenGL through glad.
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "scene/Camera.h"
#include "world/Player.h"
#include <cmath> 
#include <glm/glm.hpp>

void PlayerController::update(GLFWwindow* window, Camera& camera, Player& player,
                              float gravityMagnitude, float dt) {
    (void)dt;

    glm::vec2 input(0.0f);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) input.y += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) input.y -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) input.x += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) input.x -= 1.0f;
    if (glm::length(input) > 0.0f) input = glm::normalize(input);  // diagonal not faster

    // 2. From camera space to world space (on the ground: x, z)
    const float yawRad = glm::radians(camera.yaw);
    const glm::vec2 forward(std::cos(yawRad), std::sin(yawRad));   // where the camera looks
    const glm::vec2 right(-forward.y, forward.x);                  // 90 degrees to the right

    // 3. Speed in m/s; SHIFT runs
    const bool running = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
    const float speed = player.settings.walkSpeed *
        (running ? player.settings.runMultiplier : 1.0f);
    player.setMoveVelocity((forward * input.y + right * input.x) * speed);

    // 4. SPACE: one jump per key press
    const bool jump = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
    if (jump && !previousJump_) player.jump(gravityMagnitude);
    previousJump_ = jump;
}

void PlayerController::syncCamera(Camera& camera, const Player& player) {
    camera.position = player.eyePosition();
    camera.target = camera.position + camera.front();
}
