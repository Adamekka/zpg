#pragma once

#include "../core/gl.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace transform {

// | 1 0 0 x |
// | 0 1 0 y |
// | 0 0 1 z |
// | 0 0 0 1 |
struct Translate final {
    glm::vec3 offset;

    [[nodiscard]] auto matrix([[maybe_unused]] const float time) const
        -> glm::mat4 {
        return glm::translate(glm::mat4{1.0f}, this->offset);
    }
};

} // namespace transform
