#include "light.hpp"
#include "../core/assert.hpp"
#include <cmath>

namespace light {

auto Light::point(
    const glm::vec3 position, const glm::vec3 color, const glm::vec3 attenuation
) -> Light {
    return Light{
        .type = Type::Point,
        .position = position,
        // Point lights shine in every direction and ignore this. It is not
        // zero only because LightBuffer::upload() normalizes it.
        .direction = {0.0f, -1.0f, 0.0f},
        .color = color,
        .attenuation = attenuation,
        .inner_cutoff = -1.0f,
        .outer_cutoff = -1.0f,
        .smooth_edge = false
    };
}

auto Light::directional(const glm::vec3 direction, const glm::vec3 color)
    -> Light {
    return Light{
        .type = Type::Directional,
        // A directional light is infinitely far away and has no position.
        .position = {0.0f, 0.0f, 0.0f},
        .direction = direction,
        .color = color,
        // It also does not fade with distance.
        .attenuation = {1.0f, 0.0f, 0.0f},
        .inner_cutoff = -1.0f,
        .outer_cutoff = -1.0f,
        .smooth_edge = false
    };
}

auto Light::spot(
    const glm::vec3 position,
    const glm::vec3 direction,
    const glm::vec3 color,
    const glm::vec3 attenuation,
    const float inner_angle,
    const float outer_angle,
    const bool smooth_edge
) -> Light {
    core::assert_that(0.0f <= inner_angle && inner_angle < outer_angle);
    return Light{
        .type = Type::Spot,
        .position = position,
        .direction = direction,
        .color = color,
        .attenuation = attenuation,
        .inner_cutoff = std::cos(inner_angle),
        .outer_cutoff = std::cos(outer_angle),
        .smooth_edge = smooth_edge
    };
}

} // namespace light
