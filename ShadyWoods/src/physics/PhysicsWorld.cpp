#include "physics/PhysicsWorld.h"

#include "physics/PhysicsBody.h"

void PhysicsWorld::add(PhysicsBody& body) {
    // TODO: store &body (ignore duplicates).
    (void)body;
}

void PhysicsWorld::remove(const PhysicsBody& body) {
    // TODO: erase &body from bodies_.
    (void)body;
}

void PhysicsWorld::clear() {
    // TODO: remove every registered body.
}

void PhysicsWorld::step(float dt) {
    // TODO: accumulator_ += dt; while (accumulator_ >= fixedTimeStep)
    //       { applyGlobalForces(); integrate every body; accumulator_ -= fixedTimeStep; }
    (void)dt;
}

void PhysicsWorld::applyGlobalForces() {
    // TODO: body->addForce(gravity * body->mass()) for bodies that use gravity.
}
