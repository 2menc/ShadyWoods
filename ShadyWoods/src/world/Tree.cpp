#include "world/Tree.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

Tree::Tree(TreeType type) : StaticProp("Tree"), type_(type) {}

void Tree::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: sceneObject_ = EnvironmentBuilder::createTree(scene, geometries.cylinder,
    //       geometries.sphere, geometries.cone) (one variant per type_),
    //       store trunkPart_, then applyPlacement(scene) and updateCollider(scene).
    (void)scene; (void)geometries;
}

void Tree::updateCollider(const Scene& scene) {
    // TODO: box of the trunk Instance only (trunkPart_) in world space.
    (void)scene;
}
