#pragma once

#include <cstddef>
#include <vector>
#include <glm/glm.hpp>

#include "mesh/MeshData.h"

class Scene;
class PerlinNoise;

// Parameters that shape the terrain; editable from the GUI.
struct TerrainSettings {
    float size = 150.0f;      // side length in world units (square centered at the origin)
    int resolution = 50;     // cells per side: (resolution + 1)^2 vertices
    float amplitude = 20.0f;   // maximum hill height; 0 = flat ground   -- n=6 -> hills from -6m to +6m
    float frequency = 0.02f;  // noise frequency (about 1 / hill width)
    int octaves = 4;          // fBm layers
    glm::vec2 uvTiling{40.0f, 40.0f};
};

// Height-field ground built as a subdivided grid (needed by Gouraud shading
// and by the Perlin hills). Every system that needs the ground height
// (player gravity, tree placement, collisions) must use heightAt() only:
// flat today, noise-based later, without changing the callers.
class Terrain {
public:
    Terrain() = default;
    explicit Terrain(const TerrainSettings& settings);

    // Creates the ground Object and its Geometry in the scene.
    // With 'noise' == nullptr the terrain is flat.
    void build(Scene& scene, const PerlinNoise* noise = nullptr);
    // Recomputes heights and mesh after a settings change,
    // reusing the same Geometry index (Scene::replaceGeometry).
    void rebuild(Scene& scene, const PerlinNoise* noise = nullptr);

    // Ground height at world (x, z).
    float heightAt(float x, float z) const;
    // Ground normal at world (x, z), from finite differences of heightAt().
    glm::vec3 normalAt(float x, float z) const;
    // True if (x, z) lies inside the terrain square.
    bool contains(float x, float z) const;

    TerrainSettings& settings() { return settings_; }
    const TerrainSettings& settings() const { return settings_; }
    std::size_t objectIndex() const { return objectIndex_; }
    bool isBuilt() const { return built_; }

    glm::vec3 findFlatSpot(float radius, float margin) const;

private:
    // Fills heights_ by sampling the noise on the grid vertices.
    void sampleHeights(const PerlinNoise* noise);
    // Grid mesh: positions from heights_, normals, UVs scaled by uvTiling.
    MeshData generateMesh() const;

    TerrainSettings settings_;
    std::vector<float> heights_;   // (resolution + 1)^2 samples, row-major
    std::size_t objectIndex_ = 0;
    std::size_t geometryIndex_ = 0;
    bool built_ = false;
};
