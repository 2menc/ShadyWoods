#pragma once
#include <cstddef>
#include "rendering/TextureLibrary.h"

class Scene;

// Builds compound objects in their local reference frame.
// The position in the scene is chosen by the caller through Object::setTRS().
class EnvironmentBuilder {
public:

    static std::size_t createTree(
        Scene& scene
    );

    static std::size_t createFence(
        Scene& scene
    );

    static std::size_t createShed(
        Scene& scene
    );

    static std::size_t createMoon(
        Scene& scene,
        std::size_t sphereGeometry
    );
};
