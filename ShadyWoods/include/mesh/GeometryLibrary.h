#pragma once

#include <cstddef>

class Scene;

// Indices of the shared procedural Geometries stored in the Scene.
// Created once at startup and passed around instead of long lists of
// 'cubeGeometry, sphereGeometry, ...' parameters. Every entity reuses
// these meshes: no geometry is duplicated per instance.
struct GeometryLibrary {
    std::size_t cube = 0;
    std::size_t plane = 0;
    std::size_t pyramid = 0;
    std::size_t sphere = 0;
    std::size_t torus = 0;
    std::size_t cylinder = 0;
    std::size_t cone = 0;

    // Adds the ShapeGenerator primitives to the scene and stores their indices.
    static GeometryLibrary createDefault(Scene& scene);
};
