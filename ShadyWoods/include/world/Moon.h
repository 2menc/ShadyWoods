#pragma once
#include "world/Entity.h"
#include "rendering/Light.h"

class Moon : public Entity {
public:
    Moon() : Entity("Moon") {};

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;

    // Keeps the disc at distance from the camera, where the moon rays come from.
    void followCamera(Scene& scene, const glm::vec3& cameraPosition) const;

    glm::vec3 direction{ -0.3f, -1.0f, -0.4f };  // where the moon rays travel
    float distance = 400.0f;                   // must stay below the far plane (600)
    float radius = 12.0f;
};
