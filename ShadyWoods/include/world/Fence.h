#pragma once

#include "world/StaticProp.h"

// Fence segment: posts (cylinders) and rails (thin cubes) sharing the
// segment transform. Used along the border of the map.
class Fence : public StaticProp {
public:
    // modelObject: Object of a fence already in the scene to copy (its geometries are reused),
    // NoSceneObject = load the model from the .obj
    explicit Fence(float length = 6.0f, int posts = 4, std::size_t modelObject = NoSceneObject);

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;

    float length() const { return length_; }

private:
    float length_;
    int posts_;
    std::size_t modelObject_;
};
