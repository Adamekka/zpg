#include "../../../models/plain.hpp"
#include "../../../models/sphere.hpp"
#include "../../../models/tree.hpp"
#include "../../object/importer/model_importer.hpp"
#include "common.hpp"
#include "scenes.hpp"
#include <random>

namespace scene::scenes {

auto bezier() -> Scene {
    auto scene{Scene{
        "Bezier (select a red point, move it with the arrows)",
        Camera{{0.0f, 9.0f, 22.0f}, LOOK_FORWARD, -0.4f}
    }};
    scene.background_color = {0.55f, 0.75f, 0.95f};
    scene.ambient = {0.25f, 0.25f, 0.3f};
    scene.lights
        = {Light::directional({0.3f, -1.0f, -0.5f}, {1.0f, 0.95f, 0.85f})};
    auto random{std::mt19937{std::random_device{}()}};
    const auto between{[&random](const float low, const float high) {
        return std::uniform_real_distribution{low, high}(random);
    }};
    const auto& phong{scene.shader("model.vert", "phong.frag")};
    const auto& constant{scene.shader("model.vert", "constant.frag")};
    const auto& instanced{scene.shader("instanced.vert", "phong.frag")};

    scene.objects.emplace_back(
        phong,
        std::make_shared<const Model>(PLAIN, POSITION_NORMAL),
        colored({0.25f, 0.4f, 0.12f}, 8.0f, 0.05f),
        Transform{ZERO, ZERO, {60.0f, 1.0f, 60.0f}}
    );

    // Instancing
    const auto random_matrices{[&](const size_t count,
                                   const float clearing_radius,
                                   const float min_scale,
                                   const float max_scale) {
        auto matrices{std::vector<glm::mat4>{}};
        while (matrices.size() < count) {
            const auto position{
                glm::vec3{between(-58.0f, 58.0f), 0.0f, between(-58.0f, 58.0f)}
            };
            if (glm::length(position) < clearing_radius) {
                continue;
            }
            matrices.emplace_back(
                Transform{
                    position,
                    {0.0f, between(0.0f, 2.0f * PI), 0.0f},
                    glm::vec3{between(min_scale, max_scale)}
                }.matrix(0.0f)
            );
        }
        return matrices;
    }};
    // clang-format off
    constexpr auto GRASS_BLADE{std::array{
        -0.04f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
         0.04f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
         0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f
    }};
    // clang-format on
    const auto grass{std::make_shared<Model>(GRASS_BLADE, POSITION_NORMAL)};
    grass->set_instances(random_matrices(100000, 0.0f, 0.6f, 1.4f));
    scene.objects.emplace_back(
        instanced,
        grass,
        colored({0.3f, 0.65f, 0.15f}, 8.0f, 0.05f),
        Transform{}
    );

    const auto tree{std::make_shared<Model>(TREE, POSITION_NORMAL)};
    tree->set_instances(random_matrices(500, 28.0f, 0.6f, 1.1f));
    scene.objects.emplace_back(
        scene.shader("tree_instanced.vert", "phong.frag"),
        tree,
        colored({0.12f, 0.55f, 0.08f}, 16.0f, 0.15f),
        Transform{}
    );

    const auto points{std::make_shared<std::vector<glm::vec3>>(std::vector{
        glm::vec3{-10.0f, 0.0f, 6.0f},
        glm::vec3{-10.0f, 0.0f, -4.0f},
        glm::vec3{-6.0f, 0.0f, -8.0f},
        glm::vec3{0.0f, 0.0f, -8.0f},
        glm::vec3{6.0f, 0.0f, -8.0f},
        glm::vec3{12.0f, 0.0f, -4.0f},
        glm::vec3{8.0f, 0.0f, 2.0f},
        glm::vec3{0.0f, 0.0f, 4.0f},
        glm::vec3{-2.0f, 0.0f, 10.0f},
        glm::vec3{-6.0f, 0.0f, 8.0f}
    })};
    const auto [shrek_mesh, shrek_material]{
        object::importer::load_model("models/shrek/scene.gltf")
    };
    scene.objects.emplace_back(
        phong,
        shrek_mesh,
        shrek_material,
        Transform{
            {transform::BezierMove{
                 .points = points, .segments_per_second = 0.3f
             },
             Scale{glm::vec3{0.8f}}}
        }
    );
    // A small red sphere marks each control point; the selected one is yellow.
    static constexpr auto RED{glm::vec3{0.9f, 0.1f, 0.1f}};
    static constexpr auto YELLOW{glm::vec3{1.0f, 0.85f, 0.1f}};
    const auto sphere{std::make_shared<const Model>(SPHERE, POSITION_NORMAL)};
    auto marker_ids{std::vector<uint32_t>{}};
    for (const auto point : *points) {
        scene.objects.emplace_back(
            constant,
            sphere,
            colored(RED, 1.0f, 0.0f),
            Transform{point, ZERO, glm::vec3{0.3f}}
        );
        marker_ids.emplace_back(scene.objects.back().id);
    }
    add_login(scene, Transform{{0.0f, 2.0f, -14.0f}, ZERO, glm::vec3{0.8f}});

    // The arrow keys move the selected control point along the ground.
    scene.on_update
        = [points, marker_ids](
              Scene& scene, [[maybe_unused]] const float time, const float delta
          ) {
              auto* const window{glfwGetCurrentContext()};
              const auto pressed{[window](const int32_t key) {
                  return glfwGetKey(window, key) == GLFW_PRESS ? 1.0f : 0.0f;
              }};
              for (auto index{size_t{0}}; index < marker_ids.size(); ++index) {
                  auto& marker{scene.find(marker_ids[index])};
                  if (marker_ids[index] != scene.selected_id) {
                      marker.material.color = RED;
                      continue;
                  }
                  marker.material.color = YELLOW;
                  auto& point{(*points)[index]};
                  point += 5.0f * delta
                         * glm::vec3{
                             pressed(GLFW_KEY_RIGHT) - pressed(GLFW_KEY_LEFT),
                             0.0f,
                             pressed(GLFW_KEY_DOWN) - pressed(GLFW_KEY_UP)
                         };
                  marker.transform = Transform{point, ZERO, glm::vec3{0.3f}};
              }
          };
    return scene;
}

} // namespace scene::scenes
