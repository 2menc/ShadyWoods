#pragma once

#include <glm/glm.hpp>

class Scene;
class Camera;

// Ray in world space, with a normalized direction.
struct PickingRay {
    glm::vec3 origin{0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f};
};

// Object selection through ray-sphere intersection.
// Each sphere is centered on the anchor vertex actually drawn by Geometry::drawAnchor().
class Picker {
public:
    explicit Picker(float radius = 0.20f);

    // Mouse coordinates are framebuffer pixels,
    // with the origin in the top-left corner.
    // Returns the index of the selected instance, or -1.
    int pick(const Scene& scene, const Camera& camera,
             int width, int height, int x, int y,
             const glm::mat4* projectionOverride = nullptr) const;

    static PickingRay createRay(const Camera& camera,
                                int width, int height, int x, int y,
                                const glm::mat4* projectionOverride);
    void setPickingRadius(float radius);
    float pickingRadius() const;
    void setAnchorPickRadiusPixels(float pixels);
    float anchorPickRadiusPixels() const { return anchorPickRadiusPixels_; }

private:
    float radius_ = 0.20f;
    float anchorPickRadiusPixels_ = 7.0f;

    static bool intersectSphere(const PickingRay& ray,
                                const glm::vec3& center, float radius,
                                float& hitDistance);
};
