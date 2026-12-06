#include "physics/CollisionWorld.h"

#include "physics/Collidable.h"

void CollisionWorld::add(Collidable& collidable) {
    for (Collidable* c : collidables_) {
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
    CylinderCollider copy = CylinderCollider(shape);

    const float nextPosDistance = glm::sqrt(std::pow(desiredDelta.x, 2) + std::pow(desiredDelta.z, 2));

    const int steps = static_cast<int>(std::ceil(std::max(1.0f, (nextPosDistance / (shape.radius / 2)))));
    const glm::vec3 step = desiredDelta / static_cast<float>(steps);
    for (int i = 0; i < steps; i++) {
        
        // moves towards x
        copy.base.x += step.x;

        // checks if it is colliding (on the x axis)
        if (collides(copy, &mover)) {
            copy.base.x -= step.x;
        }

        // moves towards z
        copy.base.z += step.z;

        // checks " " " (" z axis)
        if (collides(copy, &mover)) {
            copy.base.z -= step.z;
        }
    }
    copy.base.y += desiredDelta.y;
    return copy.base;
}

glm::vec3 CollisionWorld::pushOut(const CylinderCollider& shape, const Collidable* ignore) const {
    CylinderCollider copy = CylinderCollider(shape);
    glm::vec2 closestPoint;

    for (auto c : collidables_) {
        if (!c->isCollisionEnabled() || c == ignore) continue;
        if (Collision::intersects(c->collider(), copy)) {
            AABB bounds = c->collider().bounds();
            closestPoint = Collision::closestPointXZ(bounds, { copy.base.x, copy.base.z });

            glm::vec2 center(copy.base.x, copy.base.z);

            glm::vec2 direction;
            float penetration;

            float distanceFromClosestPoint = glm::distance(closestPoint, center);
            if(distanceFromClosestPoint < DISTANCE_THRESHOLD) {
                // find the distances from teh four faces
                float fromRight = bounds.max.x - center.x;
                float fromLeft = center.x - bounds.min.x;
                float fromFwd = bounds.max.z - center.y;
                float fromBwd = center.y - bounds.min.z;

                // get the smallest one
                float minDist = 1e+3;
                if (fromRight < minDist) { minDist = fromRight; direction = { 1.0f, 0.0f }; }
                if (fromLeft < minDist) { minDist = fromLeft; direction = { -1.0f, 0.0f }; }
                if (fromFwd < minDist) { minDist = fromFwd; direction = { 0.0f, 1.0f }; }
                if (fromBwd < minDist) { minDist = fromBwd; direction = { 0.0f, -1.0f }; }

                penetration = minDist + copy.radius;
            }
            else {
                direction = glm::normalize(center - closestPoint);
                penetration = copy.radius - distanceFromClosestPoint; // how deep the player is into the collider
            }


            copy.base.x += direction.x * penetration;    // normalized direction * how much to move
            copy.base.z += direction.y * penetration;    // the second component of `direction` is the z
        }
    }

    return copy.base;
}
