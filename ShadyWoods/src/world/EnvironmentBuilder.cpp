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

    try {
        ObjLoader::loadInto(scene, textures, "models/fence.obj", false);
    }
    catch (const std::exception& e) {
        // the program goes on without the fence: empty Object, no collider
        std::cerr << "Fence: " << e.what() << '\n';
        return scene.addObject("Fence");
    }

    return scene.objectCount() - 1;
}

std::size_t EnvironmentBuilder::createShed(
    Scene& scene
) {
    TextureLibrary textures;

    try {
        ObjLoader::loadInto(scene, textures, "models/shed.obj", false);
    }
    catch (const std::exception& e) {
        std::cerr << "Shed: " << e.what() << '\n';
        return scene.addObject("Shed");
    }

    const std::size_t shed = scene.objectCount() - 1;

    for (Instance& part : scene.object(shed).instances) {
        std::string path = "textures/shed/shedWood.png";
        if (part.name == "Floor") {
            path = "textures/shed/shedFloor.png";
        }
        else if (part.name == "Roof") {
            path = "textures/shed/shedRoof.png";
        }

        try {
            part.material.diffuseTexture = textures.load(path);
            part.material.useTexture = true;
            part.material.diffuseColor = glm::vec3(1.0f);   // white: show the image with its own colors
        }
        catch (const std::exception& e) {
            // missing image: the part keeps the color of shed.mtl
            std::cerr << "Shed: " << e.what() << '\n';
        }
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

    std::shared_ptr<Texture2D> moonTexture;   // loaded once
    try {
        moonTexture = textures.load("textures/moon.png");
    }
    catch (const std::exception& e) {
        std::cerr << "Moon: " << e.what() << '\n';   // the disc stays white
    }

    for (Instance& part : scene.object(moon).instances) {
        part.material.diffuseTexture = moonTexture;
        part.material.useTexture = static_cast<bool>(moonTexture);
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