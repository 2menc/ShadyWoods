#pragma once

#include <string>
#include <glm/glm.hpp>

enum class LightType {
    Point = 0,        // position + attenuation (lantern, torches, campfire)
    Directional = 1   // direction only (moon)
};

// A single light source as seen by the shaders.
struct Light {
    std::string name = "Light";
    LightType type = LightType::Point;
    bool enabled = true;

    glm::vec3 position{0.0f, 5.0f, 0.0f};    // point lights
    glm::vec3 direction{0.0f, -1.0f, 0.0f};  // directional lights
    glm::vec3 color{1.0f};
    float intensity = 1.0f;

    // Point light attenuation: 1 / (constant + linear * d + quadratic * d^2).
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;

    // Lantern: the light follows the camera with this offset (camera space).
    bool followsCamera = false;
    glm::vec3 cameraOffset{0.3f, -0.3f, 0.2f};
};
