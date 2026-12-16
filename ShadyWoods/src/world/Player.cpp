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
    previousPosition_ = position_;

    velocity_.x = moveVelocity_.x;
    velocity_.z = moveVelocity_.y;  
}

void Player::setMoveVelocity(const glm::vec2& horizontal) {
    moveVelocity_ = horizontal;
}

void Player::jump(float gravityMagnitude) {
    if (onGround_) {
        this->addImpulse({ 0, this->mass_ * sqrt(2 * gravityMagnitude * settings.jumpHeight), 0 });
        onGround_ = false;
    }
}

void Player::resolveContacts(const Terrain& terrain, CollisionWorld& world) {
    onGround_ = false;

    // Vertical move (jump / fall) against the obstacles, e.g. the shed roof:
    // if the new height intersects a box, go back to the previous height.
    const CylinderCollider vertical(
        glm::vec3(previousPosition_.x, position_.y, previousPosition_.z),
        settings.radius, settings.height);
    if (world.collides(vertical, this)) {
        if (velocity_.y < 0.0f) onGround_ = true;   // landed on top of an obstacle
        position_.y = previousPosition_.y;
        velocity_.y = 0.0f;
    }

    glm::vec3 delta = position_ - previousPosition_;
    delta.y = 0.0f;
    const CylinderCollider start(
        glm::vec3(previousPosition_.x, position_.y, previousPosition_.z),
        settings.radius, settings.height);
    position_ = world.resolveMovement(*this, start, delta);

    const float currentTerrainHeight = terrain.heightAt(position_.x, position_.z);
    if (this->position_.y < currentTerrainHeight) {
        this->position_.y = currentTerrainHeight;
        this->velocity_.y = 0.0f;
        this->onGround_ = true;
    }

    this->syncCollider();
}

void Player::respawn() {
    this->position_ = spawnFeet_;
    this->velocity_ = { 0.0f, 0.0f, 0.0f };
    this->onGround_ = false;
    this->syncCollider();
}

glm::vec3 Player::eyePosition() const {
    return position_ + glm::vec3(0.0f, settings.eyeHeight, 0.0f);
}

void Player::syncCollider() {
    this->collider_ = CylinderCollider(this->position_, settings.radius, settings.height);
}
