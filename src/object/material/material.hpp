#pragma once

#include "texture/texture.hpp"
#include <memory>

namespace object::material {

struct Material final {
    glm::vec3 color;
    float shininess;
    float specular_strength;
    std::shared_ptr<const texture::Texture> texture;
};

// A material with a plain color and no texture.
[[nodiscard]] inline auto colored(
    const glm::vec3 color, const float shininess, const float specular_strength
) -> Material {
    return Material{
        .color = color,
        .shininess = shininess,
        .specular_strength = specular_strength,
        .texture = texture::Texture::white()
    };
}

} // namespace object::material
