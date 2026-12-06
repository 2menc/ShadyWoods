#include "physics/CollisionWorld.h"

#include "physics/Collidable.h"

void CollisionWorld::add(Collidable& collidable) {
    for (Collidable *c : collidables_) {
        if (c == &collidable) {
            return;
        }
    }

    collidables_.push_back(&collidable);
}

void CollisionWorld::remove(const Collidable& collidable) {
    for (auto it = collidables_.begin(); it < collidables_.end(); it++) {
        if (*it == &collidable) {
            collidables_.erase(it);
            return;
        }
    }
}

void CollisionWorld::clear() {
    for (auto it = this->collidables_.begin(); it != collidables_.end(); ++it) {
        this->collidables_.erase(it);
    }
}

bool CollisionWorld::collides(const Collider& shape, const Collidable* ignore) const {
    for (auto c : collidables_) {
        if (!c->isCollisionEnabled() || c == ignore) continue;
        if (Collision::intersects(c->collider(), shape)) return true;
    }
    return false;
}

glm::vec3 CollisionWorld::resolveMovement(Collidable& mover, const CylinderCollider& shape,
                                          const glm::vec3& desiredDelta) const {
    // TODO: sub-steps no longer than radius / 2; for each step try X, then Z,
    //       accepting an axis only if the moved shape does not collide.
    (void)mover;
    return shape.base + desiredDelta;
}

glm::vec3 CollisionWorld::pushOut(const CylinderCollider& shape, const Collidable* ignore) const {
    // TODO: move the base along (center - closest point) until the distance
    //       from every overlapping box equals the radius.
    (void)ignore;
    return shape.base;
}
