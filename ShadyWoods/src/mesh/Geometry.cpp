#include "mesh/Geometry.h"
#include <vector>

// ============================================================================
// GEOMETRY - 1 VAO + 4 SEPARATE VBOs + 1 EBO
//
// MeshData keeps the Vertex array used by ShapeGenerator and ObjLoader.
// Before uploading to the GPU, the four attributes are split into separate arrays:
//
//   VBO position -> [vec3, vec3, ...] -> layout(location = 0)
//   VBO color    -> [vec4, vec4, ...] -> layout(location = 1)
//   VBO normal   -> [vec3, vec3, ...] -> layout(location = 2)
//   VBO UV       -> [vec2, vec2, ...] -> layout(location = 3)
//   EBO indices  -> [unsigned int, ...]
//
// The VAO stores the bindings to the four VBOs and to the EBO.
// ============================================================================
Geometry::Geometry(const MeshData& data) {
    indexCount_ = static_cast<GLsizei>(data.indices.size());

    // 1. LOCAL DATA FOR PICKING AND SCENE GRAPH
    // The first EBO index identifies the vertex used by drawAnchor().
    if (!data.indices.empty() && data.indices.front() < data.vertices.size()) {
        localAnchor_ = data.vertices[data.indices.front()].position;
        hasAnchor_ = true;
    }

    if (!data.vertices.empty()) {
        boundsMin_ = boundsMax_ = data.vertices.front().position;
        for (const Vertex& vertex : data.vertices) {
            boundsMin_ = glm::min(boundsMin_, vertex.position);
            boundsMax_ = glm::max(boundsMax_, vertex.position);
        }
    }

    // 2. ATTRIBUTE SPLITTING (CPU).
  
    std::vector<glm::vec3> positions;
    std::vector<glm::vec4> colors;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> texCoords;

    positions.reserve(data.vertices.size());
    colors.reserve(data.vertices.size());
    normals.reserve(data.vertices.size());
    texCoords.reserve(data.vertices.size());

    for (const Vertex& vertex : data.vertices) {
        positions.push_back(vertex.position);
        colors.push_back(vertex.color);
        normals.push_back(vertex.normal);
        texCoords.push_back(vertex.texCoord);
    }

    // 3. VAO: collects the attribute and EBO configuration.
    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    // 4. POSITION VBO -> location 0: aPosition (vec3).
    glGenBuffers(1, &vboPosition_);
    glBindBuffer(GL_ARRAY_BUFFER, vboPosition_);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3),
                 positions.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
                          sizeof(glm::vec3), nullptr);
    glEnableVertexAttribArray(0);

    // 5. COLOR VBO -> location 1: aColor (vec4).
    glGenBuffers(1, &vboColor_);
    glBindBuffer(GL_ARRAY_BUFFER, vboColor_);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(glm::vec4),
                 colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE,
                          sizeof(glm::vec4), nullptr);
    glEnableVertexAttribArray(1);

    // 6. NORMAL VBO -> location 2: aNormal (vec3).
    glGenBuffers(1, &vboNormal_);
    glBindBuffer(GL_ARRAY_BUFFER, vboNormal_);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3),
                 normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE,
                          sizeof(glm::vec3), nullptr);
    glEnableVertexAttribArray(2);

    // 7. UV COORDINATE VBO -> location 3: aTexCoord (vec2).
    glGenBuffers(1, &vboTexCoord_);
    glBindBuffer(GL_ARRAY_BUFFER, vboTexCoord_);
    glBufferData(GL_ARRAY_BUFFER, texCoords.size() * sizeof(glm::vec2),
                 texCoords.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE,
                          sizeof(glm::vec2), nullptr);
    glEnableVertexAttribArray(3);

    // 8. EBO: triangle indices, bound to the active VAO.
    glGenBuffers(1, &ebo_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 data.indices.size() * sizeof(unsigned int),
                 data.indices.data(), GL_STATIC_DRAW);

    // The VAO has stored all the bindings.
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Geometry::~Geometry() {
    // The four VBOs are independent and must all be released.
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vboTexCoord_);
    glDeleteBuffers(1, &vboNormal_);
    glDeleteBuffers(1, &vboColor_);
    glDeleteBuffers(1, &vboPosition_);
    glDeleteVertexArrays(1, &vao_);
}

void Geometry::draw() const {
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Geometry::drawAnchor(float pointSize) const {
    
    if (indexCount_ == 0) return;
    glBindVertexArray(vao_);
    glPointSize(pointSize);
    glDrawElements(GL_POINTS, 1, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}
