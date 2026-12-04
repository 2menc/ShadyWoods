#include "physics/Colliders.h"

AABB AABB::fromTransformedBox(const AABB& local, const glm::mat4& model) {
    // TODO: transform the 8 corners of 'local' with 'model' and take min/max.
    (void)model;
    return local;
}

namespace Collision {

glm::vec2 closestPointXZ(const AABB& box, const glm::vec2& point) {
    // TODO: clamp point.x to [box.min.x, box.max.x] and point.y to [box.min.z, box.max.z].
    (void)box;
    return point;
}

bool intersects(const CylinderCollider& cylinder, const AABB& box) {
    // TODO: vertical overlap of [base.y, base.y + height] with [min.y, max.y],
    //       then distance(center XZ, closestPointXZ) < radius.
    (void)cylinder; (void)box;
    return false;
}

} // namespace Collision
