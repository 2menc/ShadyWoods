#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include "mesh/ShapeGenerator.h"
#include "scene/Scene.h"
#include "rendering/Shader.h"
#include "scene/Camera.h"
#include "rendering/Renderer.h"
#include "ui/GuiLayer.h"
#include "rendering/TextureLibrary.h"
#include "input/Picker.h"
#include "ui/ViewportManager.h"
#include "world/EnvironmentBuilder.h"
#include <imgui.h>
#include "mesh/ObjLoader.h"
#include "mesh/GeometryLibrary.h"
#include "input/InputController.h"
#include "world/World.h"
#include "input/PlayerController.h"
#include "rendering/LightingSystem.h"

void setMaterial(    Scene& scene, std::size_t index, const glm::vec3& diffuse, float shine)
{
    // Fetch the instance from the scene.
    Instance& obj = scene.instance(index);

    // Diffuse color of the material.
    obj.material.diffuseColor = diffuse;

    // Color of the specular reflection.
    obj.material.specularColor = glm::vec3(0.65f);

    // Exponent of the specular reflection.
    obj.material.shininess = shine;

    // Enable lighting.
    obj.material.lighting = true;

    // Shading mode: 2 = Phong.
    obj.material.shadingMode = 2;
}

int main() {
    // 1. Window and OpenGL context initialization.
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1100,750,"EDITOR 3D",nullptr,nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    // The try block also acts as a scope: OpenGL resources are destroyed
    // before the GLFW context. Any uncaught error is reported instead of abort().
    try {
        Shader shader("shaders/objects.vert", "shaders/objects.frag");
        Renderer renderer(shader);

        // Ray picking: sphere of radius 0.20 centered on the anchor of each instance.
        Picker picker(0.20f);

        Scene scene;
        TextureLibrary textures;
        Camera camera;

        // 2. GEOMETRIES: shapes are defined in their local reference frame.
        GeometryLibrary geometries = GeometryLibrary::createDefault(scene);
       
        // Space for the neighborhood, the row of trees and the vehicle area.
        float roadWidth = 300.0f;
        float roadLength = 300.0f;
        int buildingsPerRow = 5;
        int buildingsPerColumn = 5;
        float buildingSpacing = 12.0f;

        EnvironmentBuilder::createScene(scene, geometries.cube, geometries.plane, geometries.sphere,
            geometries.cylinder, textures, roadWidth, roadLength, buildingsPerRow, buildingsPerColumn, buildingSpacing);

        World world;
        world.build(scene, geometries);

        // LIGHTS
        LightingSystem lighting;
        lighting.ambientIntensity = 0.04f;   // almost black where no light reaches

        Light moon;
        moon.name = "Moon";
        moon.type = LightType::Directional;
        moon.direction = world.moon().direction;   // same direction as the visible disc
        moon.color = glm::vec3(0.55f, 0.65f, 0.90f);    
        moon.intensity = 0.2f;
        const std::size_t moonLight = lighting.addLight(moon);

        Light lantern;
        lantern.name = "Lantern";
        lantern.type = LightType::Point;
        lantern.color = glm::vec3(1.0f, 0.75f, 0.45f);   
        lantern.intensity = 1.5f;
        lantern.constant = 1.0f;
        lantern.linear = 0.22f;
        lantern.quadratic = 0.20f;
        lantern.followsCamera = true;
        lighting.addLight(lantern);

        // 4. CAMERA AND LIGHTING.
        // First-person start: eyes at 1.7 units, looking towards -Z
        // (yaw = -90 degrees), level with the horizon (pitch = 0).
        camera.setFirstPerson(glm::vec3(0.0f, 1.7f, 45.0f), -90.0f, 0.0f);
        camera.fovDegrees = 90.0f;

        GuiLayer gui(window, scene, geometries, textures);
        
        // The InputController class handles the user's interaction: first-person
        // camera (mouse look + WASD) in play mode, GUI and object picking in menu mode (TAB).

        InputController input;  
        PlayerController playerController;

        // The ViewportManager class manages the four viewports of the project: perspective view, front view, side view, top view.
        ViewportManager viewportManager;
        
        int frameCount = 0;
        double fpsTimer = glfwGetTime();

        double lastTime = fpsTimer;

        srand(time(NULL));  // for props 

        // 5. RENDER LOOP.
        bool wasFreeCamera = false;   // fly mode state in the previous frame
        while (!glfwWindowShouldClose(window)) {
            double time = glfwGetTime();

            // FPS counter in the window title, refreshed once per second.
            frameCount++;
            const double elapsed = time - fpsTimer;
            if (elapsed >= 1.0) {
                const double fps = frameCount / elapsed;
                const std::string title = "ShadyWoods | " + std::to_string(static_cast<int>(fps)) + " FPS";
                glfwSetWindowTitle(window, title.c_str());
                frameCount = 0;
                fpsTimer = time;
            }

            float dt = std::min(float(time-lastTime),0.05f);
            lastTime = time;
            glfwPollEvents();
            
            int width, height;
            glfwGetFramebufferSize(window, &width, &height);
            if (width < 2 || height < 2) continue;

            gui.beginFrame();

            // Input first: it may toggle play/menu mode (TAB) for this frame.
            input.update(window, camera, scene, gui, picker,
                         viewportManager, dt);

            // Fly mode just turned off: the player starts from where the camera is.
            if (wasFreeCamera && !input.freeCamera) {
                const float eyeHeight = world.player().settings.eyeHeight;
                world.teleportPlayer(camera.position - glm::vec3(0.0f, eyeHeight, 0.0f));
            }

            wasFreeCamera = input.freeCamera;
            // player and walking
            Player& player = world.player();
            if (!input.menuMode() && !input.freeCamera)
                playerController.update(window, camera, player, -world.physics().gravity.y, dt);
            else
                player.setMoveVelocity(glm::vec2(0.0f));

            ///
            world.update(dt);   // physics: gravity, ground
            ///

            // The camera stays in the player's eyes, except in fly mode.
            if (!input.freeCamera) PlayerController::syncCamera(camera, player);
            // Menu mode: settings panel. Play mode: crosshair and hint only.
            if (input.menuMode()) gui.draw(renderer, input, world.moon(), world.player().position());
            else                  gui.drawPlayHud();

            // The moon disc follows the camera and its light follows the disc
            // (the GUI may have changed the moon direction this frame).
            world.moon().followCamera(scene, camera.position);
            lighting.light(moonLight).direction = world.moon().direction;

            lighting.updateFollowers(camera);
            lighting.upload(shader);

            // The clickable radius follows the visible diameter of the anchor.
            picker.setAnchorPickRadiusPixels(renderer.anchorSizePixels() * 0.5f + 2.0f);

            // Enable the skybox
            renderer.setSkyboxEnabled(gui.showCubemap());

            glViewport(0, 0, width, height);
            glClearColor(gui.background().r, gui.background().g,
                         gui.background().b, gui.background().a);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // updateSelectionAndHover() handles the mouse interaction with the scene objects, taking care of two separate operations:
            // 1. Click: find and select an object.
            // 2. Hover: find the object under the cursor, without selecting it.
            
            const int hoveredIndex = input.updateSelectionAndHover(
                window, scene, camera, gui, picker, viewportManager);
         
            // The manager handles viewports, cameras, projections and overlays.
            viewportManager.draw(
                scene, renderer, camera, width, height,
                gui.wireframe(),
                gui.showAnchor() && input.menuMode(), // anchors are editor helpers: hidden while playing
                gui.selected(), // gui.selected() returns the index of the selected object, or -1 if no object is selected.
                hoveredIndex, // index of the Object under the cursor
                gui.selectedPart()  // local index of the selected Instance in the Object
            ); 
            input.drawHoveredLabel(scene, hoveredIndex); // shows the name of the object under the mouse cursor, without having to click it.
            gui.render();
            glfwSwapBuffers(window);
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
