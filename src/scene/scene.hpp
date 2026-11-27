#pragma once

#include "../camera/camera.hpp"
#include "../light/light_buffer.hpp"
#include "../object/drawable_object.hpp"
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace scene {

class Scene final {
  public:
    // Left click
    enum class Mode {
        Select,
        Place,
        Path,
    };

    // For window title
    std::string name;
    camera::Camera camera;
    std::vector<object::DrawableObject> objects;
    std::vector<light::Light> lights;
    glm::vec3 ambient{0.0f, 0.0f, 0.0f};
    std::optional<object::DrawableObject> skybox;
    glm::vec3 background_color{0.0f, 0.0f, 0.0f};
    float placed_sphere_radius{0.2f};

    bool flashlight_on{false};
    bool flashlight_smooth_edge{true};

    std::optional<uint32_t> selected_id;
    std::string status{"Select: click an object"};

    // Scene-specific animation, called every frame before drawing.
    std::function<void(Scene& scene, float time, float delta)> on_update{
        []([[maybe_unused]] Scene& scene,
           [[maybe_unused]] const float time,
           [[maybe_unused]] const float delta) {}
    };

    Scene(std::string name, camera::Camera camera);

    auto
    shader(const std::string& vertex_file, const std::string& fragment_file)
        -> const object::shader::ShaderProgram&;

    [[nodiscard]] auto find(uint32_t id) -> object::DrawableObject&;

    auto draw(float time) -> void;

    auto set_mode(Mode mode) -> void;
    auto click(int32_t x, int32_t y, float time) -> void;

  private:
    std::map<std::pair<std::string, std::string>, object::shader::ShaderProgram>
        shaders;
    std::unique_ptr<const light::LightBuffer> light_buffer{
        std::make_unique<const light::LightBuffer>()
    };
    Mode mode{Mode::Select};
    // In Path mode, the sphere waiting for its end point.
    std::optional<uint32_t> path_start_id;
    glm::vec3 path_start_position{};

    struct Hit final {
        size_t object_index;
        glm::vec3 object_position;
    };

    [[nodiscard]] auto pick(int32_t x, int32_t y, float time)
        -> std::optional<Hit>;

    auto place_sphere(glm::vec3 position) -> uint32_t;
};

} // namespace scene
