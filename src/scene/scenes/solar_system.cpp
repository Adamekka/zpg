#include "../../../models/earth.hpp"
#include "../../../models/moon.hpp"
#include "../../../models/sun.hpp"
#include "../../object/importer/model_importer.hpp"
#include "common.hpp"
#include "scenes.hpp"

namespace scene::scenes {

auto solar_system() -> Scene {
    auto scene{
        Scene{"Solar system", Camera{{0.0f, 1.5f, 3.5f}, LOOK_FORWARD, -0.4f}}
    };
    // Sun glows
    scene.ambient = {0.03f, 0.03f, 0.03f};
    scene.lights = {Light::point(ZERO, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f})};
    // The planet models store their colors per vertex, so their materials
    // are white.
    const auto white{colored({1.0f, 1.0f, 1.0f}, 32.0f, 0.3f)};
    const auto& planet{scene.shader("vertex_color.vert", "phong.frag")};

    scene.objects.emplace_back(
        scene.shader("basic.vert", "basic.frag"),
        std::make_shared<const Model>(SUN, POSITION_COLOR_NORMAL),
        white,
        Transform{{Scale{glm::vec3{0.18f}}}}
    );
    const auto earth_orbit{Transform{
        {Spin{.radians_per_second = 0.35f}, Translate{{0.55f, 0.0f, 0.0f}}}
    }};
    scene.objects.emplace_back(
        planet,
        std::make_shared<const Model>(EARTH, POSITION_COLOR_NORMAL),
        white,
        earth_orbit
            * Transform{
                {Spin{.radians_per_second = 1.0f}, Scale{glm::vec3{0.08f}}}
            }
    );
    scene.objects.emplace_back(
        planet,
        std::make_shared<const Model>(MOON, POSITION_COLOR_NORMAL),
        white,
        earth_orbit
            * Transform{
                {Spin{.radians_per_second = 1.5f},
                 Translate{{0.18f, 0.0f, 0.0f}},
                 Scale{glm::vec3{0.035f}}}
            }
    );
    const auto [remilia_mesh, remilia_material]{
        object::importer::load_model("models/touhou/remilia/scene.gltf")
    };
    scene.objects.emplace_back(
        scene.shader("model.vert", "phong.frag"),
        remilia_mesh,
        remilia_material,
        Transform{
            {Spin{.radians_per_second = 2.8f},
             Translate{{0.95f, 0.0f, 0.0f}},
             Scale{glm::vec3{0.25f}}}
        }
    );
    add_login(
        scene,
        Transform{{0.0f, -1.35f, 0.0f}, {-0.4f, 0.0f, 0.0f}, glm::vec3{0.35f}}
    );
    return scene;
}

} // namespace scene::scenes
