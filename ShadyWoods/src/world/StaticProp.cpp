#include "world/StaticProp.h"

#include <utility>

#include "scene/Scene.h"

StaticProp::StaticProp(std::string name) : Entity(std::move(name)) {}

void StaticProp::place(const glm::vec3& position, float yawDegrees, float scale) {
    position_ = position;
    yawDegrees_ = yawDegrees;
    scale_ = scale;
}

void StaticProp::updateCollider(const Scene& scene) {
    // TODO: union of AABB::fromTransformedBox(geometry bounds, worldMatrix)
    //       for every visible part of sceneObject_.
    (void)scene;
}

void StaticProp::applyPlacement(Scene& scene) const {
    // TODO: scene.object(sceneObject_).setTRS(position_, (0, yaw, 0), vec3(scale_)).
    (void)scene;
}

void StaticProp::setPosition(glm::vec3 position, Scene& scene) {
    this->position_ = position;

    applyPlacement(scene);
    updateCollider(scene);
}