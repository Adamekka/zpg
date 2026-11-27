#include "../../../models/bushes.hpp"
#include "../../../models/clock.hpp"
#include "../../../models/plain.hpp"
#include "../../../models/sphere.hpp"
#include "../../../models/tree.hpp"
#include "../../core/assert.hpp"
#include "common.hpp"
#include "scenes.hpp"
#include <ctime>
#include <random>

namespace scene::scenes {

auto forest() -> Scene {
    auto scene{
        Scene{"Forest", Camera{{0.0f, 2.0f, 27.0f}, LOOK_FORWARD, -0.08f}}
    };
    scene.background_color = {0.01f, 0.01f, 0.03f};
    // Dim bluish night.
    scene.ambient = {0.02f, 0.02f, 0.04f};
    scene.placed_sphere_radius = 0.3f;
    auto random{std::mt19937{std::random_device{}()}};
    const auto between{[&random](const float low, const float high) {
        return std::uniform_real_distribution{low, high}(random);
    }};
    const auto& phong{scene.shader("model.vert", "phong.frag")};
    const auto& constant{scene.shader("model.vert", "constant.frag")};

    scene.objects.emplace_back(
        phong,
        std::make_shared<const Model>(PLAIN, POSITION_NORMAL),
        colored({0.24f, 0.16f, 0.08f}, 8.0f, 0.05f),
        Transform{ZERO, ZERO, {34.0f, 1.0f, 28.0f}}
    );

    const auto random_transform{
        [&between](const float min_scale, const float max_scale) {
            return Transform{
                {between(-30.0f, 30.0f), 0.0f, between(-24.0f, 22.0f)},
                {0.0f, between(0.0f, 2.0f * PI), 0.0f},
                glm::vec3{between(min_scale, max_scale)}
            };
        }
    };

    const auto tree{std::make_shared<const Model>(TREE, POSITION_NORMAL)};
    const auto& tree_shader{scene.shader("tree.vert", "phong.frag")};
    for (auto count{0}; count < 80; ++count) {
        scene.objects.emplace_back(
            tree_shader,
            tree,
            colored(
                {between(0.05f, 0.2f), between(0.45f, 0.7f), 0.08f},
                16.0f,
                0.15f
            ),
            random_transform(0.6f, 1.1f)
        );
    }
    const auto bush{std::make_shared<const Model>(BUSHES, POSITION_NORMAL)};
    for (auto count{0}; count < 30; ++count) {
        scene.objects.emplace_back(
            phong,
            bush,
            colored({0.10f, 0.50f, 0.08f}, 16.0f, 0.1f),
            random_transform(2.0f, 3.2f)
        );
    }

    const auto clock{std::make_shared<const Model>(CLOCK, POSITION_COLOR)};
    const auto& clock_shader{scene.shader("clock.vert", "basic.frag")};
    for (const auto position :
         {glm::vec3{-1.3f, 1.8f, 19.0f}, glm::vec3{1.3f, 1.8f, -11.0f}}) {
        scene.objects.emplace_back(
            clock_shader,
            clock,
            colored({1.0f, 1.0f, 1.0f}, 1.0f, 0.0f),
            Transform{position, ZERO, {0.9f, 0.9f, -0.9f}}
        );
    }

    const auto sphere{std::make_shared<const Model>(SPHERE, POSITION_NORMAL)};
    // Moon
    scene.objects.emplace_back(
        constant,
        sphere,
        colored({0.8f, 0.85f, 1.0f}, 1.0f, 0.0f),
        Transform{{0.0f, 18.0f, -32.0f}, ZERO, glm::vec3{2.0f}}
    );

    static constexpr auto LAMP_POSITION{glm::vec3{-4.0f, 3.6f, 4.0f}};
    scene.objects.emplace_back(
        constant,
        sphere,
        colored({1.0f, 0.85f, 0.5f}, 1.0f, 0.0f),
        Transform{LAMP_POSITION, ZERO, {0.15f, 0.08f, 0.15f}}
    );
    auto firefly_ids{std::vector<uint32_t>{}};
    for (auto index{size_t{0}}; index < 6; ++index) {
        scene.objects.emplace_back(
            constant,
            sphere,
            colored({0.9f, 1.0f, 0.35f}, 1.0f, 0.0f),
            Transform{
                {Translate{
                     {between(-6.0f, 6.0f),
                      between(0.6f, 2.2f),
                      between(-6.0f, 5.0f)}
                 },
                 Rotate{{0.0f, between(0.0f, 2.0f * PI), 0.0f}},
                 Spin{.radians_per_second = between(0.3f, 0.8f)},
                 Translate{{1.5f, 0.0f, 0.0f}},
                 Scale{glm::vec3{0.05f}}}
            }
        );
        firefly_ids.emplace_back(scene.objects.back().id);
    }

    add_login(scene, Transform{{0.0f, 3.4f, 17.0f}, ZERO, glm::vec3{0.4f}});

    scene.on_update =
        [firefly_ids](
            Scene& scene, const float time, [[maybe_unused]] const float delta
        ) {
            const auto timestamp{std::time(nullptr)};
            auto local{std::tm{}};
            core::assert_ne(localtime_r(&timestamp, &local), nullptr);
            const auto seconds{static_cast<float>(local.tm_sec)};
            const auto minutes{
                static_cast<float>(local.tm_min) + (seconds / 60.0f)
            };
            const auto hours{
                static_cast<float>(local.tm_hour % 12) + (minutes / 60.0f)
            };
            const auto hand{[](const float turns) {
                return Rotate{{0.0f, 0.0f, -2.0f * PI * turns}}.matrix(0.0f);
            }};
            const auto& clock{scene.shader("clock.vert", "basic.frag")};
            clock.set("hour_matrix", hand(hours / 12.0f));
            clock.set("minute_matrix", hand(minutes / 60.0f));
            clock.set("second_matrix", hand(seconds / 60.0f));

            scene.lights = {
                // Dim bluish moonlight.
                Light::directional({0.4f, -1.0f, -0.6f}, {0.10f, 0.13f, 0.22f}),
                // The street lamp shines down with a soft edge.
                Light::spot(
                    LAMP_POSITION,
                    {0.0f, -1.0f, 0.0f},
                    {3.0f, 2.3f, 1.2f},
                    {1.0f, 0.09f, 0.032f},
                    0.45f,
                    0.7f,
                    true
                )
            };
            for (const auto id : firefly_ids) {
                scene.lights.emplace_back(
                    Light::point(
                        glm::vec3{scene.find(id).transform.matrix(time)[3]},
                        {1.0f, 1.4f, 0.35f},
                        {1.0f, 0.7f, 1.8f}
                    )
                );
            }
        };
    return scene;
}

} // namespace scene::scenes
