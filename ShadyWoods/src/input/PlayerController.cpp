#include "input/PlayerController.h"

// No OpenGL header from GLFW: the project loads OpenGL through glad.
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "scene/Camera.h"
#include "world/Player.h"

void PlayerController::update(GLFWwindow* window, Camera& camera, Player& player,
                              float gravityMagnitude, float dt) {
    // TODO: mouse delta -> camera.rotateFirstPerson();
    //       WASD -> normalized direction rotated by the camera yaw, times
    //       player.settings.walkSpeed (x runMultiplier with SHIFT) -> setMoveVelocity();
    //       SPACE edge -> player.jump(gravityMagnitude).
    //       (Logic currently in InputController::update, walk branch.)
    (void)window; (void)camera; (void)player; (void)gravityMagnitude; (void)dt;
}

void PlayerController::syncCamera(Camera& camera, const Player& player) {
    // TODO: camera.position = player.eyePosition() and refresh the target
    //       from the current yaw / pitch.
    (void)camera; (void)player;
}
