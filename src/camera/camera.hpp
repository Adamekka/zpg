#pragma once

#include "../core/gl.hpp"
#include "../observer/subject.hpp"
#include <numbers>

namespace camera {

class Camera final: public observer::Subject<Camera> {
  public:
    // Angles are in radians. Yaw 0 looks along +X; -pi/2 looks along -Z.
    Camera(
        glm::vec3 position,
        float yaw,
        float pitch,
        float field_of_view = std::numbers::pi_v<float> / 4.0f
    );

    [[nodiscard]] auto get_position() const -> glm::vec3;
    [[nodiscard]] auto get_direction() const -> glm::vec3;
    [[nodiscard]] auto get_view_matrix() const -> glm::mat4;
    [[nodiscard]] auto get_projection_matrix() const -> glm::mat4;

    auto move(float forward, float right) -> void;
    auto rotate(float yaw_delta, float pitch_delta) -> void;
    auto set_aspect_ratio(float aspect_ratio) -> void;

  private:
    glm::vec3 position;
    float yaw;
    float pitch;
    float field_of_view;
    // The application sets the window's aspect ratio before the first frame.
    float aspect_ratio{1.0f};
};

} // namespace camera
