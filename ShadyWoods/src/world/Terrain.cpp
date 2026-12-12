#include "world/Terrain.h"

#include "scene/Scene.h"
#include "procedural/PerlinNoise.h"

Terrain::Terrain(const TerrainSettings& settings) : settings_(settings) {}

void Terrain::build(Scene& scene, const PerlinNoise* noise) {
    sampleHeights(noise);
    geometryIndex_ = scene.addGeometry(this->generateMesh());  

    objectIndex_ = scene.addObject("Ground");
    const std::size_t part = scene.addPart(objectIndex_, geometryIndex_, "Terrain");

    Instance& surface = scene.object(objectIndex_).instances[part];
    surface.color = glm::vec3(0.2f, 0.28f, 0.16f);  // dark green
    surface.useUniformColor = true;
    surface.material.uvTiling = settings_.uvTiling;

    Object& ground = scene.object(objectIndex_);
    ground.selectable = false;
    ground.excludeFromAutoFit = true;
    built_ = true;
}

void Terrain::rebuild(Scene& scene, const PerlinNoise* noise) {
    sampleHeights(noise);
    scene.replaceGeometry(geometryIndex_, generateMesh());   // same index: the Object keeps working
}

float Terrain::heightAt(float x, float z) const {
    if (heights_.empty()) return 0.0f;

    const int res = settings_.resolution;
    const int n = res + 1;
    const float step = settings_.size / res;
    const float half = settings_.size * 0.5f;

    // Position in grid units, clamped inside the terrain.
    const float gx = glm::clamp((x + half) / step, 0.0f, float(res));
    const float gz = glm::clamp((z + half) / step, 0.0f, float(res));

    // Cell (the last row/column belongs to the last cell).
    const int i = std::min(static_cast<int>(gx), res - 1);
    const int j = std::min(static_cast<int>(gz), res - 1);
    const float tx = gx - i;
    const float tz = gz - j;

    const float ha = heights_[j * n + i];             // top-left
    const float hb = heights_[j * n + i + 1];         // top-right
    const float hc = heights_[(j + 1) * n + i];       // bottom-left
    const float hd = heights_[(j + 1) * n + i + 1];   // bottom-right

    // Same split as the GPU triangles (a, c, b) and (b, c, d).
    if (tx + tz <= 1.0f)
        return ha + tx * (hb - ha) + tz * (hc - ha);
    return hd + (1.0f - tx) * (hc - hd) + (1.0f - tz) * (hb - hd);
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
    const int res = settings_.resolution;
    const int n = res + 1;                       // vertices per side
    const float step = settings_.size / res;     // side of one cell
    const float half = settings_.size * 0.5f;

    heights_.assign(static_cast<std::size_t>(n) * n, 0.0f);
    if (noise == nullptr) return;                // no noise: flat terrain

    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) {
            // World position of this vertex (same formula as generateMesh).
            const float x = -half + i * step;
            const float z = -half + j * step;
            heights_[j * n + i] = settings_.amplitude *
                noise->fbm(x * settings_.frequency, z * settings_.frequency, settings_.octaves);
        }
    }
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

            /*
            * FOR FLAT TERRAIN
            v.normal = glm::vec3(0.0f, 1.0f, 0.0f);  // flat for now: always up
            */

            // Slope from the neighbour vertices (clamped at the borders).
            const int il = std::max(i - 1, 0), ir = std::min(i + 1, res);
            const int jd = std::max(j - 1, 0), ju = std::min(j + 1, res);
            const float dhdx = (heights_[j * n + ir] - heights_[j * n + il]) / ((ir - il) * step);
            const float dhdz = (heights_[ju * n + i] - heights_[jd * n + i]) / ((ju - jd) * step);
            v.normal = glm::normalize(glm::vec3(-dhdx, 1.0f, -dhdz));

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
