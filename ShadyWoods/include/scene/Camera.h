#pragma once
#include <glm/glm.hpp>
class Camera {
public:
    glm::vec3 position{0,4,18};
    glm::vec3 target{0,0,0};
    glm::vec3 up{0,1,0};
    float fovDegrees=45.0f;
    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;
    void orbit(float horizontal,float vertical);
    void zoom(float amount);
    void moveLocal(float forward, float right, float vertical);
    // Free Look: view rotation and movement on the XZ plane.
    // They do not change the pre-existing functions.
    void rotateFreeLook(float deltaX, float deltaY, float sensitivity);
    void moveFreeLook(float forward, float right, float vertical);

    // ---------------------------------------------------------------
    // First-person camera
    // ---------------------------------------------------------------
    // Orientation is stored as two angles (degrees):
    //   yaw   = rotation around the world Y axis (look left/right)
    //   pitch = rotation up/down, clamped to avoid flipping the view
    // 'target' is always kept equal to position + front(), so view()
    // and the rest of the code (picking, viewports) keep working.
    float yaw = -90.0f;
    float pitch = 0.0f;
    float eyeHeight = 1.7f;   // fixed observer height on a flat floor

    // Places the camera at 'eye' with the given orientation.
    void setFirstPerson(const glm::vec3& eye, float yawDegrees, float pitchDegrees);
    // Mouse look: deltas in pixels, sensitivity in degrees per pixel.
    void rotateFirstPerson(float deltaX, float deltaY, float sensitivity);
    // Walking on the XZ plane: distances in world units along the
    // horizontal view direction and its right vector.
    void moveFirstPerson(float forward, float right);
    // Unit view direction computed from yaw and pitch.
    glm::vec3 front() const;

private:
    void updateTargetFromAngles();
};
