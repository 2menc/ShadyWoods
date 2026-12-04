#include "ui/ViewportManager.h"
#include "scene/Scene.h"
#include "rendering/Renderer.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <limits>

namespace {
// 12% margin: keeps the buildings from touching the viewport edges.
constexpr float FIT_MARGIN = 1.12f;

float safeAspect(int width, int height) {
    return static_cast<float>(std::max(width, 1)) / std::max(height, 1);
}
} // namespace

// -----------------------------------------------------------------------------
// 1. SCENE BOUNDING BOX COMPUTATION
// -----------------------------------------------------------------------------
void ViewportManager::updateSceneBounds(const Scene& scene) {
    // The complete box includes ALL visible objects; the fit box
    // includes only the Objects with excludeFromAutoFit == false.
    glm::vec3 completeMin(std::numeric_limits<float>::max());
    glm::vec3 completeMax(std::numeric_limits<float>::lowest());
    glm::vec3 fitMin(std::numeric_limits<float>::max());
    glm::vec3 fitMax(std::numeric_limits<float>::lowest());
    bool hasComplete = false;
    bool hasFit = false;

    for (std::size_t oi = 0; oi < scene.objectCount(); ++oi) {
        const Object& owner = scene.object(oi);
        if (!owner.visible) continue;

        for (const Instance& part : owner.instances) {
            if (!part.visible) continue;
            const Geometry& geometry = scene.geometry(part.geometryIndex);
            const glm::vec3 localMin = geometry.boundsMin();
            const glm::vec3 localMax = geometry.boundsMax();
            const glm::mat4 world = scene.worldMatrix(oi, part);

            for (int x = 0; x < 2; ++x) {
                for (int y = 0; y < 2; ++y) {
                    for (int z = 0; z < 2; ++z) {
                        const glm::vec3 local(
                            x ? localMax.x : localMin.x,
                            y ? localMax.y : localMin.y,
                            z ? localMax.z : localMin.z);
                        const glm::vec3 point = glm::vec3(world * glm::vec4(local, 1.0f));
                        if (!std::isfinite(point.x) || !std::isfinite(point.y) ||
                            !std::isfinite(point.z)) continue;

                        completeMin = glm::min(completeMin, point);
                        completeMax = glm::max(completeMax, point);
                        hasComplete = true;
                        if (!owner.excludeFromAutoFit) {
                            fitMin = glm::min(fitMin, point);
                            fitMax = glm::max(fitMax, point);
                            hasFit = true;
                        }
                    }
                }
            }
        }
    }

    if (!hasComplete) {
        // Empty scene: reference framing centered at the origin.
        fullBoundsMin_ = boundsMin_ = glm::vec3(-5.0f);
        fullBoundsMax_ = boundsMax_ = glm::vec3(5.0f);
    } else {
        fullBoundsMin_ = completeMin;
        fullBoundsMax_ = completeMax;
        // If every visible object is excluded, the complete box is used.
        boundsMin_ = hasFit ? fitMin : completeMin;
        boundsMax_ = hasFit ? fitMax : completeMax;
    }
    hasBounds_ = true;
    sceneCenter_ = (boundsMin_ + boundsMax_) * 0.5f;
}

void fitFourPerspectiveCamera(Camera& result, const glm::vec3& center,
                              const std::array<glm::vec3, 8>& corners,
                              int width, int height);

void ViewportManager::toggleFourViews(const Scene& scene) {
    if (!fourViews_) {
        // F5: the fit is redone only once, without discarding the changes
        // the user will later make with mouse or keyboard.
        updateSceneBounds(scene);
        for (glm::vec3& center : orthoCenters_) center = sceneCenter_;
        perspectiveFourCamera_.fovDegrees = 45.0f;
        fitFourPerspectiveCamera(perspectiveFourCamera_, sceneCenter_,
                                 boundsCorners(), 1, 1);
    }
    fourViews_ = !fourViews_;
}

void ViewportManager::orbitPerspective(float horizontal, float vertical) {
    if (fourViews_ && hasBounds_) perspectiveFourCamera_.orbit(horizontal, vertical);
}

void ViewportManager::movePerspective(float forward, float right, float vertical) {
    if (!fourViews_ || !hasBounds_) return;

    // First store the center of the perspective view.
    const glm::vec3 previousTarget = perspectiveFourCamera_.target;

    // moveLocal() translates the camera position and target together.
    perspectiveFourCamera_.moveLocal(forward, right, vertical);

    // The centers of the orthographic views follow the translation too.
    // Their orientation is not changed: XY, XZ and YZ stay fixed.
    const glm::vec3 displacement = perspectiveFourCamera_.target - previousTarget;
    for (glm::vec3& center : orthoCenters_) {
        center += displacement;
    }
}

void ViewportManager::panOrthographic(int kind, float dx, float dy,
                                      int viewportHeight, int viewportWidth) {
    if (!fourViews_ || !hasBounds_ || kind < 0 || kind > 2 || viewportHeight <= 0)
        return;
    const Camera c = cameraForRegion(Camera{}, kind, viewportWidth, viewportHeight);
    const glm::vec3 forward = glm::normalize(c.target - c.position);
    const glm::vec3 right = glm::normalize(glm::cross(forward, c.up));
    const glm::vec3 up = glm::normalize(glm::cross(right, forward));
    const float worldPerPixel = 2.0f * orthoHalfHeight(kind, viewportWidth,
                                                      viewportHeight) / viewportHeight;
    // Dragging moves the scene in the mouse direction.
    orthoCenters_[kind] -= right * (dx * worldPerPixel);
    orthoCenters_[kind] += up * (dy * worldPerPixel);
}

int ViewportManager::regionAtCursor(GLFWwindow* window, double x, double y) const {
    ViewRegion region;
    int localX = 0, localY = 0;
    return findMouseRegion(window, x, y, region, localX, localY) ? region.kind : -1;
}

std::array<glm::vec3, 8> ViewportManager::boundsCorners() const {
    std::array<glm::vec3, 8> points{};
    for (int i = 0; i < 8; ++i) {
        points[i] = glm::vec3(
            (i & 1) ? boundsMax_.x : boundsMin_.x,
            (i & 2) ? boundsMax_.y : boundsMin_.y,
            (i & 4) ? boundsMax_.z : boundsMin_.z);
    }
    return points;
}

// -----------------------------------------------------------------------------
// 2. CAMERAS OF THE FOUR VIEWS
// -----------------------------------------------------------------------------
Camera ViewportManager::cameraForRegion(const Camera& mainCamera, int kind,
                                        int width, int height) const {
    Camera result = mainCamera;
    if (!fourViews_ || !hasBounds_) return result;

    // The F5 perspective is a PERSISTENT camera: the user's commands
    // act on it, not on a new camera rebuilt every frame.
    if (kind == 3) return perspectiveFourCamera_;

    const float diagonal = glm::length(fullBoundsMax_ - fullBoundsMin_);
    const float distance = std::max(35.0f, diagonal * 1.30f);
    const glm::vec3 center = orthoCenters_[kind];
    result.target = center;
    if (kind == 0) { // Front XY
        result.position = center + glm::vec3(0, 0, distance);
        result.up = glm::vec3(0, 1, 0);
    } else if (kind == 1) { // Top XZ
        result.position = center + glm::vec3(0, distance, 0);
        result.up = glm::vec3(0, 0, -1);
    } else { // Side YZ
        result.position = center + glm::vec3(distance, 0, 0);
        result.up = glm::vec3(0, 1, 0);
    }
    return result;
}

// Computes the ORTHOGRAPHIC scale from the scene extent.
// Panning does not change the zoom: the frame can move freely.
float ViewportManager::orthoHalfHeight(int kind, int width, int height) const {
    const float aspect = safeAspect(width, height);
    float halfWidth = 0.0f;
    float halfHeight = 0.0f;
    for (const glm::vec3& corner : boundsCorners()) {
        const glm::vec3 p = corner - sceneCenter_;
        if (kind == 0) { // XY
            halfWidth = std::max(halfWidth, std::abs(p.x));
            halfHeight = std::max(halfHeight, std::abs(p.y));
        } else if (kind == 1) { // XZ (the vertical axis is Z)
            halfWidth = std::max(halfWidth, std::abs(p.x));
            halfHeight = std::max(halfHeight, std::abs(p.z));
        } else { // YZ (the horizontal axis is Z)
            halfWidth = std::max(halfWidth, std::abs(p.z));
            halfHeight = std::max(halfHeight, std::abs(p.y));
        }
    }
    return std::max(1.0f, std::max(halfHeight, halfWidth / aspect)) * FIT_MARGIN;
}

// On the first F5 the overview camera is initialized by fitting the bounding box.
// This function is not called every frame.
void fitFourPerspectiveCamera(Camera& result, const glm::vec3& center,
                              const std::array<glm::vec3, 8>& corners,
                              int width, int height) {
    result.target = center;
    result.up = glm::vec3(0, 1, 0);
    const glm::vec3 direction = glm::normalize(glm::vec3(1.0f, 0.95f, 1.25f));
    const glm::vec3 forward = -direction;
    const glm::vec3 right = glm::normalize(glm::cross(forward, result.up));
    const glm::vec3 vertical = glm::normalize(glm::cross(right, forward));
    const float tanY = std::tan(glm::radians(result.fovDegrees) * 0.5f);
    const float tanX = tanY * safeAspect(width, height);
    float requiredDistance = 1.0f;
    for (const glm::vec3& corner : corners) {
        const glm::vec3 relative = corner - center;
        const float horizontal = std::abs(glm::dot(relative, right));
        const float verticalExtent = std::abs(glm::dot(relative, vertical));
        const float depth = glm::dot(relative, direction);
        const float projectedRadius = std::max(horizontal / tanX,
                                                verticalExtent / tanY);
        requiredDistance = std::max(requiredDistance,
                                    depth + projectedRadius * FIT_MARGIN);
    }
    result.position = center + direction * requiredDistance;
}

// The projection is the same for drawing, picking and dragging.
glm::mat4 ViewportManager::projectionForRegion(const Camera& viewCamera,
                                               int kind, int width, int height) const {
    const float aspect = safeAspect(width, height);
    if (!fourViews_ || !hasBounds_) return viewCamera.projection(aspect);

    const float diagonal = glm::length(fullBoundsMax_ - fullBoundsMin_);
    const float eyeDistance = glm::length(viewCamera.position - sceneCenter_);
    const float farPlane = std::max(200.0f, eyeDistance + diagonal * 2.0f + 10.0f);

    if (kind == 3) {
        return glm::perspective(glm::radians(viewCamera.fovDegrees), aspect,
                                0.1f, farPlane);
    }

    const float halfHeight = orthoHalfHeight(kind, width, height);
    return glm::ortho(-halfHeight * aspect, halfHeight * aspect,
                      -halfHeight, halfHeight, 0.1f, farPlane);
}

// -----------------------------------------------------------------------------
// 3. VIEWPORT SPLITTING AND COORDINATE CONVERSION
// -----------------------------------------------------------------------------
std::array<ViewRegion, 4> ViewportManager::makeFourRegions(int width, int height) {
    const int leftW = width / 2;
    const int bottomH = height / 2;
    return {{{0, bottomH, leftW, height - bottomH, 0},
             {leftW, bottomH, width - leftW, height - bottomH, 1},
             {0, 0, leftW, bottomH, 2},
             {leftW, 0, width - leftW, bottomH, 3}}};
}

const char* ViewportManager::regionName(int kind) {
    switch (kind) {
        case 0: return "FRONT";
        case 1: return "TOP";
        case 2: return "SIDE";
        default: return "PERSPECTIVE";
    }
}

bool ViewportManager::findMouseRegion(GLFWwindow* window,
                                      double cursorX, double cursorY,
                                      ViewRegion& region,
                                      int& localX, int& localY) const {
    int fw = 0, fh = 0, ww = 0, wh = 0;
    glfwGetFramebufferSize(window, &fw, &fh);
    glfwGetWindowSize(window, &ww, &wh);
    if (fw <= 0 || fh <= 0 || ww <= 0 || wh <= 0) return false;

    const int px = static_cast<int>(cursorX * fw / ww);
    const int py = static_cast<int>(cursorY * fh / wh);
    if (px < 0 || px >= fw || py < 0 || py >= fh) return false;

    region = {0, 0, fw, fh, 3};
    if (fourViews_) {
        const int yGL = fh - 1 - py;
        bool found = false;
        for (const ViewRegion& candidate : makeFourRegions(fw, fh)) {
            if (px >= candidate.x && px < candidate.x + candidate.w &&
                yGL >= candidate.y && yGL < candidate.y + candidate.h) {
                region = candidate;
                found = true;
                break;
            }
        }
        if (!found) return false;
    }

    localX = px - region.x;
    localY = py - (fh - region.y - region.h);
    return localX >= 0 && localX < region.w &&
           localY >= 0 && localY < region.h;
}

// -----------------------------------------------------------------------------
// 4. PICKING RAYS: SAME VIEW AND SAME PROJECTION AS RENDERING
// -----------------------------------------------------------------------------
bool ViewportManager::cursorRay(GLFWwindow* window, const Camera& mainCamera,
                                double cursorX, double cursorY,
                                MouseRegionRay& result) const {
    ViewRegion region;
    int x = 0, y = 0;
    if (!findMouseRegion(window, cursorX, cursorY, region, x, y)) return false;

    result.kind = region.kind;
    result.camera = cameraForRegion(mainCamera, region.kind, region.w, region.h);
    const glm::mat4 projection = projectionForRegion(result.camera, region.kind,
                                                     region.w, region.h);
    result.ray = Picker::createRay(result.camera, region.w, region.h,
                                   x, y, &projection);
    return true;
}

int ViewportManager::pickAtCursor(GLFWwindow* window, const Scene& scene,
                                  const Camera& mainCamera, const Picker& picker,
                                  double cursorX, double cursorY) const {
    ViewRegion region;
    int x = 0, y = 0;
    if (!findMouseRegion(window, cursorX, cursorY, region, x, y)) return -1;

    const Camera viewCamera = cameraForRegion(mainCamera, region.kind,
                                               region.w, region.h);
    const glm::mat4 projection = projectionForRegion(viewCamera, region.kind,
                                                     region.w, region.h);
    return picker.pick(scene, viewCamera, region.w, region.h, x, y, &projection);
}

// -----------------------------------------------------------------------------
// 5. DRAWING: UNCHANGED SINGLE VIEW, 4 VIEWS WITH AUTOMATIC FRAMING
// -----------------------------------------------------------------------------
void ViewportManager::draw(const Scene& scene, Renderer& renderer,
                           const Camera& camera, int width, int height,
                           bool wireframe, bool showAnchor,
                           int selected, int hovered, int selectedPart) const {
    if (width <= 0 || height <= 0) return;

    if (!fourViews_) {
        glViewport(0, 0, width, height);
        renderer.draw(scene, camera, safeAspect(width, height),
                      wireframe, showAnchor, selected, nullptr, hovered,
                      selectedPart);
        return;
    }

    const auto regions = makeFourRegions(width, height);
    glEnable(GL_SCISSOR_TEST);
    for (const ViewRegion& region : regions) {
        glViewport(region.x, region.y, region.w, region.h);
        glScissor(region.x, region.y, region.w, region.h);
        glClear(GL_DEPTH_BUFFER_BIT);

        const Camera viewCamera = cameraForRegion(camera, region.kind,
                                                  region.w, region.h);
        const glm::mat4 projection = projectionForRegion(viewCamera, region.kind,
                                                          region.w, region.h);
        renderer.draw(scene, viewCamera, safeAspect(region.w, region.h),
                      wireframe, showAnchor, selected, &projection, hovered,
                      selectedPart);
    }
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, width, height);

    // Titles and divider lines as an ImGui overlay, as in the original.
    ImDrawList* overlay = ImGui::GetForegroundDrawList();
    const ImGuiViewport* guiViewport = ImGui::GetMainViewport();
    const ImVec2 origin = guiViewport->Pos;
    const ImVec2 display = guiViewport->Size;
    const float scaleX = display.x / width;
    const float scaleY = display.y / height;
    overlay->AddLine(ImVec2(origin.x + display.x * 0.5f, origin.y),
                     ImVec2(origin.x + display.x * 0.5f, origin.y + display.y),
                     IM_COL32(225, 230, 240, 255), 2.0f);
    overlay->AddLine(ImVec2(origin.x, origin.y + display.y * 0.5f),
                     ImVec2(origin.x + display.x, origin.y + display.y * 0.5f),
                     IM_COL32(225, 230, 240, 255), 2.0f);
    for (const ViewRegion& region : regions) {
        const float x = origin.x + (region.x + 8) * scaleX;
        const float y = origin.y + (height - region.y - region.h + 8) * scaleY;
        overlay->AddText(ImVec2(x + 1, y + 1),
                         IM_COL32(10, 16, 24, 255), regionName(region.kind));
        overlay->AddText(ImVec2(x, y),
                         IM_COL32(250, 252, 255, 255), regionName(region.kind));

        // The three orthographic views show the F5 perspective camera.
        // The marker does NOT change the matrices: it is a plain ImGui overlay.
        if (region.kind < 3) {
            const ImU32 markerColor = IM_COL32(255, 217, 72, 255);
            const glm::vec3 eye = perspectiveFourCamera_.position;
            const glm::vec3 front = glm::normalize(
                perspectiveFourCamera_.target - perspectiveFourCamera_.position);
            const Camera orthoCamera = cameraForRegion(camera, region.kind,
                                                       region.w, region.h);
            const glm::mat4 view = orthoCamera.view();
            const glm::mat4 projection = projectionForRegion(
                orthoCamera, region.kind, region.w, region.h);
            const glm::mat4 viewProjection = projection * view;

            // From the 3D camera point to the ImGui window pixels.
            const glm::vec4 clip = viewProjection * glm::vec4(eye, 1.0f);
            if (clip.w > 0.0001f) {
                const glm::vec3 ndc = glm::vec3(clip) / clip.w;
                if (std::abs(ndc.x) <= 1.0f && std::abs(ndc.y) <= 1.0f &&
                    ndc.z >= -1.0f && ndc.z <= 1.0f) {
                    const ImVec2 point(
                        origin.x + (region.x + (ndc.x + 1.0f) * 0.5f * region.w) * scaleX,
                        origin.y + (height - region.y -
                            (ndc.y + 1.0f) * 0.5f * region.h) * scaleY);
                    overlay->AddCircleFilled(point, 5.0f, markerColor);
                }
            }

            // Always visible icon: the arrow shows the direction
            // of the perspective camera PROJECTED onto the XY, XZ or YZ plane.
            const glm::vec3 orthoForward = glm::normalize(
                orthoCamera.target - orthoCamera.position);
            const glm::vec3 screenRight = glm::normalize(
                glm::cross(orthoForward, orthoCamera.up));
            const glm::vec3 screenUp = glm::normalize(
                glm::cross(screenRight, orthoForward));
            glm::vec2 direction(glm::dot(front, screenRight),
                                -glm::dot(front, screenUp));
            const float directionLength = glm::length(direction);
            if (directionLength > 0.0001f)
                direction /= directionLength;
            else
                direction = glm::vec2(0.0f, -1.0f);

            const ImVec2 iconCenter(
                origin.x + (region.x + region.w - 34) * scaleX,
                origin.y + (height - region.y - region.h + 28) * scaleY);
            const ImVec2 arrowEnd(iconCenter.x + direction.x * 15.0f,
                                  iconCenter.y + direction.y * 15.0f);
            overlay->AddCircle(iconCenter, 17.0f, markerColor, 24, 1.5f);
            overlay->AddCircleFilled(iconCenter, 3.0f, markerColor);
            overlay->AddLine(iconCenter, arrowEnd, markerColor, 2.5f);
            const ImVec2 wing(-direction.y, direction.x);
            overlay->AddLine(arrowEnd, ImVec2(
                arrowEnd.x - direction.x * 6.0f + wing.x * 4.0f,
                arrowEnd.y - direction.y * 6.0f + wing.y * 4.0f), markerColor, 2.0f);
            overlay->AddLine(arrowEnd, ImVec2(
                arrowEnd.x - direction.x * 6.0f - wing.x * 4.0f,
                arrowEnd.y - direction.y * 6.0f - wing.y * 4.0f), markerColor, 2.0f);
        }
    }
}
