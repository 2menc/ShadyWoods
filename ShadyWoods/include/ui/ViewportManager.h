#pragma once

#include "scene/Camera.h"
#include "input/Picker.h"
#include <array>
#include <glm/glm.hpp>

struct GLFWwindow;
class Scene;
class Renderer;

// A portion of the framebuffer in OpenGL pixels (origin at the bottom left).
struct ViewRegion {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int kind = 3; // 0 = front, 1 = top, 2 = side, 3 = perspective
};

// Data used to move an object in the view under the mouse.
struct MouseRegionRay {
    Camera camera;
    PickingRay ray;
    int kind = 3;
};

class ViewportManager {
public:
    bool fourViews() const { return fourViews_; }

    // F5: toggles between a single view and four views.
    // When the four views are enabled, the scene is measured (bounding box).
    // The main camera is not changed.
    void toggleFourViews(const Scene& scene);

    // In F5 mode the perspective view has its own editable camera.
    void orbitPerspective(float horizontal, float vertical);
    void movePerspective(float forward, float right, float vertical);

    // Pans an orthographic view along its screen axes.
    // The movement is expressed in mouse pixels, not in 3D coordinates.
    void panOrthographic(int kind, float dx, float dy, int viewportHeight,
                         int viewportWidth);

    // Finds the view under the cursor. -1 if outside the framebuffer.
    int regionAtCursor(GLFWwindow* window, double x, double y) const;

    // Renders the scene with one or four viewports.
    void draw(const Scene& scene, Renderer& renderer,
              const Camera& camera, int width, int height,
              bool wireframe, bool showAnchor, int selected,
              int hovered = -1, int selectedPart = -1) const;

    // Picking and dragging use EXACTLY the same cameras and
    // projections used for rendering.
    bool cursorRay(GLFWwindow* window, const Camera& camera,
                   double cursorX, double cursorY,
                   MouseRegionRay& result) const;

    int pickAtCursor(GLFWwindow* window, const Scene& scene,
                     const Camera& camera, const Picker& picker,
                     double cursorX, double cursorY) const;

private:
    bool fourViews_ = false; // At startup: a single perspective view.

    // Scene bounding box, computed when F5 is pressed.
    bool hasBounds_ = false;
    glm::vec3 boundsMin_{0.0f};
    glm::vec3 boundsMax_{0.0f};
    glm::vec3 sceneCenter_{0.0f};

    // Full bounding box: used only for distances and the far plane.
    // Objects excluded from auto-fit must still be renderable.
    glm::vec3 fullBoundsMin_{0.0f};
    glm::vec3 fullBoundsMax_{0.0f};

    // Navigation state of the FOUR views, independent of the single camera.
    Camera perspectiveFourCamera_;
    std::array<glm::vec3, 3> orthoCenters_{};

    void updateSceneBounds(const Scene& scene);
    std::array<glm::vec3, 8> boundsCorners() const;

    // Initial orthographic extent: changes only with the bounding box.
    float orthoHalfHeight(int kind, int width, int height) const;

    // Camera and projection for each of the four views.
    Camera cameraForRegion(const Camera& mainCamera, int kind,
                           int width, int height) const;
    glm::mat4 projectionForRegion(const Camera& viewCamera,
                                   int kind, int width, int height) const;

    static std::array<ViewRegion, 4> makeFourRegions(int width, int height);
    static const char* regionName(int kind);

    // From GLFW coordinates to local coordinates of the viewport under the cursor.
    bool findMouseRegion(GLFWwindow* window, double cursorX, double cursorY,
                         ViewRegion& region, int& localX, int& localY) const;
};
