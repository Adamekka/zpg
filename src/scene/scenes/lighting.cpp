#include "../../../models/sphere.hpp"
#include "common.hpp"
#include "scenes.hpp"

namespace scene::scenes {

auto lighting() -> Scene {
    auto scene{Scene{
        "Lighting",
        Camera{{0.0f, 13.0f, 0.1f}, LOOK_FORWARD, (-PI / 2.0f) + 0.02f}
    }};
    scene.ambient = {0.05f, 0.05f, 0.05f};
    scene.lights = {Light::point(ZERO, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f})};
    const auto sphere{std::make_shared<const Model>(SPHERE, POSITION_NORMAL)};
    const auto blue{glm::vec3{0.385f, 0.647f, 0.812f}};
    const auto add_sphere{[&](const std::string& fragment_file,
                              const Transform& transform,
                              const float shininess) {
        scene.objects.emplace_back(
            scene.shader("model.vert", fragment_file),
            sphere,
            colored(blue, shininess, 1.0f),
            transform
        );
    }};
    add_sphere(
        "constant.frag",
        Transform{{-2.0f, 0.0f, 0.0f}, ZERO, glm::vec3{0.8f}},
        32.0f
    );
    add_sphere(
        "lambert.frag",
        Transform{{2.0f, 0.0f, 0.0f}, ZERO, glm::vec3{0.8f}},
        32.0f
    );
    add_sphere(
        "phong_simple.frag",
        Transform{{0.0f, 0.0f, -2.0f}, ZERO, glm::vec3{0.8f}},
        32.0f
    );
    add_sphere(
        "blinn.frag",
        Transform{{0.0f, 0.0f, 2.0f}, ZERO, glm::vec3{0.8f}},
        32.0f
    );
    add_sphere(
        "phong.frag",
        Transform{{-5.5f, 0.0f, 0.0f}, {0.2f, 0.5f, 1.2f}, {1.3f, 0.55f, 0.8f}},
        32.0f
    );
    add_sphere(
        "phong.frag", Transform{{0.0f, 3.0f, 0.0f}, ZERO, glm::vec3{0.6f}}, 1.0f
    );
    return scene;
}

} // namespace scene::scenes
