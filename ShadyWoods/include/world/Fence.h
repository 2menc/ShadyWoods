#pragma once

#include "world/StaticProp.h"

// Fence segment: posts (cylinders) and rails (thin cubes) sharing the
// segment transform. Used along the border of the map.
class Fence : public StaticProp {
public:
    explicit Fence(float length = 6.0f, int posts = 4);

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;

    float length() const { return length_; }

private:
    float length_;
    int posts_;
};
