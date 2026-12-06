#include "physics/PhysicsWorld.h"

#include "physics/PhysicsBody.h"

void PhysicsWorld::add(PhysicsBody& body) {
    for (auto &b : bodies_) {
        if (&body == b) {
            return;
        }
    }

    this->bodies_.push_back(&body);
}

void PhysicsWorld::remove(const PhysicsBody& body) {
    for (auto it = this->bodies_.begin(); it != bodies_.end(); ++it) {
        if (*it == &body) {
            this->bodies_.erase(it);
            return;
        }
    }
}

void PhysicsWorld::clear() {
    bodies_.clear();
}

void PhysicsWorld::step(float dt) {
    accumulator_ += dt;
    while (accumulator_ >= fixedTimeStep) {
        applyGlobalForces();                       // gravity
        for (PhysicsBody* body : bodies_)
            body->integrate(fixedTimeStep);        // velocity -> position: here things move
        accumulator_ -= fixedTimeStep;
    }
}

void PhysicsWorld::applyGlobalForces() {
    for (auto& body : this->bodies_) {
        if (body->usesGravity()) body->addForce(gravity * body->mass());
    }
}
