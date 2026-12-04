#pragma once

#include <cstddef>
#include <limits>
#include <vector>
#include <glm/glm.hpp>

#include "physics/Colliders.h"

class Scene;

// A static obstacle: a world-space box, optionally linked to the scene
// Object it was computed from (so it can be rebuilt or removed with it).
struct StaticCollider {
    static constexpr std::size_t NoObject = std::numeric_limits<std::size_t>::max();

    AABB box;
    std::size_t objectIndex = NoObject;
    bool enabled = true;
};

// Owns every static collider of the scene and answers movement queries for
// the player cylinder. It does not move anything by itself.
class CollisionWorld {
public:
    // Adds a single box; returns its index in colliders().
    std::size_t addBox(const AABB& box, std::size_t objectIndex = StaticCollider::NoObject);
    // Adds one box per visible Instance of an Object (e.g. each wall of the shed).
    void addObject(const Scene& scene, std::size_t objectIndex);
    // Removes the boxes linked to an Object (e.g. trees being regenerated).
    void removeObject(std::size_t objectIndex);
    void clear();

    // True if the cylinder overlaps at least one enabled box.
    bool collides(const CylinderCollider& cylinder) const;

    // Returns the final base position after trying to move by 'desiredDelta':
    // the move is split in small sub-steps and resolved per axis (X then Z),
    // so the player slides along walls and stops in corners.
    glm::vec3 resolveMovement(const CylinderCollider& cylinder,
                              const glm::vec3& desiredDelta) const;

    // Pushes the cylinder out of any overlapping box (after a regeneration).
    glm::vec3 pushOut(const CylinderCollider& cylinder) const;

    const std::vector<StaticCollider>& colliders() const { return colliders_; }

    // When true the renderer draws the boxes in wireframe (debug / report).
    bool debugDraw = false;

private:
    std::vector<StaticCollider> colliders_;
};
