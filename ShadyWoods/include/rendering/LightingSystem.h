#pragma once

#include <cstddef>
#include <vector>
#include <glm/glm.hpp>

#include "rendering/Light.h"

class Shader;
class Camera;

// Where the lighting is evaluated (independent from the specular model).
enum class ShadingMode {
    Flat = 0,
    Gouraud = 1,
    Phong = 2
};

// Specular term formula.
enum class SpecularModel {
    Phong = 0,       // (R . V)^shininess
    BlinnPhong = 1   // (N . H)^shininess, H = normalize(L + V)
};

struct FogSettings {
    bool enabled = true;
    glm::vec3 color{0.08f, 0.09f, 0.12f};
    float density = 0.02f;   // fogFactor = exp(-(density * distance)^2)
};

// Owns the scene lights and the global lighting options, and uploads them
// to the object shader every frame (uLights[], uNumLights, uSpecularModel...).
class LightingSystem {
public:
    static constexpr std::size_t MaxLights = 8;   // must match the shader array size

    std::size_t addLight(const Light& light);
    Light& light(std::size_t index) { return lights_.at(index); }
    const std::vector<Light>& lights() const { return lights_; }

    // Moves the lights that follow the camera (lantern).
    void updateFollowers(const Camera& camera);

    // Sends every enabled light (up to MaxLights) and the options to the shader.
    void upload(const Shader& shader) const;

    ShadingMode shadingMode = ShadingMode::Phong;
    SpecularModel specularModel = SpecularModel::Phong;
    float ambientIntensity = 0.18f;
    FogSettings fog;

private:
    std::vector<Light> lights_;
};
