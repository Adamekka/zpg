#pragma once

#include "../../core/gl.hpp"
#include "../../observer/observer.hpp"
#include <filesystem>
#include <string>

namespace camera {
class Camera;
} // namespace camera

namespace object::shader {

class ShaderProgram final: public observer::Observer<camera::Camera> {
  public:
    ShaderProgram(
        const std::filesystem::path& vertex_path,
        const std::filesystem::path& fragment_path
    );

    // Cameras and objects point to programs, so a program never moves.
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&&) = delete;

    ~ShaderProgram();

    auto operator=(const ShaderProgram&) -> ShaderProgram& = delete;
    auto operator=(ShaderProgram&&) -> ShaderProgram& = delete;

    auto use() const -> void;

    auto set(const std::string& name, float value) const -> void;
    auto set(const std::string& name, glm::vec3 value) const -> void;
    auto set(const std::string& name, const glm::mat4& value) const -> void;

    // Uploads the camera's view, projection and position.
    auto notify(const camera::Camera& camera) const -> void override;

  private:
    uint32_t id{glCreateProgram()};
};

} // namespace object::shader
