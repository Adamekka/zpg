#pragma once

#include "../scene.hpp"
#include <numbers>

namespace scene::scenes {

using camera::Camera;
using light::Light;
using object::material::colored;
using object::model::Model;
using object::model::POSITION;
using object::model::POSITION_COLOR;
using object::model::POSITION_COLOR_NORMAL;
using object::model::POSITION_NORMAL;
using transform::Rotate;
using transform::Scale;
using transform::Spin;
using transform::Transform;
using transform::Translate;

inline constexpr auto PI{std::numbers::pi_v<float>};
inline constexpr auto ZERO{glm::vec3{0.0f, 0.0f, 0.0f}};
// Camera yaw that looks along -Z, into the screen.
inline constexpr auto LOOK_FORWARD{-PI / 2.0f};

auto add_login(Scene& scene, const Transform& transform) -> void;

} // namespace scene::scenes
