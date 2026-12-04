#pragma once

#include <vector>
#include <glm/glm.hpp>

class PhysicsBody;

// Global forces and simulation step for every registered PhysicsBody.
// Keeping gravity here (and not inside the bodies) allows different gravity
// rules later, e.g. a small planet pulling towards its center.
class PhysicsWorld {
public:
    void add(PhysicsBody& body);
    void remove(const PhysicsBody& body);
    void clear();

    // Applies global forces, then integrates every body. Uses a fixed time
    // step (accumulator) so the simulation does not depend on the frame rate.
    void step(float dt);

    glm::vec3 gravity{0.0f, -9.81f, 0.0f};
    float fixedTimeStep = 1.0f / 120.0f;
    bool enabled = true;

private:
    // Adds m * gravity to every body that uses gravity.
    void applyGlobalForces();

    std::vector<PhysicsBody*> bodies_;
    float accumulator_ = 0.0f;
};
