#pragma once
#include "utils/glm_utils.h"

namespace transform3D {
    // Returns a 4x4 matrix for 3D translation
    inline glm::mat4 Translate(float translateX, float translateY, float translateZ)
    {
        return glm::mat4(
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            translateX, translateY, translateZ, 1
        );
    }

    // Returns a 4x4 matrix for 3D scaling
    inline glm::mat4 Scale(float scaleX, float scaleY, float scaleZ)
    {
        return glm::mat4(
            scaleX, 0, 0, 0,
            0, scaleY, 0, 0,
            0, 0, scaleZ, 0,
            0, 0, 0, 1
        );
    }

    // Returns a 4x4 matrix for rotation around the X axis
    inline glm::mat4 RotateOX(float radians)
    {
        float c = cos(radians);
        float s = sin(radians);
        return glm::mat4(
            1, 0, 0, 0,
            0, c, -s, 0,
            0, s, c, 0,
            0, 0, 0, 1
        );
    }

    // Returns a 4x4 matrix for rotation around the Y axis
    inline glm::mat4 RotateOY(float radians)
    {
        float c = cos(radians);
        float s = sin(radians);
        return glm::mat4(
            c, 0, s, 0,
            0, 1, 0, 0,
            -s, 0, c, 0,
            0, 0, 0, 1
        );
    }

    // Returns a 4x4 matrix for rotation around the Z axis
    inline glm::mat4 RotateOZ(float radians)
    {
        float c = cos(radians);
        float s = sin(radians);
        return glm::mat4(
            c, -s, 0, 0,
            s, c, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        );
    }
}