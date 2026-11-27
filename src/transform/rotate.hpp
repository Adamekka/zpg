#pragma once

#include "../core/gl.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace transform {

// Rotates around X, then Y, then Z, by angles in radians:
// Rz * Ry * Rx, where c = cos(angle) and s = sin(angle).
//
//      | 1 0  0 0 |        |  c 0 s 0 |        | c -s 0 0 |
// Rx = | 0 c -s 0 |   Ry = |  0 1 0 0 |   Rz = | s  c 0 0 |
//      | 0 s  c 0 |        | -s 0 c 0 |        | 0  0 1 0 |
//      | 0 0  0 1 |        |  0 0 0 1 |        | 0  0 0 1 |
struct Rotate final {
    glm::vec3 angles;

    [[nodiscard]] auto matrix([[maybe_unused]] const float time) const
        -> glm::mat4 {
        auto result{glm::mat4{1.0f}};
        result = glm::rotate(result, this->angles.z, {0.0f, 0.0f, 1.0f});
        result = glm::rotate(result, this->angles.y, {0.0f, 1.0f, 0.0f});
        return glm::rotate(result, this->angles.x, {1.0f, 0.0f, 0.0f});
    }
};

} // namespace transform
