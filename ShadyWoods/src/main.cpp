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
#include "input/InputController.h"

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
        std::size_t cubeGeometry = scene.addGeometry(ShapeGenerator::cube());
        std::size_t planeGeometry = scene.addGeometry(ShapeGenerator::plane());
        std::size_t pyramidGeometry = scene.addGeometry(ShapeGenerator::pyramid());
        std::size_t sphereGeometry = scene.addGeometry(ShapeGenerator::sphere());
        std::size_t torusGeometry = scene.addGeometry(ShapeGenerator::torus());
        std::size_t cylinderGeometry = scene.addGeometry(ShapeGenerator::cylinder());
        std::size_t coneGeometry = scene.addGeometry(ShapeGenerator::cone());

        std::array<std::size_t,7> geometryIds = {
            cubeGeometry,planeGeometry,pyramidGeometry,sphereGeometry,torusGeometry,
            cylinderGeometry,coneGeometry
        };

       
        // Space for the neighborhood, the row of trees and the vehicle area.
        float roadWidth = 300.0f;
        float roadLength = 300.0f;
        int buildingsPerRow = 5;
        int buildingsPerColumn = 5;
        float buildingSpacing = 12.0f;

        EnvironmentBuilder::createScene(scene, cubeGeometry, sphereGeometry, cylinderGeometry, textures,roadWidth,roadLength,buildingsPerRow,buildingsPerColumn,buildingSpacing);

        // 4. CAMERA AND LIGHTING.
        // Framing from outside: vehicles in the foreground and buildings in the background.
        //camera.position = glm::vec3(42.0f, 32.0f, 58.0f);
        //camera.target = glm::vec3(0.0f, 4.0f, 0.0f);
        //camera.fovDegrees = 60.0f;
        
        camera.position = glm::vec3(0.0f, 35.0f, 80.0f);
        camera.target = glm::vec3(0.0f, 4.0f, -8.0f);
        camera.fovDegrees = 55.0f;


        renderer.setLightPosition(glm::vec3(0.0f, 30.0f, 30.0f));
        
        GuiLayer gui(window,scene,geometryIds,textures);
        
        // The InputController class handles the user's interaction with the scene: keyboard and mouse input, camera navigation,
        // object selection through picking, object dragging, detection of the object under the cursor (hover)

        InputController input;  

        // The ViewportManager class manages the four viewports of the project: perspective view, front view, side view, top view.
        ViewportManager viewportManager;
        
        double lastTime = glfwGetTime();

        // 5. RENDER LOOP.
        while (!glfwWindowShouldClose(window)) {
            double time = glfwGetTime();
            float dt = std::min(float(time-lastTime),0.05f);
            lastTime = time;
            glfwPollEvents();
            
            int width, height;
            glfwGetFramebufferSize(window, &width, &height);
            if (width < 2 || height < 2) continue;

            gui.beginFrame();
            gui.draw(renderer, input.moveMode(), input.moving());

            // The clickable radius follows the visible diameter of the anchor.
            picker.setAnchorPickRadiusPixels(renderer.anchorSizePixels() * 0.5f + 2.0f);

            // Enable the skybox
            renderer.setSkyboxEnabled(gui.showCubemap());

            input.update(window, camera, scene, gui, picker,
                         viewportManager, dt);

            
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
                gui.showAnchor(),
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
