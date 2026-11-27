#pragma once

#include "../core/gl.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace transform {

// Dynamic: keeps rotating around the Y axis. The angle grows with time.
//
// |  c 0 s 0 |
// |  0 1 0 0 |   c = cos(radians_per_second * time)
// | -s 0 c 0 |   s = sin(radians_per_second * time)
// |  0 0 0 1 |
struct Spin final {
    float radians_per_second;

    [[nodiscard]] auto matrix(const float time) const -> glm::mat4 {
        return glm::rotate(
            glm::mat4{1.0f}, this->radians_per_second * time, {0.0f, 1.0f, 0.0f}
        );
    }
};

} // namespace transform
