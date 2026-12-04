#include "input/Picker.h"
#include "scene/Scene.h"
#include "scene/Camera.h"

#include <glm/gtc/matrix_inverse.hpp>
#include <cmath>
#include <algorithm>
#include <limits>
#include <stdexcept>

Picker::Picker(float radius) {
    setPickingRadius(radius);
}

void Picker::setPickingRadius(float radius) {
    if (!std::isfinite(radius) || radius <= 0.0f)
        throw std::invalid_argument("The picking radius must be positive");
    radius_ = radius;
}

float Picker::pickingRadius() const {
    return radius_;
}

void Picker::setAnchorPickRadiusPixels(float pixels) {
    if (!std::isfinite(pixels) || pixels <= 0.0f)
        throw std::invalid_argument("The picking radius in pixels must be positive");
    anchorPickRadiusPixels_ = pixels;
}

PickingRay Picker::createRay(const Camera& camera,
                             int width, int height, int x, int y,
                             const glm::mat4* projectionOverride) {
    // 1. From the pixel center to normalized NDC coordinates.
    const float xNdc = 2.0f * (static_cast<float>(x) + 0.5f) / width - 1.0f;
    const float yNdc = 1.0f - 2.0f * (static_cast<float>(y) + 0.5f) / height;

    // 2. Invert the view-projection transform.
    const glm::mat4 view = camera.view();
    const glm::mat4 projection = projectionOverride
        ? *projectionOverride : camera.projection(float(width) / height);
    const glm::mat4 inverseVP = glm::inverse(projection * view);

    // 3. Rebuild two world points on the ray: near and far planes.
    glm::vec4 nearWorld = inverseVP * glm::vec4(xNdc, yNdc, -1.0f, 1.0f);
    glm::vec4 farWorld  = inverseVP * glm::vec4(xNdc, yNdc,  1.0f, 1.0f);
    nearWorld /= nearWorld.w;
    farWorld  /= farWorld.w;

    const glm::vec3 cameraPosition = glm::vec3(
        glm::inverse(view) * glm::vec4(0, 0, 0, 1));

    PickingRay ray;
    // In perspective, every ray starts from the camera.
    // In orthographic, rays have different origins on the near plane and are parallel.
    ray.origin = projectionOverride ? glm::vec3(nearWorld) : cameraPosition;
    ray.direction = glm::normalize(
        glm::vec3(farWorld) - (projectionOverride ? glm::vec3(nearWorld) : cameraPosition));
    return ray;
}

bool Picker::intersectSphere(const PickingRay& ray,
                             const glm::vec3& center, float radius,
                             float& hitDistance) {
    // |O + tD - C|^2 = r^2. Since |D| = 1:
    // t^2 + 2bt + c = 0, with b = (O-C).D, c = |O-C|^2-r^2.
    const glm::vec3 m = ray.origin - center;
    const float b = glm::dot(m, ray.direction);
    const float c = glm::dot(m, m) - radius * radius;
    const float delta = b * b - c;

    if (delta < 0.0f)
        return false;

    const float root = std::sqrt(delta);
    const float entry = -b - root;
    const float exit = -b + root;

    if (entry >= 0.0f) {
        hitDistance = entry;
        return true;
    }
    if (exit >= 0.0f) {
        hitDistance = exit;  // Camera inside the sphere.
        return true;
    }
    return false;
}

// Selects an anchor in screen space.
// The anchor size is set from the GUI; the picking radius
// in pixels is updated by main() to follow the visible size.
// Working in pixels prevents a 3D picking sphere from hitting
// another object in perspective, especially at large distances.
namespace {
constexpr float DISTANCE_EPSILON = 0.01f;

void considerScreenAnchor(const glm::vec3& worldCenter, int instanceIndex,
                          float pickRadiusPixels,
                          const glm::mat4& viewProjection,
                          int width, int height, int mouseX, int mouseY,
                          int& selectedIndex, float& bestPixelDistance2,
                          float& bestDepth) {
    const glm::vec4 clip = viewProjection * glm::vec4(worldCenter, 1.0f);
    // Perspective: clip.w <= 0 means a point behind the camera.
    if (!std::isfinite(clip.w) || clip.w <= 0.00001f) return;

    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    if (!std::isfinite(ndc.x) || !std::isfinite(ndc.y) || !std::isfinite(ndc.z))
        return;
    // Points outside the clipping volume cannot be clicked.
    if (ndc.x < -1.0f || ndc.x > 1.0f ||
        ndc.y < -1.0f || ndc.y > 1.0f ||
        ndc.z < -1.0f || ndc.z > 1.0f) return;

    // The mouse uses a top-left origin, like GLFW coordinates.
    const float screenX = (ndc.x + 1.0f) * 0.5f * width - 0.5f;
    const float screenY = (1.0f - ndc.y) * 0.5f * height - 0.5f;
    const float dx = screenX - mouseX;
    const float dy = screenY - mouseY;
    const float distance2 = dx * dx + dy * dy;
    if (distance2 > pickRadiusPixels * pickRadiusPixels)
        return;

    // First pick the point closest to the click; in case of
    // almost perfect overlap, the one closest to the camera.
    if (selectedIndex < 0 ||
        distance2 < bestPixelDistance2 - DISTANCE_EPSILON ||
        (std::abs(distance2 - bestPixelDistance2) <= DISTANCE_EPSILON &&
         ndc.z < bestDepth)) {
        selectedIndex = instanceIndex;
        bestPixelDistance2 = distance2;
        bestDepth = ndc.z;
    }
}
} // namespace

int Picker::pick(const Scene& scene, const Camera& camera,
                 int width, int height, int x, int y,
                 const glm::mat4* projectionOverride) const {
    if (width <= 0 || height <= 0 ||
        x < 0 || x >= width || y < 0 || y >= height)
        return -1;

    const glm::mat4 projection = projectionOverride
        ? *projectionOverride
        : camera.projection(static_cast<float>(width) / height);
    const glm::mat4 viewProjection = projection * camera.view();

    int selectedIndex = -1;
    float bestPixelDistance2 = std::numeric_limits<float>::max();
    float bestDepth = std::numeric_limits<float>::max();

    // Same single anchor drawn by the Renderer: Object index.
    for (std::size_t o=0; o<scene.objectCount(); ++o) {
        glm::vec3 center;
        if (!scene.objectAnchorWorld(o, center)) continue;
        considerScreenAnchor(center, static_cast<int>(o), anchorPickRadiusPixels_, viewProjection,
                             width, height, x, y, selectedIndex,
                             bestPixelDistance2, bestDepth);
    }
    return selectedIndex;
}
