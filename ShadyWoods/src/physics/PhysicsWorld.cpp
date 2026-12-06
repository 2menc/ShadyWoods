#include "physics/PhysicsWorld.h"

#include "physics/PhysicsBody.h"

void PhysicsWorld::add(PhysicsBody& body) {
    // store &body (ignore duplicates).
    for (auto &b : bodies_) {
        if (&body == b) {
            this->bodies_.push_back(&body);
            return;
        }
    }
}

void PhysicsWorld::remove(const PhysicsBody& body) {
    // erase &body from bodies_.
    for (auto it = this->bodies_.begin(); it != bodies_.end(); ++it) {
        if (*it == &body) {
            this->bodies_.erase(it);
            return;
        }
    }
}

void PhysicsWorld::clear() {
    // remove every registered body.
    for (auto it = this->bodies_.begin(); it != bodies_.end(); ++it) {
        this->bodies_.erase(it);
    }
}

void PhysicsWorld::step(float dt) {
    // accumulator_ += dt; 
    
    this->accumulator_ += dt;
    while (accumulator_ >= dt)
    { 
        applyGlobalForces(); 
        accumulator_ -= dt; 
    }
}

void PhysicsWorld::applyGlobalForces() {
    for (auto& body : this->bodies_) {
        if (body->usesGravity()) body->addForce(gravity * body->mass());
    }
}
