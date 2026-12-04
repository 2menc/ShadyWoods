#pragma once

#include "world/StaticProp.h"

// Table inside the shed: top + four legs (compound object required by the
// project specification). It is the "furniture" obstacle of the demo.
class Table : public StaticProp {
public:
    Table();

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;
};
