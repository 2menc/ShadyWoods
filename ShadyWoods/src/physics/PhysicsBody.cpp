#include "physics/PhysicsBody.h"

void PhysicsBody::addForce(const glm::vec3& force) {
    // TODO: accumulatedForce_ += force.
    (void)force;
}

void PhysicsBody::addImpulse(const glm::vec3& impulse) {
    // TODO: velocity_ += impulse / mass_.
    (void)impulse;
}

void PhysicsBody::integrate(float dt) {
    // TODO: acceleration = accumulatedForce_ / mass_;
    //       velocity_ += acceleration * dt; position_ += velocity_ * dt;
    //       accumulatedForce_ = 0.
    (void)dt;
}

void PhysicsBody::setMass(float mass) {
    // TODO: reject non-positive values (division by mass in integrate()).
    mass_ = mass;
}
