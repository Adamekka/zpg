#pragma once

#include "../scene.hpp"

namespace scene::scenes {

[[nodiscard]] auto triangle() -> Scene;
[[nodiscard]] auto lighting() -> Scene;
[[nodiscard]] auto solar_system() -> Scene;
[[nodiscard]] auto forest() -> Scene;
[[nodiscard]] auto classroom() -> Scene;
[[nodiscard]] auto bezier() -> Scene;

} // namespace scene::scenes
