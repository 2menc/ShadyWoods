#include "physics/Colliders.h"

AABB AABB::fromTransformedBox(const AABB& local, const glm::mat4& model) {
    glm::vec3 corners[8] = {
        glm::vec3(local.min.x, local.min.y, local.min.z),
        glm::vec3(local.max.x, local.min.y, local.min.z),
        glm::vec3(local.min.x, local.max.y, local.min.z),
        glm::vec3(local.max.x, local.max.y, local.min.z),
        glm::vec3(local.min.x, local.min.y, local.max.z),
        glm::vec3(local.max.x, local.min.y, local.max.z),
        glm::vec3(local.min.x, local.max.y, local.max.z),
        glm::vec3(local.max.x, local.max.y, local.max.z)
    };

    // first corner
    glm::vec3 first = glm::vec3(model * glm::vec4(corners[0], 1.0f));
    glm::vec3 newMin = first;
    glm::vec3 newMax = first;

    // every corner: move it into the world, then update min and max.
    for (int i = 0; i < 8; i++) {
        glm::vec3 p = glm::vec3(model * glm::vec4(corners[i], 1.0f));
        newMin = glm::min(newMin, p);
        newMax = glm::max(newMax, p);
    }

    return AABB{ newMin, newMax };
}

AABB CylinderCollider::bounds() const {   
    const glm::vec3 min = base - glm::vec3(radius, 0.0f, radius);
    const glm::vec3 max = base + glm::vec3(radius, height, radius);

    return AABB{ min, max };
}

namespace Collision {

glm::vec2 closestPointXZ(const AABB& box, const glm::vec2& point) {
    const float x = glm::clamp(point.x, box.min.x, box.max.x);
    const float y = glm::clamp(point.y, box.min.z, box.max.z);
    return glm::vec2(x, y);
}

bool intersects(const CylinderCollider& cylinder, const BoxCollider& box) {
    const glm::vec2 cyl(cylinder.base.y, cylinder.base.y + cylinder.height);
    const glm::vec2 b(box.box.min.y, box.box.max.y);

    // height check: if one is completely above the other, they cannot touch.
    if (cyl.x > b.y || b.x > cyl.y) return false;

    const glm::vec2 center(cylinder.base.x, cylinder.base.z);       // player seen from above
    const glm::vec2 closest = Collision::closestPointXZ(box.box, center);

    return glm::distance(center, closest) < cylinder.radius;
}

bool intersects(const BoxCollider& a, const BoxCollider& b) {
    return a.box.min.x <= b.box.max.x && a.box.max.x >= b.box.min.x
        && a.box.min.y <= b.box.max.y && a.box.max.y >= b.box.min.y
        && a.box.min.z <= b.box.max.z && a.box.max.z >= b.box.min.z;
}

bool intersects(const CylinderCollider& a, const CylinderCollider& b) {
    float distance = glm::distance(a.base, b.base);
    return distance < (a.radius + b.radius);
}

bool intersects(const Collider& a, const Collider& b) {    
    const bool aBox = a.type() == ColliderType::Box;
    const bool bBox = b.type() == ColliderType::Box;

    if (aBox && bBox) {
        return intersects(
            static_cast<const BoxCollider&>(a),
            static_cast<const BoxCollider&>(b)
        );
    }
    else if (!aBox && bBox) {
        return intersects(
            static_cast<const CylinderCollider&>(a),
            static_cast<const BoxCollider&>(b)
        );
    }
    else if (aBox && !bBox) {
        // There is not a (box, cylinder) version
        return intersects(
            static_cast<const CylinderCollider&>(b),
            static_cast<const BoxCollider&>(a)
        );
    }
    else {
        return intersects(
            static_cast<const CylinderCollider&>(a),
            static_cast<const CylinderCollider&>(b)
        );
    }
}

} // namespace Collision
