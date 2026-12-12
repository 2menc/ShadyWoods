#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include <glm/glm.hpp>

class Tree;
class Terrain;
class PerlinNoise;

// Parameters of the tree distribution; editable from the GUI in real time.
struct ForestSettings {
    std::uint32_t seed = 1337;   // seed of the density noise
    float frequency = 0.12f;     // density noise frequency (about 1 / patch size) -- higher = bigger forests
    int octaves = 3;
    float threshold = -0.015f;      // a tree is placed where density > threshold (how much of hte map is "forest")  --  lower = more trees
    float cellSize = 5.0f;       // grid cell side: at most one tree per cell
    float jitter = 0.8f;         // random offset inside the cell (0..1 of the cell)
    float minScale = 0.8f;
    float maxScale = 1.4f;
    bool autoRegenerate = false; // regenerate on every slider change
    float biomeFrequency = 0.01f;  // low frequency = large areas of the same tree type
    float deadBelow = -0.09f;       // biome < deadBelow -> Dead trees
    float pineAbove = 0.05f;        // biome > pineAbove -> Pines, otherwise Round trees
};

// Decides WHERE trees grow: Perlin density on a grid of cells, random
// jitter, tree type from a second noise channel, scale from the density,
// no trees inside the exclusion zones (paths, shed, launch pad).
// It only returns placed Tree objects: spawning them in the scene and
// registering their colliders is the job of World.
class ForestGenerator {
public:
    explicit ForestGenerator(const ForestSettings& settings = ForestSettings{});

    std::vector<std::unique_ptr<Tree>> generate(const Terrain& terrain,
                                                const PerlinNoise& densityNoise) const;

    // Circular area where no tree may grow.
    void addExclusionZone(const glm::vec2& center, float radius);
    void clearExclusionZones();

    ForestSettings& settings() { return settings_; }
    const ForestSettings& settings() const { return settings_; }

private:
    bool isExcluded(const glm::vec2& point) const;

    struct ExclusionZone {
        glm::vec2 center{0.0f};
        float radius = 0.0f;
    };


    ForestSettings settings_;
    std::vector<ExclusionZone> exclusionZones_;
};
