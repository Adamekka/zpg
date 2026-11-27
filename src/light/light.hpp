#pragma once

#include "../core/gl.hpp"
#include <cstddef>
#include <cstdint>

namespace light {

struct Light final {
    // Values must match the shaders.
    enum class Type : int32_t {
        Point = 0,
        Directional = 1,
        Spot = 2,
    };

    // Must match MAX_LIGHTS in the shaders.
    static constexpr auto MAX_COUNT{size_t{16}};

    Type type;
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec3 color;
    glm::vec3 attenuation;
    float inner_cutoff;
    float outer_cutoff;
    bool smooth_edge;

    [[nodiscard]] static auto
    point(glm::vec3 position, glm::vec3 color, glm::vec3 attenuation) -> Light;

    [[nodiscard]] static auto directional(glm::vec3 direction, glm::vec3 color)
        -> Light;

    // Angles are cone half-angles in radians.
    [[nodiscard]] static auto spot(
        glm::vec3 position,
        glm::vec3 direction,
        glm::vec3 color,
        glm::vec3 attenuation,
        float inner_angle,
        float outer_angle,
        bool smooth_edge
    ) -> Light;
};

} // namespace light
