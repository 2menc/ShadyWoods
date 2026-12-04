#pragma once

#include "physics/Collidable.h"
#include "physics/Colliders.h"

// Collision-only piece with a box shape and no visual of its own.
// Used by compound entities that need several boxes (e.g. the walls of the
// shed, each leaving room for the door), since a Collidable has one collider.
class BoxCollidable : public Collidable {
public:
    BoxCollidable() = default;
    explicit BoxCollidable(const AABB& box) : collider_(box) {}

    const Collider& collider() const override { return collider_; }
    void setBox(const AABB& box) { collider_.box = box; }

private:
    BoxCollider collider_;
};
