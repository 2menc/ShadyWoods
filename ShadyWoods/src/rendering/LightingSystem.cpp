#include "rendering/LightingSystem.h"

#include "rendering/Shader.h"
#include "scene/Camera.h"

std::size_t LightingSystem::addLight(const Light& light) {
    if (lights_.size() >= MaxLights) { return -1; }
    lights_.push_back(light);
    return lights_.size() - 1;
}

void LightingSystem::updateFollowers(const Camera& camera) {
    const glm::vec3 front = camera.front();
    const glm::vec3 right = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
    const glm::vec3 up = glm::cross(right, front);

    for (Light& light : lights_) {
        if (!light.followsCamera) continue;
        light.position = camera.position
            + right * light.cameraOffset.x
            + up * light.cameraOffset.y
            + front * light.cameraOffset.z;
    }
}

void LightingSystem::upload(const Shader& shader) const {    
    shader.use();

    int count = 0;
    for (const Light& light : lights_) {
        if (!light.enabled) continue;
        if (count >= static_cast<int>(MaxLights)) break;

        const std::string base = "uLights[" + std::to_string(count) + "].";
        shader.setInt((base + "type").c_str(), static_cast<int>(light.type));
        shader.setVec3((base + "position").c_str(), light.position);
        shader.setVec3((base + "direction").c_str(), light.direction);
        shader.setVec3((base + "color").c_str(), light.color);
        shader.setFloat((base + "intensity").c_str(), light.intensity);
        shader.setFloat((base + "constant").c_str(), light.constant);
        shader.setFloat((base + "linear").c_str(), light.linear);
        shader.setFloat((base + "quadratic").c_str(), light.quadratic);
        count++;
    }

    shader.setInt("uNumLights", count);
    shader.setFloat("uAmbientIntensity", ambientIntensity);
    shader.setInt("uSpecularModel", static_cast<int>(specularModel));
}
