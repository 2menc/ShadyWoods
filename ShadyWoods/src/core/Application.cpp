#include "core/Application.h"

Application::Application() = default;

Application::~Application() {
    shutdown();
}

int Application::run() {
    // TODO: initWindow(); initScene(); loop { dt; processInput(dt); update(dt); render(); }
    //       (code currently in main.cpp).
    return 0;
}

void Application::resetVisit() {
    // TODO: world.reset(), camera back to the player's eyes, GUI selection cleared.
}

bool Application::initWindow(int width, int height, const char* title) {
    // TODO: GLFW hints (OpenGL 3.3 core), window creation, GLAD loading.
    (void)width; (void)height; (void)title;
    return false;
}

void Application::initScene() {
    // TODO: GeometryLibrary::createDefault(scene); world.build(scene, geometries); lights.
}

void Application::processInput(float dt) {
    // TODO: InputController (TAB / ESC / picking), then PlayerController or
    //       FreeCameraController depending on the free camera option.
    (void)dt;
}

void Application::update(float dt) {
    // TODO: world.update(dt); lighting.updateFollowers(camera);
    //       PlayerController::syncCamera() when not in free camera.
    (void)dt;
}

void Application::render() {
    // TODO: GUI frame, clear, lighting.upload(shader), viewportManager.draw(...), swap buffers.
}

void Application::shutdown() {
    // TODO: destroy the window and terminate GLFW (only if initWindow succeeded).
}
