#pragma once
#include "mesh/Geometry.h"
#include "scene/Material.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>

// Transform as in the previous project: persistent TRS parameters.
// The matrix is derived from position, rotation (degrees) and scale.
// The GUI never needs to decompose matrices.
struct Transform {
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f}; // degrees around the X, Y, Z axes
    glm::vec3 scale{1.0f};
    // Pivot expressed in the local frame of this transform.
    glm::vec3 pivot{0.0f};
    glm::mat4 modelMatrix{1.0f};

    void updateModelMatrix() {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position);
        m = glm::translate(m, pivot);
        m = glm::rotate(m, glm::radians(rotation.z), glm::vec3(0,0,1));
        m = glm::rotate(m, glm::radians(rotation.y), glm::vec3(0,1,0));
        m = glm::rotate(m, glm::radians(rotation.x), glm::vec3(1,0,0));
        m = glm::scale(m, scale);
        modelMatrix = glm::translate(m, -pivot);
    }

    void setTRS(const glm::vec3& p,
                const glm::vec3& r = glm::vec3(0.0f),
                const glm::vec3& s = glm::vec3(1.0f)) {
        position = p;
        rotation = r;
        scale = s;
        updateModelMatrix();
    }
};

struct Instance : Transform {
    std::size_t geometryIndex = 0;
    std::string name;
    std::string materialName;
    glm::vec3 color{1.0f};
    bool useUniformColor = false;
    Material material;
    Material importedMaterial;
    bool hasImportedMaterial = false;
    Material originalProceduralMaterial;
    glm::vec3 originalProceduralColor{1.0f};
    bool originalProceduralUseUniformColor = false;
    bool hasOriginalProceduralMaterial = false;
    bool visible = true;
    bool selectable = true;
    // Assimp node transform; identity for procedural primitives.
    glm::mat4 sourceTransform{1.0f};
};

// A single grouping level: an Object contains one or more Instances.
struct Object : Transform {
    std::string name;
    bool visible = true;
    bool selectable = true;
    // If true, the Object is drawn but does not affect the F5 auto-fit zoom.
    bool excludeFromAutoFit = false;
    glm::mat4 normalizationMatrix{1.0f};
    // Shows the anchor exactly on the pivot (for compound objects).
    bool anchorAtPivot = false;
    std::vector<Instance> instances;
};

class Scene {
public:
    std::size_t addGeometry(const MeshData& data);
    // Replaces the GPU mesh at 'index' keeping the same index, so every
    // Instance that uses it shows the new shape (e.g. terrain regeneration).
    void replaceGeometry(std::size_t index, const MeshData& data);
    std::size_t addObject(const std::string& name,
                          const glm::mat4& normalization = glm::mat4(1.0f));
    // Standalone primitive: automatically creates an Object with one Instance.
    std::size_t addInstance(std::size_t geometryIndex, const std::string& name);
    // Part of a compound Object; the index is local to the Object.
    std::size_t addPart(std::size_t objectIndex, std::size_t geometryIndex,
                        const std::string& name,
                        const glm::mat4& sourceTransform = glm::mat4(1.0f));
    Object& object(std::size_t index) { return objects_.at(index); }
    const Object& object(std::size_t index) const { return objects_.at(index); }
    const std::vector<Object>& objects() const { return objects_; }
    std::size_t objectCount() const { return objects_.size(); }
    // Global instance indices: compatibility with existing utilities and builders.
    std::size_t instanceCount() const;
    Instance& instance(std::size_t flatIndex);
    const Instance& instance(std::size_t flatIndex) const;
    // Returns the Object that owns the instance with the given global index.
    std::size_t ownerOf(std::size_t flatIndex) const;
    const Geometry& geometry(std::size_t index) const { return *geometries_.at(index); }
    glm::mat4 worldMatrix(std::size_t objectIndex, const Instance& part) const;
    glm::mat4 worldMatrix(const Instance& part) const;
    // Duplicates an Object, reusing its Geometries.
    std::size_t duplicateObject(std::size_t sourceObjectId);
    bool isVisible(const Instance& part) const;
    bool objectAnchorWorld(std::size_t objectIndex, glm::vec3& center) const;
    // Sets the pivot to the center of the bounding box in LOCAL coordinates.
    bool centerObjectPivot(std::size_t objectIndex);
    void removeObject(std::size_t objectIndex);
    void removeInstance(std::size_t flatIndex);
private:
    std::vector<std::unique_ptr<Geometry>> geometries_;
    std::vector<Object> objects_;
};
