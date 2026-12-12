#include "world/Tree.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/EnvironmentBuilder.h"

Tree::Tree(TreeType type) : StaticProp("Tree"), type_(type) {}

void Tree::spawn(Scene& scene, const GeometryLibrary& geometries) {
    this->sceneObject_ = EnvironmentBuilder::createTree(scene, geometries.cylinder,
        geometries.sphere, geometries.cone);

    std::size_t trunkPart;

    switch (type_) {
    case TreeType::Round: {
        trunkPart = scene.addPart(this->sceneObject_, geometries.cylinder, "Trunk");
        const std::size_t leavesPart = scene.addPart(this->sceneObject_, geometries.sphere, "Leaves");

        Instance& trunk = scene.object(sceneObject_).instances[trunkPart];
        Instance& leaves = scene.object(sceneObject_).instances[leavesPart];

        trunk.setTRS(
            glm::vec3(0.0f, 3.0f, 0.0f),
            glm::vec3(0.0f),
            glm::vec3(1.0f, 3.0f, 1.0f)
        );
        trunk.color = aliveTrunkColor;
        trunk.useUniformColor = true;

        leaves.setTRS(
            glm::vec3(0.0f, 5.0f, 0.0f),
            glm::vec3(0.0f),
            glm::vec3(2.5f, 2.5f, 2.5f)
        );
        leaves.color = leavesColor;
        leaves.useUniformColor = true;
        break;
    }
    case TreeType::Pine: {
        // trunk
        trunkPart = scene.addPart(this->sceneObject_, geometries.cylinder, "Trunk");
        Instance& trunk = scene.object(sceneObject_).instances[trunkPart];

        trunk.setTRS(
            glm::vec3(0.0f, 2.0f, 0.0f),
            glm::vec3(0.0f),
            glm::vec3(0.3f, 2.0f, 0.3f));
        trunk.color = pineTrunkColor;
        trunk.useUniformColor = true;

        // leaves
        for (int k = 0; k < 4; k++) {
            const std::size_t leavesPart = scene.addPart(sceneObject_, geometries.cone, "Leaves");
            Instance& leaves = scene.object(sceneObject_).instances[leavesPart];

            const float radius = 2.4f - 0.5f * k;      // narrower for each layer
            const float halfHeight = 1.2f - 0.1f * k;  // never 0
            const float base = 1.5f + 1.4f * k;        // where the cone base sits
            leaves.setTRS(
                glm::vec3(0.0f, base + halfHeight, 0.0f),
                glm::vec3(0.0f),
                glm::vec3(radius, halfHeight, radius));            
            leaves.color = pineLeavesColor;
            leaves.useUniformColor = true;
        }
        break;
    }
    case TreeType::Dead: {
        // trunk
        trunkPart = scene.addPart(sceneObject_, geometries.cylinder, "Trunk");
        Instance& trunk = scene.object(sceneObject_).instances[trunkPart];
        trunk.setTRS(
            glm::vec3(0.0f, 2.2f, 0.0f),
            glm::vec3(0.0f),
            glm::vec3(0.28f, 2.2f, 0.28f)
        );
        trunk.color = deadTrunkColor;
        trunk.useUniformColor = true;

        // branch 1
        const std::size_t branch1Part = scene.addPart(sceneObject_, geometries.cylinder, "Branch1");
        Instance& branch1 = scene.object(sceneObject_).instances[branch1Part];
        branch1.setTRS(
            glm::vec3(0.77f, 2.64f, 0.0f),
            glm::vec3(50.0f, 90.0f, 0.0f),
            glm::vec3(0.12f, 1.0f, 0.12f)
        );
        branch1.color = deadTrunkColor;
        branch1.useUniformColor = true;

        // branch 2
        const std::size_t branch2Part = scene.addPart(sceneObject_, geometries.cylinder, "Branch2");
        Instance& branch2 = scene.object(sceneObject_).instances[branch2Part];
        branch2.setTRS(
            glm::vec3(-0.58f, 3.30f, 0.16f),
            glm::vec3(45.0f, -75.0f, 0.0f),
            glm::vec3(0.10f, 0.85f, 0.10f)
        );
        branch2.color = deadTrunkColor;
        branch2.useUniformColor = true;

        // branch 3
        const std::size_t branch3Part = scene.addPart(sceneObject_, geometries.cylinder, "Branch3");
        Instance& branch3 = scene.object(sceneObject_).instances[branch3Part];
        branch3.setTRS(
            glm::vec3(-0.12f, 3.84f, -0.43f),
            glm::vec3(40.0f, 195.0f, 0.0f),
            glm::vec3(0.08f, 0.70f, 0.08f)
        );
        branch3.color = deadTrunkColor;
        branch3.useUniformColor = true;

        break;
    }
    default:
        trunkPart = scene.addPart(this->sceneObject_, geometries.cylinder, "Trunk");    // defaul trunk
        break;
    }

    Object& obj = scene.object(sceneObject_);
    obj.selectable = true;
    obj.visible = true;

    // shininess 
    for (Instance& part : scene.object(sceneObject_).instances) {
        part.material.specularColor = glm::vec3(0.08f);
        part.material.shininess = 2.0f;
    }

    this->trunkPart_ = trunkPart;
    applyPlacement(scene);
    this->updateCollider(scene);

}

void Tree::updateCollider(const Scene& scene) {
    const Instance& trunk = scene.object(sceneObject_).instances[trunkPart_];

    const Geometry& trunkGeometry = scene.geometry(trunk.geometryIndex);

    // box
    AABB localBox;
    localBox.max = trunkGeometry.boundsMax();
    localBox.min = trunkGeometry.boundsMin();


    glm::mat4 matrix = scene.worldMatrix(sceneObject_, trunk);
    collider_.box = AABB::fromTransformedBox(localBox, matrix);

}
