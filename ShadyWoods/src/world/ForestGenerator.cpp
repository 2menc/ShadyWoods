#include "world/ForestGenerator.h"

#include "world/Tree.h"
#include "world/Terrain.h"
#include "procedural/PerlinNoise.h"

ForestGenerator::ForestGenerator(const ForestSettings& settings) : settings_(settings) {}

std::vector<std::unique_ptr<Tree>> ForestGenerator::generate(const Terrain& terrain,
                                                             const PerlinNoise& densityNoise) const {
    // TODO: for each cell of the terrain grid:
    //       density = densityNoise.fbm(x * frequency, z * frequency, octaves);
    //       skip if density <= threshold or isExcluded();
    //       jitter the position, pick the TreeType, scale from density,
    //       y = terrain.heightAt(x, z), tree->place(...).
    (void)terrain; (void)densityNoise;
    return {};
}

void ForestGenerator::addExclusionZone(const glm::vec2& center, float radius) {
    exclusionZones_.push_back({center, radius});
}

void ForestGenerator::clearExclusionZones() {
    exclusionZones_.clear();
}

bool ForestGenerator::isExcluded(const glm::vec2& point) const {
    // TODO: true if point is inside any exclusion zone.
    (void)point;
    return false;
}
