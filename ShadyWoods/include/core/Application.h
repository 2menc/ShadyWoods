#pragma once

struct GLFWwindow;

// Owns the window, the subsystems and the main loop.
// Once implemented, main() becomes:
//     Application app;
//     return app.run();
// Planned members (moved from main.cpp): Scene, GeometryLibrary, Renderer,
// LightingSystem, Camera, World, GuiLayer, InputController,
// PlayerController, FreeCameraController, ViewportManager, Picker.
class Application {
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Initializes everything, runs the main loop and returns the exit code.
    int run();

    // Restores the initial state of the visit (project requirement 7.4).
    void resetVisit();

private:
    bool initWindow(int width, int height, const char* title);
    void initScene();
    void processInput(float dt);
    void update(float dt);
    void render();
    void shutdown();

    GLFWwindow* window_ = nullptr;
    double lastTime_ = 0.0;
};
