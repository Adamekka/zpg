#include "../../object/importer/model_importer.hpp"
#include "common.hpp"
#include "scenes.hpp"
#include <array>
#include <format>

namespace scene::scenes {

auto classroom() -> Scene {
    auto scene{Scene{
        "Classroom", Camera{{2.05f, 0.85f, 0.0f}, 2.55f, -0.38f, PI / 3.0f}
    }};
    scene.placed_sphere_radius = 0.1f;
    scene.ambient = {0.15f, 0.15f, 0.15f};
    scene.lights = {
        Light::point({0.0f, 1.0f, 2.0f}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f})
    };
    // clang-format off
    constexpr auto CUBEMAP{std::array{
        -1.0f,  1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,  1.0f,  1.0f, -1.0f, -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f, -1.0f,  1.0f,  1.0f, -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,  1.0f, -1.0f,  1.0f,  1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,  1.0f,  1.0f, -1.0f,  1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f, -1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,  1.0f, -1.0f,  1.0f, -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,  1.0f,  1.0f, -1.0f,  1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f, -1.0f,  1.0f,  1.0f, -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f,  1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f, -1.0f, -1.0f,  1.0f,  1.0f, -1.0f,  1.0f
    }};
    // clang-format on
    scene.skybox.emplace(
        scene.shader("skybox.vert", "skybox.frag"),
        std::make_shared<const Model>(CUBEMAP, POSITION),
        object::material::Material{
            .color = {1.0f, 1.0f, 1.0f},
            .shininess = 1.0f,
            .specular_strength = 0.0f,
            .texture = object::material::texture::Texture::load_cubemap(
                "models/skybox/cubemap"
            )
        },
        Transform{}
    );

    const auto& phong{scene.shader("model.vert", "phong.frag")};
    const auto add_model{[&](const std::string& path,
                             const Transform& transform) {
        const auto [mesh, material]{object::importer::load_model(path)};
        scene.objects.emplace_back(phong, mesh, material, transform);
    }};
    const auto room{Transform{{0.0f, -0.8f, 2.0f}, ZERO, glm::vec3{0.6f}}};
    add_model("models/EB408/scene.gltf", room);
    add_model(
        "models/door/scene.gltf",
        room
            * Transform{
                {-3.01019f, 0.0f, 3.84335f},
                {0.0f, -0.013596f, 0.0f},
                glm::vec3{1.0f}
            }
    );
    add_model(
        "models/whiteboard/scene.gltf",
        room
            * Transform{
                {-3.910386f, 0.0f, 2.000493f},
                {0.0f, -0.021938f, 0.0f},
                glm::vec3{1.0f}
            }
    );
    add_model(
        "models/touhou/cirno/scene.gltf",
        room
            * Transform{
                {-2.8f, 0.0f, 2.0f}, {0.0f, 2.1f, 0.0f}, glm::vec3{1.4f}
            }
    );
    constexpr auto STUDENTS{std::array{"junko", "remilia", "flandre", "reimu"}};
    for (auto index{size_t{0}}; index < STUDENTS.size(); ++index) {
        add_model(
            std::format("models/touhou/{}/scene.gltf", STUDENTS[index]),
            room
                * Transform{
                    {-1.5f, 0.0f, -1.5f + (1.5f * static_cast<float>(index))},
                    {0.0f, -PI / 2.0f, 0.0f},
                    glm::vec3{1.0f}
                }
        );
    }
    add_login(
        scene,
        room
            * Transform{
                {-3.85f, 2.75f, 2.0f}, {0.0f, PI / 2.0f, 0.0f}, glm::vec3{0.25f}
            }
    );
    return scene;
}

} // namespace scene::scenes
