#include "common.hpp"
#include "scenes.hpp"
#include <array>

namespace scene::scenes {

auto triangle() -> Scene {
    auto scene{
        Scene{"Triangle", Camera{{0.0f, 0.0f, 2.5f}, LOOK_FORWARD, 0.0f}}
    };
    const auto& shader{scene.shader("basic.vert", "basic.frag")};
    // clang-format off
    // Position and color
    constexpr auto TRIANGLE{std::array{
        -0.2f, -0.15f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.2f, -0.15f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.0f,  0.30f, 0.0f, 0.0f, 0.0f, 1.0f
    }};
    constexpr auto SQUARE{std::array{
        -0.2f, -0.2f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.2f, -0.2f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.2f,  0.2f, 0.0f, 0.0f, 0.0f, 1.0f,
         0.2f, -0.2f, 0.0f, 0.0f, 1.0f, 0.0f,
         0.2f,  0.2f, 0.0f, 1.0f, 1.0f, 0.0f,
        -0.2f,  0.2f, 0.0f, 0.0f, 0.0f, 1.0f
    }};
    // clang-format on
    const auto triangle{std::make_shared<const Model>(TRIANGLE, POSITION_COLOR)};
    // Use color from vertices, not material
    const auto material{colored({1.0f, 1.0f, 1.0f}, 1.0f, 0.0f)};
    const auto translate{Translate{{0.55f, 0.0f, 0.0f}}};
    const auto rotate{Rotate{{0.0f, 0.0f, PI / 2.0f}}};
    // The last transform in the list runs first. Here the triangle rotates
    // around its own center, then moves right.
    scene.objects.emplace_back(
        shader, triangle, material, Transform{{translate, rotate}}
    );
    // Swapped order: the triangle moves right first, so the rotation swings it
    // a quarter turn around the origin and it ends up above the origin.
    scene.objects.emplace_back(
        shader, triangle, material, Transform{{rotate, translate}}
    );
    scene.objects.emplace_back(
        shader,
        std::make_shared<const Model>(SQUARE, POSITION_COLOR),
        material,
        Transform{{Translate{{-0.6f, -0.3f, 0.0f}}}}
    );
    return scene;
}

} // namespace scene::scenes
