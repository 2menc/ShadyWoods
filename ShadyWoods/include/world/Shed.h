#pragma once

#include <array>
#include <glm/glm.hpp>

#include "world/Entity.h"
#include "physics/BoxCollidable.h"

class CollisionWorld;

// Wooden shed: one compound scene Object (walls, roof, door frame) that
// collides through several boxes, one per wall piece, leaving the door
// opening free so the player can walk inside.
class Shed : public Entity {
public:
    Shed();

    void spawn(Scene& scene, const GeometryLibrary& geometries) override;

    void place(const glm::vec3& position, float yawDegrees = 0.0f);

    // Registers / unregisters every wall piece in the collision world.
    void registerColliders(CollisionWorld& world);
    void unregisterColliders(CollisionWorld& world);

    // Back, left, right and the two front pieces beside the door.
    static constexpr std::size_t WallPieces = 5;

    glm::vec3 position_{ 0.0f };

private:
    // Recomputes the world box of every wall piece from the scene Object.
    void updateColliders(const Scene& scene);

    int wallCount_;
    std::array<BoxCollidable, WallPieces> walls_{};
    float yawDegrees_ = 0.0f;
};
