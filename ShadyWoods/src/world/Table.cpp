#include "world/Table.h"

#include <string>

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"

Table::Table() : StaticProp("Table") {}

void Table::spawn(Scene& scene, const GeometryLibrary& geometries) {
    sceneObject_ = scene.addObject("Table");

    // the cube goes from -1 to 1, so the scale is half of the real size
    // top: 1.6 x 0.1 x 1.0, at 0.85 from the ground
    const std::size_t topPart = scene.addPart(sceneObject_, geometries.cube, "Top");
    Instance& top = scene.object(sceneObject_).instances[topPart];
    top.setTRS(
        glm::vec3(0.0f, 0.85f, 0.0f),
        glm::vec3(0.0f),
        glm::vec3(0.8f, 0.05f, 0.5f)
    );
    top.color = glm::vec3(0.55f, 0.35f, 0.18f);   // varnished wood
    top.useUniformColor = true;
    top.material.specularColor = glm::vec3(0.4f);
    top.material.shininess = 32.0f;

    // four legs, one for each corner of the top
    const glm::vec2 corners[4] = {
        { 0.7f,  0.4f }, { -0.7f,  0.4f },
        { 0.7f, -0.4f }, { -0.7f, -0.4f }
    };
    for (int k = 0; k < 4; k++) {
        const std::size_t legPart = scene.addPart(sceneObject_, geometries.cube, "Leg" + std::to_string(k + 1));
        Instance& leg = scene.object(sceneObject_).instances[legPart];
        leg.setTRS(
            glm::vec3(corners[k].x, 0.4f, corners[k].y),
            glm::vec3(0.0f),
            glm::vec3(0.05f, 0.4f, 0.05f)
        );
        leg.color = glm::vec3(0.25f, 0.15f, 0.08f);   // darker and matte
        leg.useUniformColor = true;
        leg.material.specularColor = glm::vec3(0.05f);
        leg.material.shininess = 4.0f;
    }

    // glass ball on the table: very shiny, it is the object to compare Phong and Blinn-Phong
    const std::size_t ballPart = scene.addPart(sceneObject_, geometries.sphere, "Ball");
    Instance& ball = scene.object(sceneObject_).instances[ballPart];
    ball.setTRS(
        glm::vec3(0.3f, 1.05f, 0.1f),   // radius 0.15, sitting on the top (0.9)
        glm::vec3(0.0f),
        glm::vec3(0.15f)
    );
    ball.color = glm::vec3(0.25f, 0.4f, 0.8f);
    ball.useUniformColor = true;
    ball.material.specularColor = glm::vec3(1.0f);
    ball.material.shininess = 96.0f;

    applyPlacement(scene);
    updateCollider(scene);   // one box around top and legs
}
