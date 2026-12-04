#pragma once

#include <glm/glm.hpp>

// Axis-aligned bounding box in world space: the collision shape of
// static obstacles (walls, table, fence, tree trunks).
struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};

    glm::vec3 center() const { return 0.5f * (min + max); }
    glm::vec3 halfExtents() const { return 0.5f * (max - min); }

    // Smallest AABB containing the eight corners of 'local' transformed by 'model'.
    static AABB fromTransformedBox(const AABB& local, const glm::mat4& model);
};

// Vertical cylinder standing on 'base' (center of the bottom disc):
// the collision volume of the player.
struct CylinderCollider {
    glm::vec3 base{0.0f};
    float radius = 0.35f;
    float height = 1.8f;
};

namespace Collision {
    // Point of the box footprint (XZ) closest to 'point': clamp of each coordinate.
    glm::vec2 closestPointXZ(const AABB& box, const glm::vec2& point);

    // Cylinder vs box: circle-rectangle test on XZ plus overlap on Y.
    bool intersects(const CylinderCollider& cylinder, const AABB& box);
}
