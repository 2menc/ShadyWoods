#pragma once

#include "world/StaticProp.h"

enum class TreeType {
    Pine,    // cylinder trunk + stacked cones
    Round,   // cylinder trunk + spheres
    Dead     // cylinder trunk + tilted cylinders (branches)
};

// A tree: compound object (trunk + crown parts with their own transforms
// and materials). Only the trunk collides, so the player can walk under the crown.
class Tree : public StaticProp {
public:
    explicit Tree(TreeType type = TreeType::Pine);

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;
    // Collider limited to the trunk part.
    void updateCollider(const Scene& scene) override;

    TreeType type() const { return type_; }

private:
    TreeType type_;
    std::size_t trunkPart_ = 0;   // local index of the trunk Instance

    const glm::vec3 aliveTrunkColor = glm::vec3(0.396f, 0.337f, 0.361f);
    const glm::vec3 pineTrunkColor = glm::vec3(0.271f, 0.188f, 0.141f);
    const glm::vec3 deadTrunkColor = glm::vec3(0.38f, 0.33f, 0.29f);
    const glm::vec3 leavesColor = glm::vec3(0.10f, 0.45f, 0.1f);
    const glm::vec3 pineLeavesColor = glm::vec3(0.10f, 0.35f, 0.15f);
};
