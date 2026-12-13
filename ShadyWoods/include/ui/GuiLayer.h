#pragma once
#include "scene/Scene.h"
#include "rendering/TextureLibrary.h"
#include "mesh/GeometryLibrary.h"
#include <array>
#include <string>
#include <glm/glm.hpp>

struct GLFWwindow;
class Renderer;
class InputController;
class Moon;
class LightingSystem;

// Simplified GUI: always selects an Object, never other hierarchy levels.
class GuiLayer {
public:
    GuiLayer(GLFWwindow* window, Scene& scene,
             const GeometryLibrary& geometries, TextureLibrary& textures);
    ~GuiLayer();
    void beginFrame();
    // Settings panel, shown only in menu mode (TAB).
    void draw(Renderer& renderer, InputController& input, Moon& moon,
              LightingSystem& lighting, const glm::vec3& playerPosition);
    // Play-mode overlay: crosshair and a short hint, no interactive widgets.
    void drawPlayHud() const;
    void render();
    const glm::vec4& background() const { return background_; }
    bool wireframe() const { return wireframe_; }
    bool showAnchor() const { return showAnchor_; }
    bool showCubemap() const { return showCubemap_; }
    bool navigationMode() const { return navigationMode_; }
    int selected() const { return selected_; } // Object index
    void setSelected(int id) {
        if (selected_ != id) {
            highlightedPart_ = -1;
            partIndex_ = 0;
            selectionTabPending_ = true;
        }
        selected_ = id;
    }
    void clearSelection() {
        selected_ = -1;
        highlightedPart_ = -1;
        partIndex_ = 0;
    }
    // LOCAL index of the highlighted Instance; -1 = no part.
    int selectedPart() const { return highlightedPart_; }
    void toggleWireframe() { wireframe_ = !wireframe_; }
    void toggleNavigationMode() { navigationMode_ = !navigationMode_; }
    void setAxis(const std::string& value) { axis_ = value; }
    const std::string& axis() const { return axis_; }
    void setOperation(const std::string& value) { operation_ = value; }
    const std::string& operation() const { return operation_; }

private:
    Scene& scene_;
    TextureLibrary& textures_;
    std::array<std::size_t,7> geometryIds_;
    std::array<int,7> counters_{};
    glm::vec4 background_{0.024f, 0.035f, 0.055f, 1.0f};
    bool wireframe_=false, showAnchor_=false, showCubemap_=false, navigationMode_=false;
    int selected_=-1;
    int type_=0;
    int partIndex_=0;
    int highlightedPart_=-1;
    bool selectionTabPending_=false; // Shows the parts after a click in the scene.
    std::string axis_="Y",operation_="None";
    char texturePath_[512]{};
    std::shared_ptr<Texture2D> previewTexture_; // Keeps the thumbnail texture alive
    char modelPath_[512]{};
    std::string message_;
    bool normalizeObj_=true;
    bool editTransform(Transform& transform);
    void drawObjectEditor();
    void drawMaterials();
};
