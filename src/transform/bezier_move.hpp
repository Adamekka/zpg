#pragma once

#include "../core/assert.hpp"
#include "../core/gl.hpp"
#include "ping_pong.hpp"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>

namespace transform {

struct BezierMove final {
    // Scene owned for point movement
    std::shared_ptr<const std::vector<glm::vec3>> points;
    float segments_per_second;

    [[nodiscard]] auto matrix(const float time) const -> glm::mat4 {
        const auto& points{*this->points};
        core::assert_that(points.size() >= 4);
        core::assert_eq((points.size() - 1) % 3, size_t{0});
        const auto segments{(points.size() - 1) / 3};

        const auto [t, forward]{ping_pong(
            time * this->segments_per_second, static_cast<float>(segments)
        )};

        // t can be larger than segments, so we clamp it to the last segment
        const auto segment{std::min(static_cast<size_t>(t), segments - 1)};
        const auto u{t - static_cast<float>(segment)};
        const auto v{1.0f - u};
        const auto* const p{&points[3 * segment]};

        // (1 - u)^3 * p0
        // + 3(1 - u)^2 * u * p1
        // + 3(1 - u) * u^2 * p2
        // + u^3 * p3
        const auto position{
            (v * v * v * p[0]) + (3.0f * v * v * u * p[1])
            + (3.0f * v * u * u * p[2]) + (u * u * u * p[3])
        };
        const auto tangent{
            (3.0f * v * v * (p[1] - p[0])) + (6.0f * v * u * (p[2] - p[1]))
            + (3.0f * u * u * (p[3] - p[2]))
        };

        // |  c 0 s x |
        // |  0 1 0 y |   (x, y, z) = position
        // | -s 0 c z |   c = cos(yaw), s = sin(yaw)
        // |  0 0 0 1 |
        const auto direction{forward ? tangent : -tangent};
        const auto yaw{std::atan2(direction.x, direction.z)};
        return glm::rotate(
            glm::translate(glm::mat4{1.0f}, position), yaw, {0.0f, 1.0f, 0.0f}
        );
    }
};

} // namespace transform
