#include "world/Fence.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

Fence::Fence(float length, int posts) : StaticProp("Fence"), length_(length), posts_(posts) {}

void Fence::spawn(Scene& scene, const GeometryLibrary& geometries) {
    (void)geometries; // unused

    sceneObject_ = EnvironmentBuilder::createFence(scene);
    Object& fence = scene.object(sceneObject_);

    applyPlacement(scene);   // position_ / yawDegrees_ / scale_ given with place()
    updateCollider(scene);   // box around the whole segment
}
