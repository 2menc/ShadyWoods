#include "world/Shed.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "physics/CollisionWorld.h"
#include "world/EnvironmentBuilder.h"
#include "mesh/ObjLoader.h"

Shed::Shed() : Entity("Shed") {}

void Shed::spawn(Scene& scene, const GeometryLibrary& geometries) {
    sceneObject_ = EnvironmentBuilder::createShed(scene);
    Object& shed = scene.object(sceneObject_);

    shed.setTRS(
        position_,
        glm::vec3(0.0f, yawDegrees_, 0.0f),
        glm::vec3(1.0f)
    );

    // a bit darker than the textures; specular and shininess stay the ones of shed.mtl
    for (Instance& part : scene.object(sceneObject_).instances) {
        part.material.diffuseColor = glm::vec3(0.6f);
    }

    updateColliders(scene);
}

void Shed::place(const glm::vec3& position, float yawDegrees) {
    position_ = position;
    yawDegrees_ = yawDegrees;
}

void Shed::registerColliders(CollisionWorld& world) {
    for (std::size_t i = 0; i < wallCount_; ++i) world.add(walls_[i]);
}

void Shed::unregisterColliders(CollisionWorld& world) {
    for (std::size_t i = 0; i < wallCount_; ++i) world.remove(walls_[i]);
}

void Shed::updateColliders(const Scene& scene) {
    wallCount_ = 0;

    for (const Instance& part : scene.object(sceneObject_).instances) {
        if (!part.visible || wallCount_ >= WallPieces) continue;

        const Geometry& geometry = scene.geometry(part.geometryIndex);
        AABB localBox;
        localBox.min = geometry.boundsMin();
        localBox.max = geometry.boundsMax();
        const AABB worldBox = AABB::fromTransformedBox(localBox, scene.worldMatrix(sceneObject_, part));

        // Flat parts (floor) would block the door: the player stands inside them
        if (worldBox.max.y - worldBox.min.y < 0.3f) continue;
        // The box of the door frame covers the whole opening: it would close the door
        if (part.name == "Door_Frame") continue;

        walls_[wallCount_].setBox(worldBox);
        wallCount_++;

    }
}
