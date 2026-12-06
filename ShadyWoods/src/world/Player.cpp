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

    this->sceneObject_ = scene.addObject("Player");
    
    const std::size_t part = scene.addPart(this->sceneObject_, geometries.cylinder, "Body");
    

    Instance& body = scene.object(this->sceneObject_).instances[part];
    body.setTRS(
        glm::vec3(0.0f, settings.height, 0.0f),
        glm::vec3(0.0f),
        glm::vec3(settings.radius, settings.height, settings.radius)
    );
    body.color = glm::vec3(0.9f, 0.6f, 0.2f);
    body.useUniformColor = true;

    Object& obj = scene.object(sceneObject_);
    obj.setTRS(position_);
    obj.visible = false;
    obj.selectable = false;
}

void Player::update(float dt) {
    (void)dt;
    velocity_.x = moveVelocity_.x;
    velocity_.z = moveVelocity_.y;  
}

void Player::setMoveVelocity(const glm::vec2& horizontal) {
    moveVelocity_ = horizontal;
}

void Player::jump(float gravityMagnitude) {
    // TODO: if onGround_, addImpulse((0, mass * sqrt(2 * g * jumpHeight), 0)).
    (void)gravityMagnitude;
}

void Player::resolveContacts(const Terrain& terrain, CollisionWorld& world) {
    const float currentTerrainHeight = terrain.heightAt(position_.x, position_.z);
    if (this->position_.y < currentTerrainHeight) {
        this->position_.y = currentTerrainHeight;
        this->velocity_.y = 0.0f;
        this->onGround_ = true;
    }

    world.resolveMovement(*this, this->collider_, this->accumulatedForce_);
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
