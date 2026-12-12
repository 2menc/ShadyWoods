#pragma once

// Teaching skybox: OpenGL cubemap loaded from six PNG images.
// Header-only implementation: no .cpp needs to be added to the VS project.
// Requires the single stb_impl.cpp already in the project.

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>
#include "rendering/Shader.h"
#include <array>
#include <iostream>
#include <string>

class Skybox {
public:
    explicit Skybox(const std::string& directory = "textures/skybox")
        : shader_("shaders/skybox.vert", "shaders/skybox.frag") {
        // XYZ coordinates only: a cube centered at the origin.
        static const float vertices[] = {
            -1,-1,-1,  1, 1,-1,  1,-1,-1,  1, 1,-1, -1,-1,-1, -1, 1,-1,
            -1,-1, 1,  1,-1, 1,  1, 1, 1,  1, 1, 1, -1, 1, 1, -1,-1, 1,
            -1, 1, 1, -1, 1,-1, -1,-1,-1, -1,-1,-1, -1,-1, 1, -1, 1, 1,
             1, 1, 1,  1,-1,-1,  1, 1,-1,  1,-1,-1,  1, 1, 1,  1,-1, 1,
            -1,-1,-1,  1,-1,-1,  1,-1, 1,  1,-1, 1, -1,-1, 1, -1,-1,-1,
            -1, 1,-1,  1, 1, 1,  1, 1,-1,  1, 1, 1, -1, 1,-1, -1, 1, 1
        };
        glGenVertexArrays(1, &vao_);
        glGenBuffers(1, &vbo_);
        glBindVertexArray(vao_);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
        glBindVertexArray(0);

        glGenTextures(1, &cubemap_);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap_);
        std::vector<std::string> names = {
    "right.png",  // +X
    "left.png",  // -X
    "top.png",  // +Y
    "bottom.png",  // -Y
    "front.png",  // +Z
    "back.png"   // -Z
        };
        //const std::array<const char*, 6> names = {
        //   "right.png", "left.png", "top.png", "bottom.png", "front.png", "back.png"
        //};
        // Loads the six cubemap faces and sets the filters.
        // Images are read without vertical flip: important for a cubemap.
        stbi_set_flip_vertically_on_load(0);
        for (unsigned i = 0; i < 6; ++i) {
            const std::string path = directory + "/" + names[i];
            int w = 0, h = 0, components = 0;
            unsigned char* pixels = stbi_load(path.c_str(), &w, &h, &components, 3);
            if (pixels && w > 0 && h > 0) {
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0,
                             GL_RGB8, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
            } else {
                // A fallback color avoids an incomplete cubemap.
                const unsigned char fallback[3] = { 75, 122, 180 };
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0,
                             GL_RGB8, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, fallback);
                std::cerr << "Skybox: image not found: " << path << '\n';
            }
            stbi_image_free(pixels);
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    }

    ~Skybox() {
        if (cubemap_) glDeleteTextures(1, &cubemap_);
        if (vbo_) glDeleteBuffers(1, &vbo_);
        if (vao_) glDeleteVertexArrays(1, &vao_);
    }

    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    glm::vec3 tint{ 0.15f, 0.17f, 0.30f };   // TEXTURE BASE COLOR

    void draw(const glm::mat4& view, const glm::mat4& projection) const {
        GLint oldDepthFunc = GL_LESS;
        GLint oldPolygonMode[2] = {GL_FILL, GL_FILL};
        GLint oldActiveTexture = GL_TEXTURE0;
        GLint oldVao = 0;
        GLint oldProgram = 0;
        GLint oldCubemap = 0;
        GLboolean oldDepthMask = GL_TRUE;
        const GLboolean oldCull = glIsEnabled(GL_CULL_FACE);
        const GLboolean oldBlend = glIsEnabled(GL_BLEND);
        glGetIntegerv(GL_DEPTH_FUNC, &oldDepthFunc);
        glGetIntegerv(GL_POLYGON_MODE, oldPolygonMode);
        glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);
        glGetIntegerv(GL_ACTIVE_TEXTURE, &oldActiveTexture);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &oldVao);
        glGetIntegerv(GL_CURRENT_PROGRAM, &oldProgram);

        glDepthMask(GL_FALSE); // The background does not write to the depth buffer.
        glDepthFunc(GL_LEQUAL);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        shader_.use();
        // Translation is removed: the sky stays infinitely far away.
        shader_.setMatrix("uViewRotation", glm::mat4(glm::mat3(view)));
        shader_.setMatrix("uProjection", projection);
        shader_.setInt("uSkybox", 1);
        shader_.setVec3("uTint", tint);
        glActiveTexture(GL_TEXTURE1);
        glGetIntegerv(GL_TEXTURE_BINDING_CUBE_MAP, &oldCubemap);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap_);
        glBindVertexArray(vao_);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(static_cast<GLuint>(oldVao));
        glBindTexture(GL_TEXTURE_CUBE_MAP, static_cast<GLuint>(oldCubemap));
        glActiveTexture(static_cast<GLenum>(oldActiveTexture));
        glUseProgram(static_cast<GLuint>(oldProgram));
        glDepthMask(oldDepthMask);
        glDepthFunc(static_cast<GLenum>(oldDepthFunc));
        glPolygonMode(GL_FRONT, static_cast<GLenum>(oldPolygonMode[0]));
        glPolygonMode(GL_BACK, static_cast<GLenum>(oldPolygonMode[1]));
        if (oldCull) glEnable(GL_CULL_FACE); else glDisable(GL_CULL_FACE);
        if (oldBlend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
    }

private:
    Shader shader_;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint cubemap_ = 0;
};
