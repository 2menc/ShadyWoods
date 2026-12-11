#pragma once

#include "scene/Scene.h"
#include "rendering/Shader.h"
#include "scene/Camera.h"
#include "mesh/Geometry.h"
#include "mesh/ShapeGenerator.h"
#include "rendering/Skybox.h"

// Draws the scene objects, the skybox and the editor anchors.
// The lights are uploaded separately by the LightingSystem.
class Renderer {
public:
    explicit Renderer(const Shader& shader) : shader_(shader) {}

    void draw(const Scene& scene, const Camera& camera, float aspect,
              bool wireframe, bool showAnchor, int selected,
              const glm::mat4* projectionOverride = nullptr,
              int hovered = -1, int selectedPart = -1) const;

    void setAnchorSizePixels(float pixels) {
        anchorSizePixels_ = glm::clamp(pixels, 3.0f, 35.0f);
    }
    float anchorSizePixels() const { return anchorSizePixels_; }

    void setSkyboxEnabled(bool value) { skyboxEnabled_ = value; }
    bool skyboxEnabled() const { return skyboxEnabled_; }

private:
    const Shader& shader_;
    Skybox skybox_;
    bool skyboxEnabled_ = false;
    float anchorSizePixels_ = 10.0f;
};
