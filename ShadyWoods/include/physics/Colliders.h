#pragma once

#include <glm/glm.hpp>
#include <iostream>

// Axis-aligned bounding box in world space.
struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};

    glm::vec3 center() const { return 0.5f * (min + max); }
    glm::vec3 halfExtents() const { return 0.5f * (max - min); }

    // Smallest AABB containing the eight corners of 'local' transformed by 'model'.
    static AABB fromTransformedBox(const AABB& local, const glm::mat4& model);
};

enum class ColliderType {
    Box,
    Cylinder
};

// Abstract collision shape. Every shape can report its type (used to pick
// the right intersection test) and a world-space AABB (broad phase).
class Collider {
public:
    virtual ~Collider() = default;
    virtual ColliderType type() const = 0;
    virtual AABB bounds() const = 0;
};

// Box shape: static obstacles (walls, table, fence, tree trunks).
class BoxCollider : public Collider {
public:
    BoxCollider() = default;
    explicit BoxCollider(const AABB& box) : box(box) {}

    ColliderType type() const override { return ColliderType::Box; }
    AABB bounds() const override { return box; }

    AABB box;
};

// Vertical cylinder standing on 'base' (center of the bottom disc):
// the collision volume of the player.
class CylinderCollider : public Collider {
public:
    CylinderCollider() = default;
    CylinderCollider(const glm::vec3& base, float radius, float height)
        : base(base), radius(radius), height(height) {}

    ColliderType type() const override { return ColliderType::Cylinder; }
    AABB bounds() const override;

    glm::vec3 base{0.0f};
    float radius = 0.35f;
    float height = 1.8f;
};

namespace Collision {
    // Point of the box footprint (XZ) closest to 'point': clamp of each coordinate.
    glm::vec2 closestPointXZ(const AABB& box, const glm::vec2& point);

    // Cylinder vs box: circle-rectangle test on XZ plus overlap on Y.
    bool intersects(const CylinderCollider& cylinder, const BoxCollider& box);
    // Box vs box: overlap on all three axes.
    bool intersects(const BoxCollider& a, const BoxCollider& b);
    // Cylinder vs cylinder: distance of the axes on XZ plus overlap on Y.
    bool intersects(const CylinderCollider& a, const CylinderCollider& b);

    // Generic entry point: dispatches on the two collider types.
    bool intersects(const Collider& a, const Collider& b);
}
