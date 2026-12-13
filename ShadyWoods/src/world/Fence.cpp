#include "world/Fence.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

Fence::Fence(float length, int posts, std::size_t modelObject)
    : StaticProp("Fence"), length_(length), posts_(posts), modelObject_(modelObject) {}

void Fence::spawn(Scene& scene, const GeometryLibrary& geometries) {
    (void)geometries; // unused

    if (modelObject_ != NoSceneObject) {
        // copy of the first fence: same Instances, so the same geometries (no new VAO/VBO)
        sceneObject_ = scene.duplicateObject(modelObject_);
        scene.object(sceneObject_).name = "Fence";
    }
    else {
        sceneObject_ = EnvironmentBuilder::createFence(scene);
    }

    applyPlacement(scene);   // position_ / yawDegrees_ / scale_ given with place()
    updateCollider(scene);   // box around the whole segment
}
