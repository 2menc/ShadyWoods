#include "input/InputController.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <string>

#include "scene/Camera.h"
#include "scene/Scene.h"
#include "ui/GuiLayer.h"
#include "input/Picker.h"
#include "ui/ViewportManager.h"



// Returns the selected transform and the matrix of its parent frame.
// The matrix converts world displacements into local coordinates.
static bool selectedTransform(Scene& scene, const GuiLayer& gui,
                              Transform*& target, glm::mat3& parentLinear,
                              glm::vec3& anchor) {
    target=nullptr;
    parentLinear=glm::mat3(1.0f);
    if (gui.selected()<0 ||
        static_cast<std::size_t>(gui.selected())>=scene.objectCount()) return false;
    const std::size_t index=static_cast<std::size_t>(gui.selected());
    target=&scene.object(index);
    return scene.objectAnchorWorld(index,anchor);
}

// Intersection with the chosen plane, excluding nearly parallel rays.
static bool rayPlanePoint(const PickingRay& ray, const glm::vec3& point,
                          const glm::vec3& normal, glm::vec3& result) {
    const float denominator = glm::dot(ray.direction, normal);
    if (std::abs(denominator) < 1e-5f) return false;
    const float t = glm::dot(point - ray.origin, normal) / denominator;
    if (t < 0.0f) return false;
    result = ray.origin + t * ray.direction;
    return true;
}

// Checks that the clicked point belongs to the currently selected object.
// For OBJ models the Picker returns a sub-mesh that represents the model.
static bool isCurrentSelection(const Scene&, const GuiLayer& gui, int hit) {
    return hit >= 0 && gui.selected() == hit;
}

void InputController::update(GLFWwindow* window, Camera& camera, Scene& scene,
                             GuiLayer& gui, const Picker& picker,
                             ViewportManager& viewportManager, float dt) {
    InputState& input = state_;
    const bool escapePressed = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
    if (escapePressed && !input.previousEscape) {
        if (input.freeLook) {
            input.freeLook = false;
            input.freeLookMouseReady = false;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        } else if (input.moving && input.moveTarget) {
            input.moveTarget->position = input.originalPosition;
            input.moveTarget->updateModelMatrix();
            input.moving = false;
            input.moveTarget = nullptr;
            input.moveMode = false;
            input.canPick = false;
        } else if (input.moveMode) {
            input.moveMode = false;
        } else {
            glfwSetWindowShouldClose(window, true);
        }
    }
    input.previousEscape = escapePressed;
    if (escapePressed) return;

    const bool f6 = glfwGetKey(window, GLFW_KEY_F6) == GLFW_PRESS;
    if (f6 && !input.previousF6 && !ImGui::GetIO().WantCaptureKeyboard) {
        // F6 is available only in the single view.
        if (input.freeLook || !viewportManager.fourViews()) {
            input.freeLook = !input.freeLook;
            input.freeLookMouseReady = false;
            input.mouseDown = false;
            input.draggingScene = false;
            input.canPick = false;
            glfwSetInputMode(window, GLFW_CURSOR,
                             input.freeLook ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        }
    }
    input.previousF6 = f6;

    if (input.freeLook) {
        double x = 0.0, y = 0.0;
        glfwGetCursorPos(window, &x, &y);
        if (input.freeLookMouseReady) {
            camera.rotateFreeLook(static_cast<float>(x - input.freeLookLastX),
                                  static_cast<float>(y - input.freeLookLastY), 0.003f);
        }
        input.freeLookLastX = x;
        input.freeLookLastY = y;
        input.freeLookMouseReady = true;
        const float step = 9.0f * dt;
        float forward = 0.0f, right = 0.0f, vertical = 0.0f;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) forward += step;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) forward -= step;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) right += step;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) right -= step;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) vertical += step;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) vertical -= step;
        camera.moveFreeLook(forward, right, vertical);
        // F5 leaves Free Look and enables the four views.
        const bool f5 = glfwGetKey(window, GLFW_KEY_F5) == GLFW_PRESS;
        if (f5 && !input.previousF5) {
            input.freeLook = false;
            input.freeLookMouseReady = false;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            viewportManager.toggleFourViews(scene);
        }
        input.previousF5 = f5;
        return;
    }
    // ImGui handles clicks on its own controls and popups.

    // Checks whether the mouse is used by ImGui or is over one of its windows.

    bool mouseOnGui = ImGui::GetIO().WantCaptureMouse ||
                      ImGui::IsWindowHovered(ImGuiHoveredFlags_AnyWindow);

    // Checks whether ImGui wants to handle keyboard input,
    // for example when the user is typing in a text field
    bool keyboardOnGui = ImGui::GetIO().WantCaptureKeyboard;

    // when ImGui does not want to handle keyboard input
    if (!keyboardOnGui) {
        bool tab = glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS;
        if (tab && !input.previousTab) gui.toggleNavigationMode();
        input.previousTab = tab;
        // F5: toggles single view and four viewports; one change per key press.
        const bool f5 = glfwGetKey(window, GLFW_KEY_F5) == GLFW_PRESS;
        if (f5 && !input.previousF5) viewportManager.toggleFourViews(scene);
        input.previousF5 = f5;
        const bool g = glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS;
        if (g && !input.previousG && !input.moving) input.moveMode = !input.moveMode;
        input.previousG = g;
        bool space = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        if (space && !input.previousSpace) gui.toggleWireframe();
        input.previousSpace = space;

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) gui.setAxis("X");
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) gui.setAxis("Y");
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) gui.setAxis("Z");
        // In the four views, the keyboard moves ONLY the F5 overview camera.
        // In the single view, the original behavior is unchanged.
        if (viewportManager.fourViews()) {
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
                viewportManager.orbitPerspective(-dt, 0);
            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
                viewportManager.orbitPerspective(dt, 0);
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
                viewportManager.orbitPerspective(0, dt);
            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
                viewportManager.orbitPerspective(0, -dt);
            // The city is large: the F5 overview uses a higher speed.
            const float step = 25.0f * dt;
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                viewportManager.movePerspective(step, 0, 0);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
                viewportManager.movePerspective(-step, 0, 0);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
                viewportManager.movePerspective(0, -step, 0);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                viewportManager.movePerspective(0, step, 0);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
                viewportManager.movePerspective(0, 0, step);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
                viewportManager.movePerspective(0, 0, -step);
        } else {
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) camera.orbit(-dt, 0);
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camera.orbit(dt, 0);
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camera.orbit(0, dt);
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camera.orbit(0, -dt);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.moveLocal(5*dt,0,0);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.moveLocal(-5*dt,0,0);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.moveLocal(0,-5*dt,0);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.moveLocal(0,5*dt,0);
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera.moveLocal(0,0,5*dt);
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.moveLocal(0,0,-5*dt);
        }


// TRS on the selected Object only: all its Instances follow the movement.
Transform* target=nullptr;
if (gui.selected()>=0 &&
    static_cast<std::size_t>(gui.selected())<scene.objectCount())
    target=&scene.object(static_cast<std::size_t>(gui.selected()));
if (target && !input.moving) {
    glm::vec3 axis(0.0f);
    if (gui.axis()=="X") axis.x=1;
    else if (gui.axis()=="Z") axis.z=1;
    else axis.y=1;
    bool changed=false;
    if (glfwGetKey(window,GLFW_KEY_T)==GLFW_PRESS) {
        target->position += axis*(3.0f*dt);
        gui.setOperation("Translation"); changed=true;
    }
    if (glfwGetKey(window,GLFW_KEY_R)==GLFW_PRESS) {
        target->rotation += axis*glm::degrees(dt);
        gui.setOperation("Rotation"); changed=true;
    }
    if (glfwGetKey(window,GLFW_KEY_H)==GLFW_PRESS) {
        target->scale *= 1.0f+dt*0.5f;
        gui.setOperation("Scaling"); changed=true;
    }
    if (changed) target->updateModelMatrix();
}
const bool del=glfwGetKey(window,GLFW_KEY_DELETE)==GLFW_PRESS;
if (del && !input.previousDelete) {
    if (gui.selected()>=0) {
        scene.removeObject(static_cast<std::size_t>(gui.selected()));
        gui.clearSelection();
    }
}
        input.previousDelete = del;
    }

    // Mouse: a short click selects, dragging with G moves the object.
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    const bool left = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    if (left && !input.mouseDown) {
        input.draggingScene = !mouseOnGui;
        input.canPick = !mouseOnGui;
        input.pressedX = x;
        input.pressedY = y;
        // Stores the view where the mouse gesture started.
        input.navigationRegionKind = !mouseOnGui
            ? viewportManager.regionAtCursor(window, x, y) : -1;

        // The transform is read from the same selection used by the GUI.
        const int pressedHit = !mouseOnGui
            ? viewportManager.pickAtCursor(window, scene, camera, picker, x, y)
            : -1;
        // In G mode, ONLY the anchor of the current selection is dragged.
        // Clicking another anchor selects the new object.
        if (input.moveMode && !mouseOnGui &&
            isCurrentSelection(scene, gui, pressedHit)) {
            Transform* target = nullptr;
            glm::mat3 parentLinear(1.0f);
            glm::vec3 anchor(0.0f);
            MouseRegionRay mouseRay;
            if (selectedTransform(scene, gui, target, parentLinear, anchor) &&
                target && viewportManager.cursorRay(window, camera, x, y, mouseRay)) {
                // Checks that the parent transform is invertible.
                if (std::abs(glm::determinant(parentLinear)) > 1e-15f) {
                    glm::vec3 normal(0.0f, 1.0f, 0.0f); // Perspective = XZ
                    if (mouseRay.kind == 0) normal = glm::vec3(0, 0, 1); // XY
                    if (mouseRay.kind == 1) normal = glm::vec3(0, 1, 0); // XZ
                    if (mouseRay.kind == 2) normal = glm::vec3(1, 0, 0); // YZ
                    glm::vec3 hit;
                    // If in perspective the ray is parallel to XZ,
                    // the drag is not started instead of producing unstable coordinates.
                    if (rayPlanePoint(mouseRay.ray, anchor, normal, hit)) {
                        input.moving = true;
                        input.moveTarget = target;
                        input.originalPosition = target->position;
                        input.anchorAtPress = anchor;
                        input.grabPoint = hit;
                        input.planeNormal = normal;
                        input.parentToWorld = parentLinear;
                        input.dragRegionKind = mouseRay.kind;
                        input.canPick = false;
                        gui.setOperation("Mouse translation");
                    }
                }
            }
        }
    }

    if (input.moving && left && input.moveTarget) {
        MouseRegionRay mouseRay;
        if (viewportManager.cursorRay(window, camera, x, y, mouseRay) &&
            mouseRay.kind == input.dragRegionKind) {
            glm::vec3 hit;
            if (rayPlanePoint(mouseRay.ray, input.anchorAtPress,
                              input.planeNormal, hit)) {
                const glm::vec3 deltaWorld = hit - input.grabPoint;
                // Converts the translation into the parent reference frame.
                const glm::vec3 deltaLocal =
                    glm::inverse(input.parentToWorld) * deltaWorld;
                // The displacement is relative to the mouse-down.
                // The TRS parameters are updated as in the original project.
                input.moveTarget->position = input.originalPosition + deltaLocal;
                input.moveTarget->updateModelMatrix();
            }
        }
    }

    if (!left && input.mouseDown) {
        if (input.moving) {
            input.moving = false;
            input.moveTarget = nullptr;
            input.canPick = false;
        } else if (input.canPick && !mouseOnGui &&
                   std::abs(x - input.pressedX) < 4.0 &&
                   std::abs(y - input.pressedY) < 4.0) {
            input.pickPending = true;
            input.pickX = x;
            input.pickY = y;
        }
    }

    // Camera orbit also when G (moveMode) is active.
    // If the drag started on the selected anchor, input.moving is true:
    // in that case the object is moved and the camera does NOT orbit.
    // A small movement (< 4 pixels) is still a click for picking.
    const double dxFromPress = x - input.pressedX;
    const double dyFromPress = y - input.pressedY;
    const bool isMouseDrag =
        dxFromPress * dxFromPress + dyFromPress * dyFromPress >= 16.0;

    if (left && input.mouseDown && input.draggingScene &&
        !input.moving && !mouseOnGui &&
        (gui.navigationMode() || viewportManager.fourViews()) && isMouseDrag) {
        input.canPick = false;
        const float dx = float(x - input.lastX);
        const float dy = float(y - input.lastY);
        if (!viewportManager.fourViews()) {
            camera.orbit(dx * 0.007f, -dy * 0.007f);
        } else if (viewportManager.regionAtCursor(window, x, y) ==
                   input.navigationRegionKind) {
            if (input.navigationRegionKind == 3) {
                // F5 perspective: orbits its own camera, not the main one.
                viewportManager.orbitPerspective(dx * 0.007f, -dy * 0.007f);
            } else if (input.navigationRegionKind >= 0 &&
                       input.navigationRegionKind <= 2) {
                // Orthographic: dragging the scene pans it.
                int fw = 0, fh = 0;
                glfwGetFramebufferSize(window, &fw, &fh);
                viewportManager.panOrthographic(input.navigationRegionKind,
                                                dx, dy, fh / 2, fw / 2);
            }
        }
    }

    if (!left) input.draggingScene = false;
    input.mouseDown = left;
    input.lastX = x;
    input.lastY = y;

}

int InputController::updateSelectionAndHover(GLFWwindow* window, Scene& scene,
                                              Camera& camera, GuiLayer& gui,
                                              const Picker& picker,
                                              ViewportManager& viewportManager) {
    InputState& input = state_;

    // Keeps the behavior of the original main(): the short click
    // is resolved before rendering the scene.
    if (!input.freeLook && input.pickPending) {
        const int selectedIndex = viewportManager.pickAtCursor(
            window, scene, camera, picker, input.pickX, input.pickY);
        gui.setSelected(selectedIndex);
        input.pickPending = false;
    }

    int hoveredIndex = -1;
    double mouseX = 0.0, mouseY = 0.0;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    const bool mouseOnGui = ImGui::GetIO().WantCaptureMouse ||
        ImGui::IsWindowHovered(ImGuiHoveredFlags_AnyWindow);
    if (!input.freeLook && gui.showAnchor() && !mouseOnGui &&
        !input.moving && !input.mouseDown) {
        hoveredIndex = viewportManager.pickAtCursor(
            window, scene, camera, picker, mouseX, mouseY);
    }
    return hoveredIndex;
}

void InputController::drawHoveredLabel(const Scene& scene, int hoveredIndex) {
    if (hoveredIndex < 0 ||
        static_cast<std::size_t>(hoveredIndex) >= scene.objectCount()) return;

    const std::string label = scene.object(
        static_cast<std::size_t>(hoveredIndex)).name;
    const ImVec2 textSize = ImGui::CalcTextSize(label.c_str());
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const ImVec2 cursor = ImGui::GetMousePos();
    const float labelWidth = textSize.x + 18.0f;
    const float labelHeight = textSize.y + 12.0f;
    const float x = std::max(0.0f,
        std::min(cursor.x + 18.0f, display.x - labelWidth));
    const float y = std::max(0.0f,
        std::min(cursor.y + 18.0f, display.y - labelHeight));
    ImDrawList* overlay = ImGui::GetForegroundDrawList();
    overlay->AddRectFilled(ImVec2(x, y),
        ImVec2(x + labelWidth, y + labelHeight),
        IM_COL32(24, 34, 48, 235), 4.0f);
    overlay->AddText(ImVec2(x + 9.0f, y + 6.0f),
        IM_COL32(255, 242, 125, 255), label.c_str());
}
