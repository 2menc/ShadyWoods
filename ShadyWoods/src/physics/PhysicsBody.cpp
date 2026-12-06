#include "physics/PhysicsBody.h"

void PhysicsBody::addForce(const glm::vec3& force) {
    this->accumulatedForce_ += force;
}

void PhysicsBody::addImpulse(const glm::vec3& impulse) {
    this->velocity_ += impulse / this->mass_;
}

void PhysicsBody::integrate(float dt) {   
    glm::vec3 momentum = this->accumulatedForce_ / mass_;
    this->velocity_ += momentum * dt;
    position_ += velocity_ * dt;
    this->accumulatedForce_ = {0.0f, 0.0f, 0.0f };
}

void PhysicsBody::setMass(float mass) {
    if (mass < 0) {
        throw std::invalid_argument("The mass should be positive");
        return;
    }
    mass_ = mass;
}
