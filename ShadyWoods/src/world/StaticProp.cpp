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
    AABB combined;  // accumulator
    bool first = true;  // the first box gets copied as it is

    for (const auto& part : scene.object(sceneObject_).instances) {
        if (!part.visible) continue;

        const Geometry& geometry = scene.geometry(part.geometryIndex);

        AABB localBounds;
        localBounds.max = geometry.boundsMax();
        localBounds.min = geometry.boundsMin();        

        AABB worldBox = AABB::fromTransformedBox(localBounds, scene.worldMatrix(sceneObject_, part));
        
        if (first) {
            combined = worldBox;
            first = false;
        }
        else {
            combined.min = glm::min(combined.min, worldBox.min);
            combined.max = glm::max(combined.max, worldBox.max);
        }
    }
    if (! first) {
        collider_.box = combined;
    }
    // no visible parts (e.g. model not loaded): nothing to hit
    setCollisionEnabled(!first);
}

void StaticProp::applyPlacement(Scene& scene) const {
    scene.object(sceneObject_).setTRS(position_, glm::vec3(0.0f, yawDegrees_, 0.0f), glm::vec3(scale_));
}

void StaticProp::setPosition(glm::vec3 position, Scene& scene) {
    this->position_ = position;

    applyPlacement(scene);
    updateCollider(scene);
}