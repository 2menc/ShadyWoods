#include "mesh/GeometryLibrary.h"

#include "scene/Scene.h"
#include "mesh/ShapeGenerator.h"

GeometryLibrary GeometryLibrary::createDefault(Scene& scene) {
    // TODO: library.cube = scene.addGeometry(ShapeGenerator::cube()); ... for
    //       every primitive (code currently in main.cpp).
    (void)scene;
    return GeometryLibrary{};
}
