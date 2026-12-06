#pragma once

#include <glm/glm.hpp>
#include <stdexcept>

// A body moved by forces. Integration uses semi-implicit Euler:
//   a = F / m,  v += a * dt,  p += v * dt
// Continuous forces (gravity, wind) are added every frame with addForce()
// and cleared after integrate(); instantaneous ones (jump, push) use addImpulse().
class PhysicsBody {
public:
    virtual ~PhysicsBody() = default;

    // Continuous force in newtons, accumulated until the next integrate().
    void addForce(const glm::vec3& force);
    // Instantaneous change of momentum: velocity += impulse / mass.
    void addImpulse(const glm::vec3& impulse);

    // Advances velocity and position by 'dt' and clears the accumulated forces.
    virtual void integrate(float dt);

    // Position of the body reference point (for the player: the feet).
    const glm::vec3& position() const { return position_; }
    void setPosition(const glm::vec3& position) { position_ = position; }

    const glm::vec3& velocity() const { return velocity_; }
    void setVelocity(const glm::vec3& velocity) { velocity_ = velocity; }

    float mass() const { return mass_; }
    void setMass(float mass);

    // Bodies with gravity disabled ignore PhysicsWorld::gravity (e.g. free camera).
    bool usesGravity() const { return usesGravity_; }
    void setUsesGravity(bool value) { usesGravity_ = value; }

protected:
    glm::vec3 position_{0.0f};
    glm::vec3 velocity_{0.0f};
    glm::vec3 accumulatedForce_{0.0f};
    float mass_ = 70.0f;
    bool usesGravity_ = true;
};
