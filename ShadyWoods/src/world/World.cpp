#include "world/World.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/Entity.h"
#include "world/Tree.h"
#include "world/Shed.h"
#include "world/Fence.h"
#include "world/Table.h"
#include <algorithm>
#include <functional>

const glm::vec2 playerPos(4.0f, 4.0f);  // x, z

World::World() : player_(glm::vec3(playerPos.x, terrain_.heightAt(playerPos.x, playerPos.y) + 1.0, playerPos.y)) {};    // tolerance
World::~World() = default;

void World::build(Scene& scene, const GeometryLibrary& geometries) {
    moon_.spawn(scene, geometries);   // first: lower index than the trees, never shifted by clearForest

    terrain_.build(scene, &terrainNoise_);

    // in the constructor the terrain was not built yet (heightAt = 0): spawn on the real ground now
    player_.setSpawnPoint(glm::vec3(playerPos.x, terrain_.heightAt(playerPos.x, playerPos.y) + 1.0f, playerPos.y));
    player_.respawn();
    player_.spawn(scene, geometries);

    collisions_.add(player_);
    physics_.add(player_);
    
    // entities
    auto tree = std::make_unique<Tree>(TreeType::Round);
    tree->place(glm::vec3(3.0f, terrain_.heightAt(3.0f, 38.0f), 38.0f), 30.0f, 1.0f);
    addEntity(std::move(tree), scene, geometries);

    // shed

    /* places the shed */
    const float shedRadius = 4.0f;   // half the side of the shed model, in metres
    const glm::vec3 shedSpot = terrain_.findFlatSpot(shedRadius, 5.0f);
    std::cout << "LOG: shed at " << shedSpot.x << ", " << shedSpot.y << ", " << shedSpot.z << '\n';

    auto shed = std::make_unique<Shed>();
    shed->place(shedSpot);
    Shed* shedPtr = shed.get();

    /* no trees inside or right next to the shed */
    forest_.addExclusionZone(glm::vec2(shedSpot.x, shedSpot.z), shedRadius + 2.0f); 
    addEntity(std::move(shed), scene, geometries);
    shedPtr->registerColliders(collisions_);

    // table inside the shed, near the back wall (the door is on the front side)
    auto table = std::make_unique<Table>();
    // the shed is placed on the lowest point of its area: the table stands on the ground
    // or on the shed floor (0.04 thick), whichever is higher
    glm::vec3 tablePos = shedPtr->position_ + glm::vec3(0.0f, 0.0f, -0.9f);
    tablePos.y = std::max(terrain_.heightAt(tablePos.x, tablePos.z), shedPtr->position_.y + 0.04f);
    table->place(tablePos);
    addEntity(std::move(table), scene, geometries);

    // fences along the border
    const float fenceScale = 1.5f;    // n x the model size

    const float half = terrain_.settings().size * 0.5f - 0.5f;   // a bit inside the edge
    const float step = 1.862f * fenceScale;    // length of the fence model

    // the .obj is loaded only for the first fence, the others copy its Object
    std::size_t fenceModel = Entity::NoSceneObject;

    auto addFence = [&](float x, float z, float yaw) {
        auto fence = std::make_unique<Fence>(step, 4, fenceModel);
        fence->place(glm::vec3(x, terrain_.heightAt(x, z), z), yaw, fenceScale);
        Entity& added = addEntity(std::move(fence), scene, geometries);
        if (fenceModel == Entity::NoSceneObject) fenceModel = added.sceneObject();
        };

    // adds fences along all borders
    for (float t = -half + step * 0.5f; t < half; t += step) {
        addFence(t, -half, 0.0f);    // north side, along X
        addFence(t, half, 0.0f);    // south side, along X
        addFence(-half, t, 90.0f);   // west side, along Z
        addFence(half, t, 90.0f);   // east side, along Z
    }

    //////    
    std::random_device device;
    forest_.settings().seed = device();
    regenerateForest(scene, geometries);
}

void World::update(float dt) {
    player_.update(dt); 
    physics_.step(dt);
    player_.resolveContacts(terrain_, collisions_);

    for (auto& e : entities_)
        if (e->isActive()) e->update(dt);
}

void World::reset() {
    player_.respawn();
}

Entity& World::addEntity(std::unique_ptr<Entity> entity, Scene& scene,
                         const GeometryLibrary& geometries) {
    entity->spawn(scene, geometries);

    PhysicsBody* pb = (dynamic_cast<PhysicsBody*>(entity.get()));
    if (pb != nullptr) physics_.add(*pb);

    Collidable* coll = (dynamic_cast<Collidable*>(entity.get()));
    if (coll != nullptr) collisions_.add(*coll);

    entities_.push_back(std::move(entity));
    return *entities_.back();
}

void World::regenerateTerrain(Scene& scene) {
    terrain_.rebuild(scene, &terrainNoise_);

    for (auto& e : entities_) {
        StaticProp* sp = dynamic_cast<StaticProp*>(e.get());

        if (sp != nullptr) {
            sp->setPosition(glm::vec3(
                sp->position().x,
                terrain_.heightAt(sp->position().x, sp->position().z),
                sp->position().z
            ), scene);
        }
    }

    teleportPlayer(player_.position());
}

void World::regenerateForest(Scene& scene, const GeometryLibrary& geometries) {
    clearForest(scene);
    forestNoise_.reseed(forest_.settings().seed);

    std::vector<std::unique_ptr<Tree>> trees = forest_.generate(terrain_, forestNoise_);
    for (auto& t : trees) {
        Tree* tree = t.get();                                // save the raw pointer BEFORE the move
        addEntity(std::move(t), scene, geometries);          
        trees_.push_back(tree);                             
    }

    // The new trees may have grown on the player: step out of them.
    teleportPlayer(player_.position());
}

void World::clearForest(Scene& scene) {
    for (Tree* tree : trees_) collisions_.remove(*tree);

    std::vector<std::size_t> indexes;
    for (Tree* tree : trees_) if (tree->hasSceneObject()) indexes.push_back(tree->sceneObject());

    std::sort(indexes.begin(), indexes.end(), std::greater<std::size_t>());
    for (std::size_t index : indexes) scene.removeObject(index);
    // erasing the unique_ptrs destroys the Tree objects.
    entities_.erase(std::remove_if(entities_.begin(), entities_.end(),
        [this](const std::unique_ptr<Entity>& e) {
            return std::find(trees_.begin(), trees_.end(), e.get()) != trees_.end();
        }), entities_.end());

    trees_.clear();
}

void World::teleportPlayer(const glm::vec3& feet) {
    player_.setPosition(feet);
    player_.setVelocity(glm::vec3(0.0f));   // it just starts falling

    // If the camera was inside a trunk, step out of it (push out)
    const CylinderCollider shape(feet, player_.settings.radius, player_.settings.height);
    player_.setPosition(collisions_.pushOut(shape, &player_));
}