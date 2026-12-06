#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <algorithm> 
#include <cmath>

#include "physics/Colliders.h"

#define DISTANCE_THRESHOLD 1e-4f

class Collidable;

// Registry of every Collidable in the world and collision queries for
// moving objects. It does not own the objects (non-owning pointers):
// entities register themselves when created and unregister when destroyed.
class CollisionWorld {
public:
    void add(Collidable& collidable);
    void remove(const Collidable& collidable);
    void clear();

    // True if 'shape' overlaps any enabled collidable other than 'ignore'.
    bool collides(const Collider& shape, const Collidable* ignore = nullptr) const;

    // Returns the final base position of 'mover' after trying to move by
    // 'desiredDelta': the move is split in small sub-steps and resolved per
    // axis (X then Z), so the mover slides along walls and stops in corners.
    // onCollision() is called on both objects for every contact.
    glm::vec3 resolveMovement(Collidable& mover, const CylinderCollider& shape,
                              const glm::vec3& desiredDelta) const;

    // Pushes a cylinder out of any overlapping collidable (after a regeneration).
    glm::vec3 pushOut(const CylinderCollider& shape, const Collidable* ignore = nullptr) const;

    const std::vector<Collidable*>& collidables() const { return collidables_; }

    // When true the renderer draws every collider bounds in wireframe (debug / report).
    bool debugDraw = false;

private:
    std::vector<Collidable*> collidables_;
};
