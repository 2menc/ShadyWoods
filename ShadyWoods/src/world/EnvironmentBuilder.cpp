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
    return scene.addObject("Tree");
}

std::size_t EnvironmentBuilder::createFence(
    Scene& scene
) {
    TextureLibrary textures;

    ObjLoader::loadInto(scene, textures, "models/fence.obj", false);

    return scene.objectCount() - 1;
}

std::size_t EnvironmentBuilder::createShed(
    Scene& scene
) {
    TextureLibrary textures;

    ObjLoader::loadInto(scene, textures, "models/shed.obj", false);

    const std::size_t shed = scene.objectCount() - 1;

    for (Instance& part : scene.object(shed).instances) {
        std::shared_ptr<Texture2D> wood;

        if (part.name == "Floor") {
            wood = textures.load("textures/shed/shedFloor.png");
        }
        else if (part.name == "Roof") {
            wood = textures.load("textures/shed/shedRoof.png");
        }
        else {
            wood = textures.load("textures/shed/shedWood.png");
        }

        part.material.diffuseTexture = wood;
        part.material.useTexture = true;
        part.material.diffuseColor = glm::vec3(1.0f);   // white: show the image with its own colors
    }

    return shed;
}

std::size_t EnvironmentBuilder::createMoon(
    Scene& scene,
    std::size_t sphereGeometry
) {
    TextureLibrary textures;

    std::size_t moon = scene.addObject("Moon");
    scene.addPart(moon, sphereGeometry, "Disc");

    std::shared_ptr<Texture2D> moonTexture = textures.load("textures/moon.png");   // loaded once

    for (Instance& part : scene.object(moon).instances) {
        part.material.diffuseTexture = moonTexture;
        part.material.useTexture = true;
        part.material.diffuseColor = glm::vec3(0.7f);   // a little bit darker
    }
    return moon;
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