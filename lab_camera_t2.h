#pragma once

#include "utils/glm_utils.h"
#include "utils/math_utils.h"

namespace implemented {
    class Camera2 {
    public:
        Camera2() {
            position = glm::vec3(0, 2, 5);
            forward = glm::vec3(0, 0, -1);
            up = glm::vec3(0, 1, 0);
            right = glm::vec3(1, 0, 0);
            distanceToTarget = 2;
        }

        Camera2(const glm::vec3& position, const glm::vec3& center, const glm::vec3& up) {
            Set(position, center, up);
        }

        ~Camera2() {}

        // Update camera position and orientation
        void Set(const glm::vec3& position, const glm::vec3& center, const glm::vec3& up) {
            this->position = position;
            forward = glm::normalize(center - position);
            right = glm::normalize(glm::cross(forward, up));
            this->up = glm::normalize(glm::cross(right, forward));
        }

        void MoveForward(float distance) {
            // Translate along the forward direction while keeping the height
            glm::vec3 dir = glm::normalize(glm::vec3(forward.x, 0, forward.z));
            position += dir * distance;
        }

        void TranslateForward(float distance) {
            // Translate directly in the direction of forward vector
            position += glm::normalize(forward) * distance;
        }

        void TranslateUpward(float distance) {
            // Translate along the up vector
            position += glm::normalize(up) * distance;
        }

        void TranslateRight(float distance) {
            // Translate along the right vector projected on the ground
            glm::vec3 dir = glm::normalize(glm::vec3(right.x, 0, right.z));
            position += dir * distance;
        }

        void RotateFirstPerson_OX(float angle) {
            // Rotate forward and up vectors around the right (OX rotation)
            forward = glm::normalize(glm::rotate(glm::mat4(1.0f), angle, right) * glm::vec4(forward, 0.0f));
            up = glm::normalize(glm::cross(right, forward));
        }

        void RotateFirstPerson_OY(float angle) {
            // Rotate forward, right, and up around the OY axis
            forward = glm::normalize(glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0, 1, 0)) * glm::vec4(forward, 0.0f));
            right = glm::normalize(glm::cross(forward, up));
            up = glm::normalize(glm::cross(right, forward));
        }

        void RotateFirstPerson_OZ(float angle) {
            // Rotate right and up vectors around forward (OZ rotation)
            right = glm::normalize(glm::rotate(glm::mat4(1.0f), angle, forward) * glm::vec4(right, 0.0f));
            up = glm::normalize(glm::cross(right, forward));
        }

        void RotateThirdPerson_OX(float angle) {
            // Translate to the target, rotate, then return to original distance
            TranslateForward(distanceToTarget);
            RotateFirstPerson_OX(angle);
            TranslateForward(-distanceToTarget);

        }

        void RotateThirdPerson_OY(float angle) {
            // Translate to the target, rotate, then return to original distance
            TranslateForward(distanceToTarget);
            RotateFirstPerson_OY(angle);
            TranslateForward(-distanceToTarget);
        }

        void RotateThirdPerson_OZ(float angle) {
            // Translate to the target, rotate, then return to original distance
            TranslateForward(distanceToTarget);
            RotateFirstPerson_OZ(angle);
            TranslateForward(-distanceToTarget);
        }

        glm::mat4 GetViewMatrix() {
            // Returns the view matrix for the camera
            return glm::lookAt(position, position + forward, up);
        }

        glm::vec3 GetTargetPosition() {
            // Calculate the target position based on forward vector and distance
            return position + forward * distanceToTarget;
        }

        void FollowTarget(const glm::vec3& targetPos) {
            forward = glm::normalize(targetPos - position);
            right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
            up = glm::normalize(glm::cross(right, forward));
        }

    public:
        float distanceToTarget;
        glm::vec3 position;
        glm::vec3 forward;
        glm::vec3 right;
        glm::vec3 up;
    };
}   // namespace implemented
