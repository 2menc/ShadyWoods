#pragma once

#include <memory>
#include <vector>

#include "procedural/PerlinNoise.h"
#include "physics/CollisionWorld.h"
#include "physics/PhysicsWorld.h"
#include "world/Terrain.h"
#include "world/Player.h"
#include "world/ForestGenerator.h"
#include "world/Moon.h"

class Scene;
class Entity;
class Tree;
struct GeometryLibrary;

// Owns the game world: terrain, player, entities and the two systems that
// act on them (collisions and physics). The Scene only holds what is drawn;
// World holds behaviour and keeps the Scene Objects in sync.
class World {
public:
    World();
    ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    // Creates terrain, player, props (shed, table, fences...) and the forest.
    void build(Scene& scene, const GeometryLibrary& geometries);

    // One frame of simulation: player input already applied, then physics
    // step, ground/obstacle contacts and per-entity update().
    void update(float dt);

    // Restores the initial state of the visit (player back to spawn).
    void reset();

    // Spawns the entity in the scene, registers it in CollisionWorld if it is
    // Collidable and in PhysicsWorld if it is a PhysicsBody; keeps ownership.
    Entity& addEntity(std::unique_ptr<Entity> entity, Scene& scene,
                      const GeometryLibrary& geometries);

    // Real-time regeneration from the GUI (terrain noise / forest settings).
    void regenerateTerrain(Scene& scene);
    void regenerateForest(Scene& scene, const GeometryLibrary& geometries);

    void teleportPlayer(const glm::vec3& feet);

    Moon& moon() { return moon_; }
    Player& player() { return player_; }
    Terrain& terrain() { return terrain_; }
    CollisionWorld& collisions() { return collisions_; }
    PhysicsWorld& physics() { return physics_; }
    ForestGenerator& forest() { return forest_; }
    PerlinNoise& terrainNoise() { return terrainNoise_; }
    PerlinNoise& forestNoise() { return forestNoise_; }

private:
    // Removes the current trees from scene, collisions and entities_.
    void clearForest(Scene& scene);

    PerlinNoise terrainNoise_;
    PerlinNoise forestNoise_;
    Terrain terrain_;
    CollisionWorld collisions_;
    PhysicsWorld physics_;
    ForestGenerator forest_;
    Player player_;
    std::vector<std::unique_ptr<Entity>> entities_;
    std::vector<Tree*> trees_;   // non-owning view of the trees in entities_

    Moon moon_;
};
