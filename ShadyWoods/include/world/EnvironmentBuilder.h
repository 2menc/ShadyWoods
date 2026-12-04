#pragma once
#include <cstddef>
#include "rendering/TextureLibrary.h"

class Scene;

// Builds compound objects in their local reference frame.
// The position in the scene is chosen by the caller through Object::setTRS().
class EnvironmentBuilder {
public:
    static std::size_t createTree(
        Scene& scene,
        std::size_t cylinderGeometry,
        std::size_t sphereGeometry,
        std::size_t coneGeometry
    );
    static std::size_t createRoad(
        Scene& scene,
        std::size_t cubeGeometry,
        float width,
        float length
    );

    static std::size_t createFence(
        Scene& scene,
        std::size_t cubeGeometry,
        std::size_t cylinderGeometry
    );

    static std::size_t createShed(
        Scene& scene,
        std::size_t cubeGeometry,
        std::size_t cylinderGeometry
    );

    static std::size_t createGround(
        Scene& scene,
        std::size_t planeGeometry,
        float size
    );

    static void createScene(Scene& scene, std::size_t cubeGeometry, std::size_t planeGeometry,
        std::size_t sphereGeometry, std::size_t cylinderGeometry,
        TextureLibrary& textures, float roadWidth, float roadLength,
        int buildingsPerRow, int buildingsPerColumn, float buildingSpacing);


   };
