#include "input/InputController.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <string>

#include "scene/Camera.h"
#include "scene/Scene.h"
#include "ui/GuiLayer.h"
#include "input/Picker.h"
#include "ui/ViewportManager.h"

// -----------------------------------------------------------------------------
// Mode switching
// -----------------------------------------------------------------------------
void InputController::setMenuMode(GLFWwindow* window, bool enabled) {
    InputState& s = state_;
    s.menuMode = enabled;

    // 1. Cursor: NORMAL = visible and free; DISABLED = hidden and locked to
    //    the window, with unlimited virtual movement (FPS style).
    glfwSetInputMode(window, GLFW_CURSOR,
                     enabled ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);

    // 2. Raw mouse motion: reads the physical mouse movement without the
    //    operating system acceleration. Only meaningful while captured.
    if (glfwRawMouseMotionSupported())
        glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION,
                         enabled ? GLFW_FALSE : GLFW_TRUE);

    // 3. ImGui still receives mouse events while the cursor is captured:
    //    NoMouse prevents invisible clicks on (hidden) widgets in play mode.
    ImGuiIO& io = ImGui::GetIO();
    if (enabled) io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
    else         io.ConfigFlags |=  ImGuiConfigFlags_NoMouse;

    // 4. When the menu opens, put the cursor in the middle of the window.
    if (enabled) {
        int w = 0, h = 0;
        glfwGetWindowSize(window, &w, &h);
        glfwSetCursorPos(window, w * 0.5, h * 0.5);
    }

    // 5. Reset the per-mode state so nothing leaks between modes.
    s.firstMouse = true;
    s.mouseDown = false;
    s.canPick = false;
    s.pickPending = false;
    s.rightDown = false;
}

// -----------------------------------------------------------------------------
// Per-frame update
// -----------------------------------------------------------------------------
void InputController::update(GLFWwindow* window, Camera& camera, Scene& scene,
                             GuiLayer& gui, const Picker& picker,
                             ViewportManager& viewportManager, float dt) {
    (void)scene; (void)gui; (void)picker; (void)viewportManager;
    InputState& s = state_;
    const ImGuiIO& io = ImGui::GetIO();

    // The application starts in play mode with the mouse captured.
    if (!s.initialized) {
        setMenuMode(window, false);
        s.initialized = true;
    }

    // ESC: regular application shutdown.
    const bool escape = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
    if (escape && !s.previousEscape) glfwSetWindowShouldClose(window, GLFW_TRUE);
    s.previousEscape = escape;

    // TAB: toggle play/menu. Edge detection (pressed now, not pressed in the
    // previous frame) gives exactly one toggle per key press. TAB is ignored
    // while the user is typing in an ImGui text field.
    const bool tab = glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS;
    if (tab && !s.previousTab && !io.WantTextInput) setMenuMode(window, !s.menuMode);
    s.previousTab = tab;

    if (s.menuMode) {
        updateMenuMouse(window);
        // Free camera: the world can be explored with the cursor released,
        // as in the original editor. Otherwise the camera stays still and
        // mouse and keyboard belong to the GUI.
        if (freeCamera) {
            updateMenuLook(window, camera, dt);
            if (!io.WantCaptureKeyboard) updateFlyMovement(window, camera, dt);
        }
        return;
    }

    // --- Mouse look -------------------------------------------------------
    // With GLFW_CURSOR_DISABLED the cursor position is virtual and unbounded:
    // the difference from the previous frame is the mouse movement.
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    if (s.firstMouse) {
        s.lastX = x;
        s.lastY = y;
        s.firstMouse = false;
    }
    const float deltaX = static_cast<float>(x - s.lastX);
    const float deltaY = static_cast<float>(y - s.lastY);
    s.lastX = x;
    s.lastY = y;
    camera.rotateFirstPerson(deltaX, deltaY, mouseSensitivity);

    // --- Keyboard movement --------------------------------------------------
    if (freeCamera) {
        updateFlyMovement(window, camera, dt);
        return;
    }
    const bool running = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;

    // Walk mode. Input direction in camera space: x = right, y = forward.
    glm::vec2 direction(0.0f);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) direction.y += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) direction.y -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) direction.x += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) direction.x -= 1.0f;

    // Normalizing keeps diagonal movement (W+D) as fast as straight movement:
    // without it the length would be sqrt(2) = 1.41 times larger.
    const float length = glm::length(direction);
    if (length > 0.0f) direction /= length;
    // distance = speed * time: frame-rate independent movement.
    const float distance = walkSpeed * (running ? runMultiplier : 1.0f) * dt;
    // Called every frame (even with zero movement): after leaving fly mode
    // it brings the observer back to the floor at camera.eyeHeight.
    camera.moveFirstPerson(direction.y * distance, direction.x * distance);
}

// Fly mode (the previous Free Look): horizontal movement plus Q/E for the
// height, which is NOT clamped to the eye height.
void InputController::updateFlyMovement(GLFWwindow* window, Camera& camera, float dt) {
    const bool running = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
    const float step = flySpeed * (running ? runMultiplier : 1.0f) * dt;
    float forward = 0.0f, right = 0.0f, vertical = 0.0f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) forward += step;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) forward -= step;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) right += step;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) right -= step;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) vertical += step;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) vertical -= step;
    camera.moveFreeLook(forward, right, vertical);
}

// Menu mode with free camera: the cursor is visible, so the view is rotated
// with the arrow keys or by dragging with the right mouse button.
void InputController::updateMenuLook(GLFWwindow* window, Camera& camera, float dt) {
    InputState& s = state_;
    const ImGuiIO& io = ImGui::GetIO();

    // Arrow keys: 90 degrees per second.
    if (!io.WantCaptureKeyboard) {
        const float turn = 90.0f * dt;
        float yawStep = 0.0f, pitchStep = 0.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  yawStep -= turn;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) yawStep += turn;
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    pitchStep += turn;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  pitchStep -= turn;
        // rotateFirstPerson works in pixels * sensitivity: sensitivity 1
        // means the deltas are already in degrees (pitch uses -deltaY).
        if (yawStep != 0.0f || pitchStep != 0.0f)
            camera.rotateFirstPerson(yawStep, -pitchStep, 1.0f);
    }

    // Right mouse button drag, ignored when it starts over the GUI.
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    const bool right = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    if (right && !s.rightDown && io.WantCaptureMouse) return; // drag started on the GUI
    if (right && s.rightDown) {
        camera.rotateFirstPerson(static_cast<float>(x - s.rightLastX),
                                 static_cast<float>(y - s.rightLastY),
                                 mouseSensitivity);
    }
    s.rightDown = right;
    s.rightLastX = x;
    s.rightLastY = y;
}

// Menu mode: a short click outside the GUI requests a pick.
void InputController::updateMenuMouse(GLFWwindow* window) {
    InputState& s = state_;
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    const bool left = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    const bool mouseOnGui = ImGui::GetIO().WantCaptureMouse;

    if (left && !s.mouseDown) {
        s.canPick = !mouseOnGui;
        s.pressedX = x;
        s.pressedY = y;
    }
    // A press and release without moving more than 4 pixels is a click.
    if (!left && s.mouseDown && s.canPick && !mouseOnGui &&
        std::abs(x - s.pressedX) < 4.0 && std::abs(y - s.pressedY) < 4.0) {
        s.pickPending = true;
        s.pickX = x;
        s.pickY = y;
    }
    s.mouseDown = left;
}

int InputController::updateSelectionAndHover(GLFWwindow* window, Scene& scene,
                                              Camera& camera, GuiLayer& gui,
                                              const Picker& picker,
                                              ViewportManager& viewportManager) {
    InputState& s = state_;
    // Selection and hover exist only in menu mode, where the cursor is visible.
    if (!s.menuMode) return -1;

    if (s.pickPending) {
        const int selectedIndex = viewportManager.pickAtCursor(
            window, scene, camera, picker, s.pickX, s.pickY);
        gui.setSelected(selectedIndex);
        s.pickPending = false;
    }

    int hoveredIndex = -1;
    double mouseX = 0.0, mouseY = 0.0;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    if (gui.showAnchor() && !ImGui::GetIO().WantCaptureMouse && !s.mouseDown) {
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
