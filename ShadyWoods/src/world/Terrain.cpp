#include "world/Terrain.h"

#include "scene/Scene.h"
#include "procedural/PerlinNoise.h"

Terrain::Terrain(const TerrainSettings& settings) : settings_(settings) {}

void Terrain::build(Scene& scene, const PerlinNoise* noise) {
    // sampleHeights(noise), add the Geometry from generateMesh(),
    //       create the "Ground" Object (not selectable), set the material
    //       UV tiling and store objectIndex_ / geometryIndex_.
    (void)scene; (void)noise;

    sampleHeights(noise);
    geometryIndex_ = scene.addGeometry(this->generateMesh());  

    objectIndex_ = scene.addObject("Ground");
    const std::size_t part = scene.addPart(objectIndex_, geometryIndex_, "Terrain");

    Instance& surface = scene.object(objectIndex_).instances[part];
    surface.color = glm::vec3(0.2f, 0.28f, 0.16f);  // dark green
    surface.useUniformColor = true;
    surface.material.uvTiling = settings_.uvTiling;
    surface.material.specularColor = glm::vec3(0.08f);
    surface.material.shininess = 8.0f;

    Object& ground = scene.object(objectIndex_);
    ground.selectable = false;
    ground.excludeFromAutoFit = true;
    built_ = true;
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
    // h = amplitude * noise->fbm(x * frequency, z * frequency, octaves)
    //       for each grid vertex (0 when noise is null).
    (void)noise;

    const int n = settings_.resolution + 1;
    heights_.assign(static_cast<std::size_t>(n) * n, 0.0f); // for now an array full of 0: flat terrain
}

MeshData Terrain::generateMesh() const {
    // (resolution + 1)^2 vertices, 2 triangles per cell.

    MeshData mesh;

    const int res = settings_.resolution;
    const int n = res + 1;                         // vertices per side
    const float step = settings_.size / res;       // side of one cell
    const float half = settings_.size * 0.5f;      // grid centered at the origin

    mesh.vertices.reserve(static_cast<std::size_t>(n) * n);
    for (int j = 0; j < n; ++j) {          // rows along Z
        for (int i = 0; i < n; ++i) {      // columns along X
            Vertex v;

            v.position = glm::vec3(
                -half + i * step,
                heights_[j * n + i],
                -half + j * step
            );

            v.normal = glm::vec3(0.0f, 1.0f, 0.0f);  // flat for now: always up
            v.texCoord = glm::vec2(float(i) / res, float(j) / res); // [0, 1]
            mesh.vertices.push_back(v);
        }
    }

    // indexes: 2 triangles per cell
    mesh.indices.reserve(static_cast<std::size_t>(6) * res * res);
    for (int j = 0; j < res; ++j) {        // cells, not vertices: res per side
        for (int i = 0; i < res; ++i) {
            const unsigned a = static_cast<unsigned>(j * n + i);   // top-left
            const unsigned b = a + 1;                              // top-right
            const unsigned c = a + static_cast<unsigned>(n);       // bottom-left
            const unsigned d = c + 1;                              // bottom-right
            mesh.indices.insert(mesh.indices.end(), { a, c, b, b, c, d });
        }
    }
    return mesh;
}
