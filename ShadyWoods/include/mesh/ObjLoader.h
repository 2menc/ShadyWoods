#pragma once
#include "scene/Scene.h"
#include "rendering/TextureLibrary.h"
#include <string>
#include <vector>

class ObjLoader {
public:
    // Imports an OBJ as one Object with several Instances and shared Geometries.
    // Returns the local indices of the parts of the new Object.
    static std::vector<std::size_t> loadInto(Scene& scene, TextureLibrary& textures,
                                              const std::string& filename, bool normalize=true);
};
