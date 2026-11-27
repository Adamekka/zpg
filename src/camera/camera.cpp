#include "camera.hpp"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <numbers>

namespace camera {

namespace {

// Looking straight up or down would make lookAt's up vector invalid.
constexpr auto PITCH_LIMIT{(std::numbers::pi_v<float> / 2.0f) - 0.01f};

} // namespace

Camera::Camera(
    const glm::vec3 position,
    const float yaw,
    const float pitch,
    const float field_of_view
)
    : position{position}
    , yaw{yaw}
    , pitch{pitch}
    , field_of_view{field_of_view} {}

auto Camera::get_position() const -> glm::vec3 {
    return this->position;
}

auto Camera::get_direction() const -> glm::vec3 {
    return {
        std::cos(this->yaw) * std::cos(this->pitch),
        std::sin(this->pitch),
        std::sin(this->yaw) * std::cos(this->pitch)
    };
}

auto Camera::get_view_matrix() const -> glm::mat4 {
    return glm::lookAt(
        this->position,
        this->position + this->get_direction(),
        glm::vec3{0.0f, 1.0f, 0.0f}
    );
}

auto Camera::get_projection_matrix() const -> glm::mat4 {
    return glm::perspective(
        this->field_of_view, this->aspect_ratio, 0.1f, 200.0f
    );
}

auto Camera::move(const float forward, const float right) -> void {
    const auto direction{this->get_direction()};
    const auto side{
        glm::normalize(glm::cross(direction, glm::vec3{0.0f, 1.0f, 0.0f}))
    };
    this->position += (direction * forward) + (side * right);
    this->notify_all(*this);
}

auto Camera::rotate(const float yaw_delta, const float pitch_delta) -> void {
    this->yaw += yaw_delta;
    this->pitch
        = std::clamp(this->pitch + pitch_delta, -PITCH_LIMIT, PITCH_LIMIT);
    this->notify_all(*this);
}

auto Camera::set_aspect_ratio(const float aspect_ratio) -> void {
    this->aspect_ratio = aspect_ratio;
    this->notify_all(*this);
}

} // namespace camera
