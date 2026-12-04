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
};
