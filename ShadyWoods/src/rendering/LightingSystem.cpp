#include "rendering/LightingSystem.h"

#include "rendering/Shader.h"
#include "scene/Camera.h"

std::size_t LightingSystem::addLight(const Light& light) {
    // TODO: refuse lights beyond MaxLights (or keep them disabled).
    lights_.push_back(light);
    return lights_.size() - 1;
}

void LightingSystem::updateFollowers(const Camera& camera) {
    // TODO: for lights with followsCamera, position = camera.position +
    //       offset expressed in the camera basis (right, up, front).
    (void)camera;
}

void LightingSystem::upload(const Shader& shader) const {
    // TODO: uNumLights, uLights[i].type/position/direction/color/intensity/
    //       attenuation, uSpecularModel, uAmbientIntensity, fog uniforms.
    //       Requires the shaders to be extended with the light array.
    (void)shader;
}
