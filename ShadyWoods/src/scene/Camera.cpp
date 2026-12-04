#include "scene/Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
glm::mat4 Camera::view() const {
    return glm::lookAt(position,target,up);}
glm::mat4 Camera::projection(float aspect) const {
    return glm::perspective(glm::radians(fovDegrees),aspect,0.1f,600.0f);}
void Camera::orbit(float horizontal,float vertical) {
    glm::vec3 offset=position-target;
    float radius=glm::length(offset);
    float theta=std::atan2(offset.z,offset.x)+horizontal;
    float phi=std::asin(offset.y/radius)+vertical;
    phi=std::clamp(phi,-1.45f,1.45f);
    position=target+radius*glm::vec3(std::cos(phi)*std::cos(theta),std::sin(phi),std::cos(phi)*std::sin(theta));
}
void Camera::zoom(float amount) {
    glm::vec3 offset=position-target;
    float distance=std::clamp(glm::length(offset)+amount,3.0f,80.0f);
    position=target+glm::normalize(offset)*distance;
}
void Camera::moveLocal(float forward, float right, float vertical) {
    glm::vec3 front=glm::normalize(target-position);
    glm::vec3 side=glm::normalize(glm::cross(front,up));
    glm::vec3 movement=front*forward+side*right+up*vertical;
    position+=movement;
    target+=movement;
}

// Free Look: yaw and pitch derived from the current orientation.
// The distance between position and target is preserved, avoiding jumps when
// switching from orbit navigation to Free Look and vice versa.
void Camera::rotateFreeLook(float deltaX, float deltaY, float sensitivity) {
    glm::vec3 direction = target - position;
    float distance = glm::length(direction);
    if (distance < 1e-5f) { direction = glm::vec3(0, 0, -1); distance = 1.0f; }
    direction /= distance;
    float yaw = std::atan2(direction.z, direction.x);
    float pitch = std::asin(std::clamp(direction.y, -1.0f, 1.0f));
    yaw += deltaX * sensitivity;
    pitch = std::clamp(pitch - deltaY * sensitivity, -1.45f, 1.45f);
    const glm::vec3 front(std::cos(pitch) * std::cos(yaw),
                          std::sin(pitch),
                          std::cos(pitch) * std::sin(yaw));
    target = position + distance * glm::normalize(front);
}

// Locomotion stays parallel to the ground; only Q/E changes height.
void Camera::moveFreeLook(float forward, float right, float vertical) {
    glm::vec3 direction = target - position;
    float horizontalLength = glm::length(glm::vec2(direction.x, direction.z));
    glm::vec3 flatFront = horizontalLength > 1e-5f
        ? glm::vec3(direction.x / horizontalLength, 0.0f,
                    direction.z / horizontalLength)
        : glm::vec3(0, 0, -1);
    glm::vec3 side = glm::normalize(glm::cross(flatFront, glm::vec3(0,1,0)));
    glm::vec3 movement = flatFront * forward + side * right
                       + glm::vec3(0,1,0) * vertical;
    position += movement;
    target += movement;
}

// -----------------------------------------------------------------------------
// First-person camera
// -----------------------------------------------------------------------------

// Spherical to Cartesian conversion:
//   front = (cos(pitch)*cos(yaw), sin(pitch), cos(pitch)*sin(yaw))
// Example: yaw = -90, pitch = 0  ->  front = (0, 0, -1), looking towards -Z.
glm::vec3 Camera::front() const {
    const float yawRad = glm::radians(yaw);
    const float pitchRad = glm::radians(pitch);
    return glm::normalize(glm::vec3(std::cos(pitchRad) * std::cos(yawRad),
                                    std::sin(pitchRad),
                                    std::cos(pitchRad) * std::sin(yawRad)));
}

void Camera::updateTargetFromAngles() {
    up = glm::vec3(0.0f, 1.0f, 0.0f);
    target = position + front();
}

void Camera::setFirstPerson(const glm::vec3& eye, float yawDegrees, float pitchDegrees) {
    position = eye;
    eyeHeight = eye.y;
    yaw = yawDegrees;
    pitch = std::clamp(pitchDegrees, -89.0f, 89.0f);
    updateTargetFromAngles();
}

void Camera::rotateFirstPerson(float deltaX, float deltaY, float sensitivity) {
    // Moving the mouse right increases yaw; moving it up (negative screen
    // delta, since screen Y grows downwards) increases pitch.
    yaw += deltaX * sensitivity;
    pitch -= deltaY * sensitivity;
    // At +-90 degrees front would be parallel to 'up' and lookAt() would
    // become undefined: the clamp keeps the view stable.
    pitch = std::clamp(pitch, -89.0f, 89.0f);
    // Keep yaw in a small range to avoid losing float precision over time.
    if (yaw > 180.0f) yaw -= 360.0f;
    if (yaw < -180.0f) yaw += 360.0f;
    updateTargetFromAngles();
}

void Camera::moveFirstPerson(float forward, float right) {
    // Horizontal direction only: looking up or down must not make the
    // observer fly or sink into the floor.
    const float yawRad = glm::radians(yaw);
    const glm::vec3 flatFront(std::cos(yawRad), 0.0f, std::sin(yawRad));
    const glm::vec3 flatRight = glm::normalize(glm::cross(flatFront, glm::vec3(0, 1, 0)));
    position += flatFront * forward + flatRight * right;
    position.y = eyeHeight;   // fixed eye height (flat floor)
    updateTargetFromAngles();
}
