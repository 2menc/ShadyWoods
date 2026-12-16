#include "ui/GuiLayer.h"
#include "rendering/Renderer.h"
#include "input/InputController.h"
#include "world/Moon.h"
#include "mesh/ObjLoader.h"
#include "rendering/Texture2D.h"
#include "rendering/LightingSystem.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <glm/common.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
#include <exception>
#include <filesystem>
#include <cstdint>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#pragma comment(lib, "Comdlg32.lib")
#endif

namespace {
#ifdef _WIN32
// Finds an asset folder starting from the VS2022 working directory.
// Handles launching both from the project root and from build/Debug or build/Release.
std::filesystem::path findAssetFolder(const std::string& folderName) {
    std::filesystem::path base = std::filesystem::current_path();
    for (int level = 0; level < 6; ++level) {
        const auto candidate = base / folderName;
        if (std::filesystem::is_directory(candidate))
            return std::filesystem::absolute(candidate);
        if (!base.has_parent_path() || base == base.parent_path()) break;
        base = base.parent_path();
    }
    return {}; // Windows uses its own default folder.
}

std::string pickFile(const wchar_t* filter, const wchar_t* ext,
                     const std::string& initialFolder) {
    wchar_t fileName[32768] = L"";
    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = GetActiveWindow();
    dialog.lpstrFilter = filter;
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = 32768;
    dialog.lpstrDefExt = ext;

    const std::filesystem::path directory = findAssetFolder(initialFolder);
    const std::wstring directoryW = directory.wstring();
    if (!directory.empty()) dialog.lpstrInitialDir = directoryW.c_str();

    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
                   OFN_EXPLORER | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&dialog)) return {};

    const int bytes = WideCharToMultiByte(
        CP_UTF8, 0, fileName, -1, nullptr, 0, nullptr, nullptr);
    if (bytes <= 1) return {};

    std::string result(static_cast<std::size_t>(bytes), '\0');
    if (!WideCharToMultiByte(CP_UTF8, 0, fileName, -1,
                             &result[0], bytes, nullptr, nullptr)) return {};
    result.pop_back();
    return result;
}
#endif
bool copyPath(char* dst, std::size_t capacity, const std::string& value) {
    if (value.empty() || value.size() >= capacity) return false;
    std::copy(value.begin(), value.end(), dst);
    dst[value.size()]='\0';
    return true;
}
}
GuiLayer::GuiLayer(GLFWwindow* window, Scene& scene,
                   const GeometryLibrary& geometries, TextureLibrary& textures)
    : scene_(scene), textures_(textures), 
        geometryIds_{geometries.cube, geometries.plane, geometries.pyramid,
                   geometries.sphere, geometries.torus, geometries.cylinder,
                   geometries.cone} {

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
#ifdef _WIN32
    // system font, if it is missing ImGui keeps its default one
    if (std::filesystem::exists("C:/Windows/Fonts/segoeui.ttf"))
        ImGui::GetIO().Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 19.0f);
#endif
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}
GuiLayer::~GuiLayer() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
void GuiLayer::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}
void GuiLayer::render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
bool GuiLayer::editTransform(Transform& t) {
    // As in the previous project: three rows edit the TRS directly.
    // The matrix is updated only when the parameters change.
    bool changed = ImGui::DragFloat3("Translation (X,Y,Z)", &t.position.x, 0.05f);
    changed |= ImGui::DragFloat3("Rotation XYZ (degrees)", &t.rotation.x, 0.5f);
    if (ImGui::DragFloat3("Scale (X,Y,Z)", &t.scale.x, 0.02f)) {
        t.scale = glm::max(t.scale, glm::vec3(0.001f));
        changed = true;
    }
    if (changed) t.updateModelMatrix();

    if (ImGui::TreeNode("4x4 model matrix")) {
        for (int r = 0; r < 4; ++r)
            ImGui::Text("% .3f  % .3f  % .3f  % .3f",
                        t.modelMatrix[0][r], t.modelMatrix[1][r],
                        t.modelMatrix[2][r], t.modelMatrix[3][r]);
        ImGui::TreePop();
    }
    return changed;
}
void GuiLayer::drawObjectEditor() {
    // The full list of all Objects is no longer shown.
    // The Object is chosen through picking in the viewport.
    if (selected_ < 0 ||
        static_cast<std::size_t>(selected_) >= scene_.objectCount()) {
        ImGui::TextWrapped("Click an object in the scene to see its parts.");
    }
    if (ImGui::CollapsingHeader("Create or import new objects")) {
    ImGui::SeparatorText("Add primitive");
    const char* names[]={"Cube","Plane","Pyramid","Sphere","Torus","Cylinder","Cone"};
    ImGui::Combo("Geometry",&type_,names,7);
    if (ImGui::Button("Add object")) {
        const std::string name=std::string(names[type_])+" "+std::to_string(++counters_[type_]);
        const std::size_t id=scene_.addInstance(geometryIds_[type_],name);
        // Global TRS on the Object, material and geometry on the Instance.
        Object& createdObject = scene_.object(scene_.ownerOf(id));
        createdObject.position = glm::vec3(0,1,0);
        createdObject.updateModelMatrix();
        scene_.centerObjectPivot(scene_.ownerOf(id));
        Instance& part = scene_.instance(id);
        part.material.lighting=true;
        part.material.shadingMode=2;
        setSelected(static_cast<int>(scene_.objectCount()-1));
        partIndex_=0;
    }
    ImGui::SeparatorText("OBJ import");
    ImGui::InputText("OBJ path",modelPath_,sizeof(modelPath_));
#ifdef _WIN32
    ImGui::SameLine();
    if (ImGui::Button("Browse OBJ")) {
        const wchar_t filter[]=L"OBJ (*.obj)\0*.obj\0All (*.*)\0*.*\0";
        if (!copyPath(modelPath_,sizeof(modelPath_),pickFile(filter,L"obj","models")))
            message_="No file selected or path too long";
    }
#endif
    ImGui::Checkbox("Normalize",&normalizeObj_);
    if (ImGui::Button("Import OBJ")) {
        try {
            if (!modelPath_[0]) throw std::runtime_error("Select an OBJ file");
            const std::size_t before=scene_.objectCount();
            ObjLoader::loadInto(scene_, textures_, modelPath_, normalizeObj_);
            if (scene_.objectCount()>before) setSelected(static_cast<int>(before));
            message_="Import completed";
        } catch (const std::exception& e) { message_=e.what(); }
    }
    }
    if (selected_<0 || static_cast<std::size_t>(selected_)>=scene_.objectCount()) return;
    Object& obj=scene_.object(static_cast<std::size_t>(selected_));
    ImGui::SeparatorText("Selected Object");
    ImGui::Text("%s: %d mesh",obj.name.c_str(),static_cast<int>(obj.instances.size()));
    ImGui::Checkbox("Visible##object",&obj.visible);
    ImGui::Checkbox("Selectable##object",&obj.selectable);
    editTransform(obj);
    ImGui::Text("Local pivot: %.2f, %.2f, %.2f",
                obj.pivot.x, obj.pivot.y, obj.pivot.z);
    if (ImGui::Button("Center pivot on geometry")) {
        if (!scene_.centerObjectPivot(static_cast<std::size_t>(selected_)))
            message_ = "Cannot compute the pivot: geometry not available";
    }
    ImGui::SeparatorText("Object parts");
    for (std::size_t k=0; k<obj.instances.size(); ++k) {
        ImGui::PushID(static_cast<int>(k));
        if (ImGui::Selectable(obj.instances[k].name.c_str(),
                              highlightedPart_ == static_cast<int>(k))) {
            partIndex_ = static_cast<int>(k);
            highlightedPart_ = static_cast<int>(k);
        }
        ImGui::PopID();
    }
    if (!obj.instances.empty()) {
        partIndex_=std::min(partIndex_,static_cast<int>(obj.instances.size()-1));
        ImGui::SeparatorText("Part transform");
        Instance& part=obj.instances[static_cast<std::size_t>(partIndex_)];
        ImGui::PushID("PartTransform");
        ImGui::Checkbox("Visible",&part.visible);
        editTransform(part);
        ImGui::PopID();
    }
    if (ImGui::Button("Delete whole Object")) {
        scene_.removeObject(static_cast<std::size_t>(selected_));
        clearSelection();
        partIndex_=0;
    }
}
void GuiLayer::drawMaterials() {
    if (selected_<0 || static_cast<std::size_t>(selected_)>=scene_.objectCount()) {
        ImGui::TextWrapped("Click an object in the scene to edit its material.");
        return;
    }
    Object& obj=scene_.object(static_cast<std::size_t>(selected_));
    if (obj.instances.empty()) return;
    partIndex_=std::min(partIndex_,static_cast<int>(obj.instances.size()-1));
    Instance& part=obj.instances[static_cast<std::size_t>(partIndex_)];
    ImGui::Text("Material of %s",part.name.c_str());
    ImGui::Checkbox("Uniform color",&part.useUniformColor);
    ImGui::ColorEdit3("Instance color",&part.color.x);
    Material& m=part.material;
    ImGui::Checkbox("Lighting",&m.lighting);
    const char* modes[]={"Flat","Gouraud","Phong"};
    ImGui::Combo("Shading",&m.shadingMode,modes,3);
    ImGui::ColorEdit3("Diffuse",&m.diffuseColor.x);
    ImGui::ColorEdit3("Specular",&m.specularColor.x);
    ImGui::SliderFloat("Shininess",&m.shininess,1.0f,256.0f);
    ImGui::DragFloat2("UV tiling",&m.uvTiling.x,0.05f,0.1f,40.0f);
    m.uvTiling=glm::clamp(m.uvTiling,glm::vec2(0.1f),glm::vec2(40.0f));
    ImGui::Checkbox("Use texture",&m.useTexture);
    ImGui::InputText("Texture PNG/JPG",texturePath_,sizeof(texturePath_));
#ifdef _WIN32
    ImGui::SameLine();
    if (ImGui::Button("Browse texture")) {
        const wchar_t filter[]=L"Images (*.png;*.jpg)\0*.png;*.jpg;*.jpeg\0All (*.*)\0*.*\0";
        const std::string chosen = pickFile(filter, L"png", "textures");
        if (!chosen.empty()) {
            if (copyPath(texturePath_, sizeof(texturePath_), chosen)) {
                try {
                    // Shows the texture before applying it to the material.
                    previewTexture_ = textures_.load(chosen);
                    message_ = "Texture selected: press Load texture to apply it";
                } catch (const std::exception& e) {
                    previewTexture_.reset();
                    message_ = e.what();
                }
            } else {
                previewTexture_.reset();
                message_ = "Texture path too long";
            }
        }
    }
#endif
    if (previewTexture_) {
        ImGui::TextUnformatted("Selected texture preview:");
        // The vertical UV coordinates compensate for the flip in stb_image.
        ImGui::Image((ImTextureID)(intptr_t)previewTexture_->id(),
                     ImVec2(160.0f, 160.0f),
                     ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
    }
    if (ImGui::Button("Load texture")) {
        try {
            if (!texturePath_[0]) throw std::runtime_error("Select a texture");
            m.diffuseTexture=textures_.load(texturePath_);
            previewTexture_ = m.diffuseTexture;
            m.useTexture=true;
            m.diffuseColor=glm::vec3(1);
            message_="Texture loaded";
        } catch (const std::exception& e) { message_=e.what(); }
    }
    ImGui::SameLine();
    if (ImGui::Button("Remove texture")) {
        m.diffuseTexture.reset();
        m.useTexture=false;
    }
    if (part.hasImportedMaterial && ImGui::Button("Restore MTL")) {
        m=part.importedMaterial;
        part.useUniformColor=false;
        part.color=glm::vec3(1);
    }
    if (part.hasOriginalProceduralMaterial && ImGui::Button("Restore original material")) {
        m=part.originalProceduralMaterial;
        part.color=part.originalProceduralColor;
        part.useUniformColor=part.originalProceduralUseUniformColor;
    }
    if (ImGui::Button("Apply material to all parts")) {
        for (auto& other : obj.instances) other.material=m;
    }
}
void GuiLayer::draw(Renderer& renderer, InputController& input, Moon& moon,
                    LightingSystem& lighting, const glm::vec3& playerPosition) {
    ImGui::SetNextWindowSize(ImVec2(435,700),ImGuiCond_FirstUseEver);
    ImGui::Begin("3D Scene - Objects and Instances");
    if (ImGui::BeginTabBar("Panels")) {
        if (ImGui::BeginTabItem("Scene")) {
            ImGui::ColorEdit4("Background",&background_.x);
            ImGui::Checkbox("Wireframe",&wireframe_);
            ImGui::Checkbox("Show anchor",&showAnchor_);
            float anchorPixels = renderer.anchorSizePixels();
            if (ImGui::SliderFloat("Anchor size (pixels)", &anchorPixels, 3.0f, 35.0f, "%.0f"))
                renderer.setAnchorSizePixels(anchorPixels);
            ImGui::Checkbox("Skybox",&showCubemap_);

            // player position
            ImGui::SeparatorText("Player");
            glm::vec3 position = playerPosition;   // copy: the widget needs a non-const float*
            ImGui::InputFloat3("Position", &position.x, "%.2f", ImGuiInputTextFlags_ReadOnly);

            ImGui::SeparatorText("Moon");
            // Moves both the visible disc and its light (a zero vector has no direction).
            glm::vec3 d = moon.direction;
            if (ImGui::DragFloat3("Moon direction", &d.x, 0.01f) && glm::length(d) > 0.001f)
                moon.direction = d;

            ImGui::SeparatorText("Lights");
            for (std::size_t i = 0; i < lighting.lights().size(); ++i) {
                Light& light = lighting.light(i);
                ImGui::PushID(static_cast<int>(i));
                ImGui::Checkbox(light.name.c_str(), &light.enabled);
                // Intensity is uploaded to the shader every frame, so the change is immediate.
                ImGui::SliderFloat("Intensity", &light.intensity, 0.0f, 3.0f, "%.2f");
                // the moon is directional: it has no position, only the direction above
                if (light.type == LightType::Point) {
                    ImGui::Checkbox("Follow camera", &light.followsCamera);
                    if (light.followsCamera) {
                        ImGui::TextDisabled("Uncheck to move it with X, Y, Z");
                    } else {
                        // when it follows the camera updateFollowers() overwrites the position every frame
                        ImGui::SliderFloat("X", &light.position.x, -75.0f, 75.0f);
                        ImGui::SliderFloat("Y", &light.position.y, 0.0f, 20.0f);
                        ImGui::SliderFloat("Z", &light.position.z, -75.0f, 75.0f);
                    }
                }
                ImGui::PopID();
            }

            ImGui::SeparatorText("Shading");
            const char* specularModels[] = { "Phong", "Blinn-Phong" };
            int specular = static_cast<int>(lighting.specularModel);
            if (ImGui::Combo("Specular model", &specular, specularModels, 2))
                lighting.specularModel = static_cast<SpecularModel>(specular);

            // same mode for every object (each part can still change it in the Materials tab)
            const char* shadingModes[] = { "Flat", "Gouraud", "Phong" };
            int shading = static_cast<int>(lighting.shadingMode);
            if (ImGui::Combo("Shading mode", &shading, shadingModes, 3)) {
                lighting.shadingMode = static_cast<ShadingMode>(shading);
                for (std::size_t o = 0; o < scene_.objectCount(); ++o)
                    for (Instance& part : scene_.object(o).instances)
                        part.material.shadingMode = shading;
            }
            ImGui::SeparatorText("First-person navigation");
            ImGui::SliderFloat("Mouse sensitivity", &input.mouseSensitivity, 0.02f, 0.5f, "%.2f deg/px");
            ImGui::Checkbox("Free camera (fly)", &input.freeCamera);
            ImGui::SameLine();
            if (ImGui::Button("Reset visit")) input.resetRequested = true;
            if (input.freeCamera) {
                ImGui::SameLine();
                ImGui::TextDisabled("Q/E: up/down");
                ImGui::TextWrapped("Also with this panel open: WASD/Q/E move, arrows or right-drag rotate.");
                ImGui::SliderFloat("Fly speed", &input.flySpeed, 1.0f, 40.0f, "%.1f u/s");
            }
            ImGui::Separator();
            ImGui::TextWrapped("TAB: back to the game | Mouse: look | WASD: walk | SHIFT: run | SPACE: jump | Q/E: up/down (free camera) | R: reset visit | ESC: quit");
            ImGui::EndTabItem();
        }
        // After picking, the parts tab is opened automatically.
        const ImGuiTabItemFlags objectTabFlags = selectionTabPending_
            ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
        if (ImGui::BeginTabItem("Objects", nullptr, objectTabFlags)) {
            drawObjectEditor();
            ImGui::EndTabItem();
        }
        selectionTabPending_ = false;
        if (ImGui::BeginTabItem("Materials")) { drawMaterials(); ImGui::EndTabItem(); }
        ImGui::EndTabBar();
    }
    if (!message_.empty()) ImGui::TextWrapped("%s",message_.c_str());
    ImGui::End();
}

// Drawn with the foreground draw list: no ImGui window, so nothing can
// receive clicks or keyboard focus while the mouse is captured.
void GuiLayer::drawPlayHud() const {
    ImDrawList* overlay = ImGui::GetForegroundDrawList();
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    const ImVec2 center(viewport->Pos.x + viewport->Size.x * 0.5f,
                        viewport->Pos.y + viewport->Size.y * 0.5f);
    // Crosshair: two short lines with a dark outline for readability.
    const float size = 8.0f;
    const ImU32 shadow = IM_COL32(0, 0, 0, 160);
    const ImU32 color = IM_COL32(255, 255, 255, 220);
    overlay->AddLine(ImVec2(center.x - size, center.y), ImVec2(center.x + size, center.y), shadow, 4.0f);
    overlay->AddLine(ImVec2(center.x, center.y - size), ImVec2(center.x, center.y + size), shadow, 4.0f);
    overlay->AddLine(ImVec2(center.x - size, center.y), ImVec2(center.x + size, center.y), color, 2.0f);
    overlay->AddLine(ImVec2(center.x, center.y - size), ImVec2(center.x, center.y + size), color, 2.0f);
    // Hint in the top-left corner.
    const char* hint = "TAB: settings   |   WASD: walk   SHIFT: run   SPACE: jump   R: reset   ESC: quit";
    const ImVec2 position(viewport->Pos.x + 12.0f, viewport->Pos.y + 10.0f);
    overlay->AddText(ImVec2(position.x + 1.0f, position.y + 1.0f), shadow, hint);
    overlay->AddText(position, IM_COL32(235, 235, 235, 230), hint);
}
