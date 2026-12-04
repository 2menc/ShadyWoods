#include "physics/Colliders.h"

AABB AABB::fromTransformedBox(const AABB& local, const glm::mat4& model) {
    // TODO: transform the 8 corners of 'local' with 'model' and take min/max.
    (void)model;
    return local;
}

AABB CylinderCollider::bounds() const {
    // TODO: box from (base - (r, 0, r)) to (base + (r, height, r)).
    return AABB{base, base};
}

namespace Collision {

glm::vec2 closestPointXZ(const AABB& box, const glm::vec2& point) {
    // TODO: clamp point.x to [box.min.x, box.max.x] and point.y to [box.min.z, box.max.z].
    (void)box;
    return point;
}

bool intersects(const CylinderCollider& cylinder, const BoxCollider& box) {
    // TODO: vertical overlap of [base.y, base.y + height] with [min.y, max.y],
    //       then distance(center XZ, closestPointXZ) < radius.
    (void)cylinder; (void)box;
    return false;
}

bool intersects(const BoxCollider& a, const BoxCollider& b) {
    // TODO: a.min <= b.max && a.max >= b.min on X, Y and Z.
    (void)a; (void)b;
    return false;
}

bool intersects(const CylinderCollider& a, const CylinderCollider& b) {
    // TODO: XZ distance of the axes < a.radius + b.radius and vertical overlap.
    (void)a; (void)b;
    return false;
}

bool intersects(const Collider& a, const Collider& b) {
    // TODO: switch on a.type() / b.type(), static_cast to the concrete
    //       shapes and call the matching overload above.
    (void)a; (void)b;
    return false;
}

} // namespace Collision
