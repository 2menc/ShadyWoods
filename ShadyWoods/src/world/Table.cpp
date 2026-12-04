#include "world/Table.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"

Table::Table() : StaticProp("Table") {}

void Table::spawn(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: Object "Table" with a cube top and four cube legs, each with its
    //       own local transform and material; applyPlacement; updateCollider.
    (void)scene; (void)geometries;
}
