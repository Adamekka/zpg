#pragma once

#include "../core/gl.hpp"
#include "ping_pong.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace transform {

struct LineMove final {
    static constexpr auto SECONDS_PER_PASS{3.0f};

    glm::vec3 start;
    glm::vec3 end;
    float start_time;

    [[nodiscard]] auto matrix(const float time) const -> glm::mat4 {
        const auto passes{(time - this->start_time) / SECONDS_PER_PASS};
        const auto t{ping_pong(passes, 1.0f).t};
        const auto position{this->start + (t * (this->end - this->start))};
        return glm::translate(glm::mat4{1.0f}, position);
    }
};

} // namespace transform
