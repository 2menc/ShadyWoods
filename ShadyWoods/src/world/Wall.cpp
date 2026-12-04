#include "world/Wall.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"

Wall::Wall(const glm::vec3& size) : StaticProp("Wall"), size_(size) {}

void Wall::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: Object with one cube part scaled to size_ / 2 (the cube spans [-1, 1]),
    //       lifted by size_.y / 2; applyPlacement(scene); updateCollider(scene).
    (void)scene; (void)geometries;
}
