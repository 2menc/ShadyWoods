#pragma once

#include <glm/glm.hpp>

#include "world/Entity.h"
#include "physics/Collidable.h"
#include "physics/Colliders.h"

// Base class of the static obstacles (tree, wall, fence, table...):
// an Entity that never moves and collides through a single box.
// Subclasses build their visual in spawn() and may override updateCollider()
// to use only part of the object (e.g. the trunk of a tree).
class StaticProp : public Entity, public Collidable {
public:
    explicit StaticProp(std::string name);

    // Placement on the ground, applied to the scene Object in spawn().
    void place(const glm::vec3& position, float yawDegrees = 0.0f, float scale = 1.0f);

    // Recomputes the world-space box from the scene Object (after spawn/place).
    virtual void updateCollider(const Scene& scene);

    // Collidable
    const Collider& collider() const override { return collider_; }
    bool isStatic() const override { return true; }

    const glm::vec3& position() const { return position_; }
    float yawDegrees() const { return yawDegrees_; }
    float scale() const { return scale_; }

    void setPosition(glm::vec3 position, Scene& scene);

protected:
    // Applies position / yaw / scale to the spawned scene Object.
    void applyPlacement(Scene& scene) const;

    BoxCollider collider_;
    glm::vec3 position_{0.0f};
    float yawDegrees_ = 0.0f;
    float scale_ = 1.0f;
};
