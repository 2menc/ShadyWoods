#include "world/Shed.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "physics/CollisionWorld.h"
#include "world/EnvironmentBuilder.h"

Shed::Shed() : Entity("Shed") {}

void Shed::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: sceneObject_ = EnvironmentBuilder::createShed(scene, geometries.cube,
    //       geometries.cylinder); apply position_ / yawDegrees_; updateColliders(scene).
    (void)scene; (void)geometries;
}

void Shed::place(const glm::vec3& position, float yawDegrees) {
    position_ = position;
    yawDegrees_ = yawDegrees;
}

void Shed::registerColliders(CollisionWorld& world) {
    // TODO: world.add(piece) for every wall piece.
    (void)world;
}

void Shed::unregisterColliders(CollisionWorld& world) {
    // TODO: world.remove(piece) for every wall piece.
    (void)world;
}

void Shed::updateColliders(const Scene& scene) {
    // TODO: walls_[i].setBox(world AABB of the matching wall part).
    (void)scene;
}
