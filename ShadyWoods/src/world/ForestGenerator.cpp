#include "world/ForestGenerator.h"

#include <random>
#include <algorithm>
#include <glm/glm.hpp>

#include "world/Tree.h"
#include "world/Terrain.h"
#include "procedural/PerlinNoise.h"

ForestGenerator::ForestGenerator(const ForestSettings& settings) : settings_(settings) {}

std::vector<std::unique_ptr<Tree>> ForestGenerator::generate(const Terrain& terrain,
                                                             const PerlinNoise& densityNoise) const {

    std::vector<std::unique_ptr<Tree>> trees;
    const ForestSettings& s  = settings_;

    for (int j = -terrain.settings().size / 2; j < terrain.settings().size/2; j+=s.cellSize) {
        for (int i = -terrain.settings().size / 2; i < terrain.settings().size/2; i+=s.cellSize) {

            glm::vec3 newPosition(glm::vec3(i, terrain.heightAt(i, j), j));

            if (newPosition.x == 0 || newPosition.z == 0) { continue; }
            
            float density = densityNoise.fbm((i + 123.4f) * s.frequency, (j + 567.8f) * s.frequency, s.octaves);
            if (density <= s.threshold || isExcluded(glm::vec2(i, j))) continue;

            const float biome = densityNoise.fbm((i + 1000.0f) * s.biomeFrequency,
                (j + 1000.0f) * s.biomeFrequency, 2);

            TreeType treeType = TreeType::Round;
            if (biome < s.deadBelow) {
                treeType = TreeType::Dead;
            } else if (biome > s.pineAbove) {
                treeType = TreeType::Pine;
            }

            auto tree = std::make_unique<Tree>(treeType);
            tree->place(newPosition);
            trees.push_back(std::move(tree));
        }
    }
    std::cout << "LOG: loaded " << trees.size() << " trees\n";
    return trees;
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
