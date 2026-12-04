#include "physics/CollisionWorld.h"

#include "scene/Scene.h"

std::size_t CollisionWorld::addBox(const AABB& box, std::size_t objectIndex) {
    // TODO: append a StaticCollider and return its index.
    (void)box; (void)objectIndex;
    return 0;
}

void CollisionWorld::addObject(const Scene& scene, std::size_t objectIndex) {
    // TODO: for each visible Instance, AABB::fromTransformedBox(geometry bounds,
    //       scene.worldMatrix(objectIndex, part)) and addBox().
    (void)scene; (void)objectIndex;
}

void CollisionWorld::removeObject(std::size_t objectIndex) {
    // TODO: erase every collider whose objectIndex matches.
    (void)objectIndex;
}

void CollisionWorld::clear() {
    // TODO: remove every collider.
}

bool CollisionWorld::collides(const CylinderCollider& cylinder) const {
    // TODO: return true if Collision::intersects() is true for any enabled box.
    (void)cylinder;
    return false;
}

glm::vec3 CollisionWorld::resolveMovement(const CylinderCollider& cylinder,
                                          const glm::vec3& desiredDelta) const {
    // TODO: sub-steps no longer than radius / 2; for each step try X, then Z,
    //       accepting an axis only if the moved cylinder does not collide.
    return cylinder.base + desiredDelta;
}

glm::vec3 CollisionWorld::pushOut(const CylinderCollider& cylinder) const {
    // TODO: move the base along (center - closest point) until the distance
    //       from every overlapping box equals the radius.
    return cylinder.base;
}
