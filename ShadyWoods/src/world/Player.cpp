#include "world/Player.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/Terrain.h"
#include "physics/CollisionWorld.h"

Player::Player(const glm::vec3& spawnFeet)
    : Entity("Player"), spawnFeet_(spawnFeet) {
    position_ = spawnFeet;
    syncCollider();
}

void Player::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: debug Object "Player" with a cylinder scaled to (radius, height / 2, radius),
    //       hidden in first person and visible only in free camera mode.
    (void)scene; (void)geometries;
}

void Player::update(float dt) {
    // TODO: copy moveVelocity_ into velocity_.x / velocity_.z before integration
    //       and keep the debug Object aligned with position_.
    (void)dt;
}

void Player::setMoveVelocity(const glm::vec2& horizontal) {
    moveVelocity_ = horizontal;
}

void Player::jump(float gravityMagnitude) {
    // TODO: if onGround_, addImpulse((0, mass * sqrt(2 * g * jumpHeight), 0)).
    (void)gravityMagnitude;
}

void Player::resolveContacts(const Terrain& terrain, CollisionWorld& world) {
    // TODO: 1. ground: if position_.y < terrain.heightAt(x, z) put the feet on it,
    //          set velocity_.y = 0 and onGround_ = true;
    //       2. obstacles: world.resolveMovement(*this, collider_, delta);
    //       3. syncCollider().
    (void)terrain; (void)world;
}

void Player::respawn() {
    // TODO: position_ = spawnFeet_, velocity_ = 0, onGround_ = false, syncCollider().
}

glm::vec3 Player::eyePosition() const {
    return position_ + glm::vec3(0.0f, settings.eyeHeight, 0.0f);
}

void Player::syncCollider() {
    // TODO: collider_ = CylinderCollider(position_, settings.radius, settings.height).
}
