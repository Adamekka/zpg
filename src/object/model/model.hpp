#pragma once

#include "../../core/gl.hpp"
#include <array>
#include <span>

namespace object::model {

inline constexpr auto POSITION{std::array{3}};
inline constexpr auto POSITION_COLOR{std::array{3, 3}};
inline constexpr auto POSITION_NORMAL{std::array{3, 3}};
inline constexpr auto POSITION_NORMAL_UV{std::array{3, 3, 2}};
inline constexpr auto POSITION_COLOR_NORMAL{std::array{3, 3, 3}};

class Model final {
  public:
    Model(
        std::span<const float> vertices,
        std::span<const int32_t> attribute_sizes
    );

    // Objects share meshes through shared_ptr, so a mesh never moves.
    Model(const Model&) = delete;
    Model(Model&&) = delete;

    ~Model();

    auto operator=(const Model&) -> Model& = delete;
    auto operator=(Model&&) -> Model& = delete;

    auto set_instances(std::span<const glm::mat4> model_matrices) -> void;

    auto draw() const -> void;

  private:
    uint32_t vao{};
    uint32_t vbo{};
    uint32_t instance_vbo{0};
    int32_t vertex_count{0};
    int32_t instance_count{1};
};

} // namespace object::model
