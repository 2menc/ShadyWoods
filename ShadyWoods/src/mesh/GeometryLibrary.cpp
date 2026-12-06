#include "mesh/GeometryLibrary.h"

#include "scene/Scene.h"
#include "mesh/ShapeGenerator.h"

GeometryLibrary GeometryLibrary::createDefault(Scene& scene) {
    // TODO: library.cube = scene.addGeometry(ShapeGenerator::cube()); ... for
    //       every primitive (code currently in main.cpp).

    std::size_t cubeGeometry = scene.addGeometry(ShapeGenerator::cube());
    std::size_t planeGeometry = scene.addGeometry(ShapeGenerator::plane());
    std::size_t pyramidGeometry = scene.addGeometry(ShapeGenerator::pyramid());
    std::size_t sphereGeometry = scene.addGeometry(ShapeGenerator::sphere());
    std::size_t torusGeometry = scene.addGeometry(ShapeGenerator::torus());
    std::size_t cylinderGeometry = scene.addGeometry(ShapeGenerator::cylinder());
    std::size_t coneGeometry = scene.addGeometry(ShapeGenerator::cone());

    return GeometryLibrary{ cubeGeometry,planeGeometry,pyramidGeometry,sphereGeometry,torusGeometry,
            cylinderGeometry,coneGeometry };
}
