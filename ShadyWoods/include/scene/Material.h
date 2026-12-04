#pragma once
#include <glm/glm.hpp>
#include <memory>
class Texture2D;

// Phong material with texture, UV tiling and shading mode.
// Every field can be edited from the GuiLayer.
struct Material {
    glm::vec3 diffuseColor{1.0f};
    glm::vec3 specularColor{1.0f};
    float shininess=32.0f;
    bool useTexture=false;
    // UV tiling factors for the instance (GL_REPEAT).
    glm::vec2 uvTiling{1.0f, 1.0f};
    bool lighting=true; // Lighting enabled for primitives and OBJ models.
    // 0 = Flat (face normal), 1 = Gouraud (lighting at the vertices),
    // 2 = Phong (per-fragment lighting with interpolated normals).
    int shadingMode=2;
    std::shared_ptr<Texture2D> diffuseTexture;
};
