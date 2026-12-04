#pragma once

#include <cstddef>
#include <limits>
#include <string>

class Scene;
struct GeometryLibrary;

// Base class of everything that lives in the world (player, trees, walls...).
// An entity owns its behaviour; its visual representation is an Object in
// the Scene, referenced by index. Collision and physics are added by also
// implementing Collidable and/or deriving from PhysicsBody.
class Entity {
public:
    static constexpr std::size_t NoSceneObject = std::numeric_limits<std::size_t>::max();

    explicit Entity(std::string name);
    virtual ~Entity() = default;

    // Entities are referenced by CollisionWorld and PhysicsWorld through
    // pointers: copying them would leave dangling registrations.
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

    // Creates the visual Object (with its parts) in the scene.
    virtual void spawn(Scene& scene, const GeometryLibrary& geometries) = 0;
    // Per-frame logic; static entities do nothing.
    virtual void update(float dt) { (void)dt; }

    const std::string& name() const { return name_; }
    bool hasSceneObject() const { return sceneObject_ != NoSceneObject; }
    std::size_t sceneObject() const { return sceneObject_; }

    bool isActive() const { return active_; }
    void setActive(bool active) { active_ = active; }

protected:
    std::string name_;
    std::size_t sceneObject_ = NoSceneObject;
    bool active_ = true;
};
