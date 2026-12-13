#pragma once

#include <glm/glm.hpp>

#include "world/Entity.h"
#include "physics/PhysicsBody.h"
#include "physics/Collidable.h"
#include "physics/Colliders.h"

class Terrain;
class CollisionWorld;

// Tunable parameters of the player (editable from the GUI).
struct PlayerSettings {
    float radius = 0.35f;        // collision cylinder radius
    float height = 1.8f;         // collision cylinder height
    float eyeHeight = 1.7f;      // camera height above the feet
    float walkSpeed = 4.0f;      // world units per second
    float runMultiplier = 2.0f;  // speed factor while running
    float jumpHeight = 1.2f;     // jump apex height in world units
};

// The observer: a vertical cylinder with the camera on top.
//  - Entity:      lives in the world; its cylinder is drawn only in free camera (debug).
//  - PhysicsBody: position() is the center of the feet; gravity and jumps are forces/impulses.
//  - Collidable:  collides through a CylinderCollider.
// Walking does not use forces: the horizontal velocity is set directly from
// the input (setMoveVelocity), which feels responsive in a first-person game.
class Player : public Entity, public PhysicsBody, public Collidable {
public:
    explicit Player(const glm::vec3& spawnFeet = glm::vec3(0.0f));

    // Entity
    void spawn(Scene& scene, const GeometryLibrary& geometries) override;
    void update(float dt) override;

    // Collidable
    const Collider& collider() const override { return collider_; }
    bool isStatic() const override { return false; }

    // Horizontal velocity requested by the input this frame (x, z).
    void setMoveVelocity(const glm::vec2& horizontal);
    // Jump impulse m * sqrt(2 g h) when standing on the ground.
    void jump(float gravityMagnitude);

    // After integration: keeps the feet on the terrain (heightAt) and
    // resolves collisions with the static obstacles.
    void resolveContacts(const Terrain& terrain, CollisionWorld& world);

    // Back to the spawn point with zero velocity (visit reset).
    void respawn();
    // Changes the spawn point (the terrain height is known only after it is built).
    void setSpawnPoint(const glm::vec3& feet) { spawnFeet_ = feet; }

    glm::vec3 eyePosition() const;
    bool onGround() const { return onGround_; }

    PlayerSettings settings;

private:
    // Moves the collider to the current position and size.
    void syncCollider();

    glm::vec3 previousPosition_{ 0.0f };

    CylinderCollider collider_;
    glm::vec3 spawnFeet_{0.0f};
    glm::vec2 moveVelocity_{0.0f};
    bool onGround_ = false;
};
