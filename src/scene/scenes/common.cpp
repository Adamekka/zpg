#include "common.hpp"
#include "../../../models/CVI0014.hpp"

namespace scene::scenes {

auto add_login(Scene& scene, const Transform& transform) -> void {
    scene.objects.emplace_back(
        scene.shader("model.vert", "constant.frag"),
        std::make_shared<const Model>(CVI0014, POSITION),
        colored({0.9f, 0.1f, 0.1f}, 1.0f, 0.0f),
        transform
    );
}

} // namespace scene::scenes
