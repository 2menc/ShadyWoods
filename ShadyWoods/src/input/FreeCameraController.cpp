#include "input/FreeCameraController.h"

// No OpenGL header from GLFW: the project loads OpenGL through glad.
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "scene/Camera.h"

void FreeCameraController::update(GLFWwindow* window, Camera& camera, float dt,
                                  bool cursorCaptured) {
    // TODO: look with the mouse delta (captured) or right-drag / arrows (menu);
    //       WASD + Q/E -> camera.moveFreeLook(...) scaled by flySpeed * dt.
    //       (Logic currently in InputController::updateFlyMovement / updateMenuLook.)
    (void)window; (void)camera; (void)dt; (void)cursorCaptured;
}
