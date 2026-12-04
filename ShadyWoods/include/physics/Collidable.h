#pragma once

class Collider;

// Interface for everything that can be hit: the player, walls, trees, fences...
// CollisionWorld only knows this interface, never the concrete classes.
class Collidable {
public:
    virtual ~Collidable() = default;

    // Current collision shape in world space.
    virtual const Collider& collider() const = 0;

    // Static objects never move; CollisionWorld can cache their bounds.
    virtual bool isStatic() const { return true; }

    // Disabled objects are ignored by every collision query.
    virtual bool isCollisionEnabled() const { return collisionEnabled_; }
    void setCollisionEnabled(bool enabled) { collisionEnabled_ = enabled; }

    // Hook called by CollisionWorld when a moving object touches this one.
    virtual void onCollision(Collidable& other) { (void)other; }

protected:
    bool collisionEnabled_ = true;
};
