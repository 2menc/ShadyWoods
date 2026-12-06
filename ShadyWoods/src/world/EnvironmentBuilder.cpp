#include "world/EnvironmentBuilder.h"
#include "scene/Scene.h"
#include "mesh/ShapeGenerator.h"
#include "mesh/ObjLoader.h"
#include "rendering/TextureLibrary.h"
#include <glm/glm.hpp>
#include <iostream>
#include <stdexcept>

std::size_t EnvironmentBuilder::createTree(
    Scene& scene,
    std::size_t cylinderGeometry,
    std::size_t sphereGeometry,
    std::size_t coneGeometry
)
{
    const std::size_t treeID = scene.addObject("Tree");

    // local parts indexes

    return -1;
}

std::size_t EnvironmentBuilder::createRoad(
    Scene& scene,
    std::size_t cubeGeometry,
    float width,
    float length)
{

    return -1;
}

std::size_t EnvironmentBuilder::createFence(
    Scene& scene,
    std::size_t cubeGeometry,
    std::size_t cylinderGeometry
) {

    return -1;
}

std::size_t EnvironmentBuilder::createShed(
    Scene& scene,
    std::size_t cubeGeometry,
    std::size_t cylinderGeometry
) {

    return -1;
}

std::size_t EnvironmentBuilder::createGround(
    Scene& scene,
    std::size_t planeGeometry,
    float size
) {
    const std::size_t groundID = scene.addObject("Ground");
    const std::size_t terrainID = scene.addPart(groundID, planeGeometry, "Terrain");    // local

    Instance& plane = scene.object(groundID).instances[terrainID];
    plane.setTRS(
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f),
        glm::vec3(size, 1.0f, size));
    plane.color = glm::vec3(0.78f, 0.49f, 0.31f);
    plane.useUniformColor = true;

    scene.object(groundID).selectable = false;

    return groundID;
}

void EnvironmentBuilder::createScene(Scene& scene, std::size_t cubeGeometry, std::size_t planeGeometry,
    std::size_t sphereGeometry, std::size_t cylinderGeometry,
    TextureLibrary& textures, float roadWidth, float roadLength,
    int buildingsPerRow, int buildingsPerColumn, float buildingSpacing)
{
    // TODO: build the forest scene here (ground, roads, trees, fence, shed).
    createGround(scene, planeGeometry, 200.0f);
}
