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

void EnvironmentBuilder::createScene(
    Scene& scene, std::size_t cubeGeometry, std::size_t sphereGeometry, std::size_t cylinderGeometry,
    TextureLibrary& textures, float roadWidth, float roadLength,
    int buildingsPerRow, int buildingsPerColumn, float buildingSpacing)
{
    // TODO: build the forest scene here (ground, roads, trees, fence, shed).
}
