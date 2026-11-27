#pragma once

#include "../core/gl.hpp"
#include <concepts>

namespace transform {

template<typename T>
concept Leaf = requires(const T& leaf, const float time) {
    { leaf.matrix(time) } -> std::same_as<glm::mat4>;
};

} // namespace transform
