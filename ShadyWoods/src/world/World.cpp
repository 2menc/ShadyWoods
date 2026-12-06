#include "world/World.h"

#include "scene/Scene.h"
#include "mesh/GeometryLibrary.h"
#include "world/Entity.h"
#include "world/Tree.h"

World::World() = default;
World::~World() = default;

void World::build(Scene& scene, const GeometryLibrary& geometries) {
<<<<<<< HEAD
    terrain_.build(scene, &terrainNoise_);
    player_.spawn(scene, geometries);

    collisions_.add(player_);
    physics_.add(player_);
    
    // entities

    regenerateForest(scene, geometries);
=======
    // terrain_.build(scene, &terrainNoise_); player_.spawn(...);
    //       collisions_.add(player_); physics_.add(player_);
    //       addEntity(Shed / Table / Fence / Wall ...); regenerateForest(...).

    terrain_.build(scene, nullptr); // nullptr: flat ground, for now
    (void)geometries;

>>>>>>> main
}

void World::update(float dt) {
    // TODO: player_.update(dt); physics_.step(dt);
    //       player_.resolveContacts(terrain_, collisions_);
    //       update(dt) of every active entity.
    (void)dt;
}

void World::reset() {
    // TODO: player_.respawn().
}

Entity& World::addEntity(std::unique_ptr<Entity> entity, Scene& scene,
                         const GeometryLibrary& geometries) {
    // TODO: entity->spawn(scene, geometries); dynamic_cast to Collidable /
    //       PhysicsBody and register it in collisions_ / physics_.
    (void)scene; (void)geometries;
    entities_.push_back(std::move(entity));
    return *entities_.back();
}

void World::regenerateTerrain(Scene& scene) {
    // TODO: terrain_.rebuild(scene, &terrainNoise_); re-place props on heightAt();
    //       collisions_.pushOut() for the player.
    (void)scene;
}

void World::regenerateForest(Scene& scene, const GeometryLibrary& geometries) {
    // TODO: clearForest(scene); for each tree from forest_.generate(terrain_, forestNoise_):
    //       store it in trees_ and addEntity(...).
    (void)scene; (void)geometries;
}

void World::clearForest(Scene& scene) {
    // TODO: unregister and remove every Tree (scene Objects in descending index
    //       order, since Scene::removeObject shifts the following indices).
    (void)scene;
}
