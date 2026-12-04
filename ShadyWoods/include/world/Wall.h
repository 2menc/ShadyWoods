#pragma once

#include <glm/glm.hpp>

#include "world/StaticProp.h"

// A standalone straight wall (e.g. a rock wall on the map border).
// The collider is the box of the wall itself.
class Wall : public StaticProp {
public:
    // Size in world units: x = length, y = height, z = thickness.
    explicit Wall(const glm::vec3& size = glm::vec3(4.0f, 2.5f, 0.3f));

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;

    const glm::vec3& size() const { return size_; }

private:
    glm::vec3 size_;
};
