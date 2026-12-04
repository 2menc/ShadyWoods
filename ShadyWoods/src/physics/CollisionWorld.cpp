#include "physics/CollisionWorld.h"

#include "physics/Collidable.h"

void CollisionWorld::add(Collidable& collidable) {
    // TODO: store &collidable (ignore duplicates).
    (void)collidable;
}

void CollisionWorld::remove(const Collidable& collidable) {
    // TODO: erase &collidable from collidables_.
    (void)collidable;
}

void CollisionWorld::clear() {
    // TODO: remove every registered collidable.
}

bool CollisionWorld::collides(const Collider& shape, const Collidable* ignore) const {
    // TODO: for each enabled collidable != ignore, test Collision::intersects(shape, c->collider()).
    (void)shape; (void)ignore;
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
