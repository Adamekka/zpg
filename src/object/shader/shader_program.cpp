#include "shader_program.hpp"
#include "../../camera/camera.hpp"
#include "../../core/assert.hpp"
#include "../../light/light_buffer.hpp"
#include <array>
#include <format>
#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>

namespace object::shader {

ShaderProgram::ShaderProgram(
    const std::filesystem::path& vertex_path,
    const std::filesystem::path& fragment_path
) {
    const auto compile{
        [this](const std::filesystem::path& path, const uint32_t type) {
            auto file{std::ifstream{path}};
            core::assert_that(static_cast<bool>(file));
            auto stream{std::stringstream{}};
            stream << file.rdbuf();
            const auto source{stream.str()};
            const auto* const source_pointer{source.c_str()};

            const auto shader{glCreateShader(type)};
            glShaderSource(shader, 1, &source_pointer, nullptr);
            glCompileShader(shader);

            auto success{int32_t{}};
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (success == GL_FALSE) {
                auto log{std::array<char, 1024>{}};
                glGetShaderInfoLog(shader, log.size(), nullptr, log.data());
                core::panic(
                    std::format(
                        "Shader '{}' failed to compile:\n{}",
                        path.string(),
                        log.data()
                    )
                );
            }
            glAttachShader(this->id, shader);
            return shader;
        }
    };
    const auto vertex_shader{compile(vertex_path, GL_VERTEX_SHADER)};
    const auto fragment_shader{compile(fragment_path, GL_FRAGMENT_SHADER)};
    glLinkProgram(this->id);
    // The linked program keeps the compiled code, so cleanup
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    auto success{int32_t{}};
    glGetProgramiv(this->id, GL_LINK_STATUS, &success);
    if (success == GL_FALSE) {
        auto log{std::array<char, 1024>{}};
        glGetProgramInfoLog(this->id, log.size(), nullptr, log.data());
        core::panic(
            std::format(
                "Shaders '{}' and '{}' failed to link:\n{}",
                vertex_path.string(),
                fragment_path.string(),
                log.data()
            )
        );
    }

    if (const auto block{glGetUniformBlockIndex(this->id, "LightBuffer")};
        block != GL_INVALID_INDEX) {
        glUniformBlockBinding(this->id, block, light::LightBuffer::BINDING);
    }
}

ShaderProgram::~ShaderProgram() {
    glDeleteProgram(this->id);
}

auto ShaderProgram::use() const -> void {
    glUseProgram(this->id);
}

// glProgramUniform* sets a uniform without making the program current first.
// A location of -1 means the shader does not declare the uniform.

auto ShaderProgram::set(const std::string& name, const float value) const
    -> void {
    if (const auto location{glGetUniformLocation(this->id, name.c_str())};
        location != -1) {
        glProgramUniform1f(this->id, location, value);
    }
}

auto ShaderProgram::set(const std::string& name, const glm::vec3 value) const
    -> void {
    if (const auto location{glGetUniformLocation(this->id, name.c_str())};
        location != -1) {
        glProgramUniform3fv(this->id, location, 1, glm::value_ptr(value));
    }
}

auto ShaderProgram::set(const std::string& name, const glm::mat4& value) const
    -> void {
    if (const auto location{glGetUniformLocation(this->id, name.c_str())};
        location != -1) {
        glProgramUniformMatrix4fv(
            this->id, location, 1, GL_FALSE, glm::value_ptr(value)
        );
    }
}

auto ShaderProgram::notify(const camera::Camera& camera) const -> void {
    this->set("view_matrix", camera.get_view_matrix());
    this->set("projection_matrix", camera.get_projection_matrix());
    this->set("camera_position", camera.get_position());
}

} // namespace object::shader
