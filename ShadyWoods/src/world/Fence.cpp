#include "world/Fence.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

Fence::Fence(float length, int posts) : StaticProp("Fence"), length_(length), posts_(posts) {}

void Fence::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: sceneObject_ = EnvironmentBuilder::createFence(scene, geometries.cube,
    //       geometries.cylinder) using length_ and posts_; applyPlacement; updateCollider.
    (void)scene; (void)geometries;
}
