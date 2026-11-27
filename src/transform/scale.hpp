#pragma once

#include "../core/gl.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace transform {

// | x 0 0 0 |
// | 0 y 0 0 |
// | 0 0 z 0 |
// | 0 0 0 1 |
struct Scale final {
    glm::vec3 factors;

    [[nodiscard]] auto matrix([[maybe_unused]] const float time) const
        -> glm::mat4 {
        return glm::scale(glm::mat4{1.0f}, this->factors);
    }
};

} // namespace transform
