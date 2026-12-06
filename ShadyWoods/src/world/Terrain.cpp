#include "world/Terrain.h"

#include "scene/Scene.h"
#include "procedural/PerlinNoise.h"

Terrain::Terrain(const TerrainSettings& settings) : settings_(settings) {}

void Terrain::build(Scene& scene, const PerlinNoise* noise) {
    // TODO: sampleHeights(noise), add the Geometry from generateMesh(),
    //       create the "Ground" Object (not selectable), set the material
    //       UV tiling and store objectIndex_ / geometryIndex_.
    (void)scene; (void)noise;
}

void Terrain::rebuild(Scene& scene, const PerlinNoise* noise) {
    // TODO: sampleHeights(noise) and scene.replaceGeometry(geometryIndex_, generateMesh()).
    (void)scene; (void)noise;
}

float Terrain::heightAt(float x, float z) const {
    // TODO: bilinear interpolation of heights_ in the grid cell containing (x, z),
    //       so the result matches the surface drawn by the GPU.
    (void)x; (void)z;
    return 0.0f;
}

glm::vec3 Terrain::normalAt(float x, float z) const {
    // TODO: N = normalize(-dh/dx, 1, -dh/dz) with central differences.
    (void)x; (void)z;
    return glm::vec3(0.0f, 1.0f, 0.0f);
}

bool Terrain::contains(float x, float z) const {
    // TODO: |x| and |z| must not exceed settings_.size / 2.
    (void)x; (void)z;
    return true;
}

void Terrain::sampleHeights(const PerlinNoise* noise) {
    // TODO: h = amplitude * noise->fbm(x * frequency, z * frequency, octaves)
    //       for each grid vertex (0 when noise is null).
    (void)noise;
}

MeshData Terrain::generateMesh() const {
    // TODO: (resolution + 1)^2 vertices, 2 triangles per cell (CCW seen from above).

    return MeshData{};
}
