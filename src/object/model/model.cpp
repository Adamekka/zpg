#include "model.hpp"
#include "../../core/assert.hpp"
#include <cstdint>

namespace object::model {

Model::Model(
    const std::span<const float> vertices,
    const std::span<const int32_t> attribute_sizes
) {
    auto floats_per_vertex{size_t{0}};
    for (const auto size : attribute_sizes) {
        floats_per_vertex += static_cast<size_t>(size);
    }

    glGenVertexArrays(1, &this->vao);
    glGenBuffers(1, &this->vbo);
    glBindVertexArray(this->vao);
    glBindBuffer(GL_ARRAY_BUFFER, this->vbo);

    const auto stride{floats_per_vertex * sizeof(float)};
    auto location{uint32_t{0}};
    auto offset{size_t{0}};
    for (const auto size : attribute_sizes) {
        glEnableVertexAttribArray(location);
        glVertexAttribPointer(
            location,
            size,
            GL_FLOAT,
            GL_FALSE,
            static_cast<int32_t>(stride),
            reinterpret_cast<const void*>(offset * sizeof(float))
        );
        ++location;
        offset += static_cast<size_t>(size);
    }

    core::assert_eq(vertices.size() % floats_per_vertex, size_t{0});
    this->vertex_count
        = static_cast<int32_t>(vertices.size() / floats_per_vertex);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size_bytes()),
        vertices.data(),
        GL_STATIC_DRAW
    );
}

Model::~Model() {
    glDeleteBuffers(1, &this->vbo);
    glDeleteBuffers(1, &this->instance_vbo);
    glDeleteVertexArrays(1, &this->vao);
}

auto Model::set_instances(const std::span<const glm::mat4> model_matrices)
    -> void {
    glGenBuffers(1, &this->instance_vbo);
    glBindVertexArray(this->vao);
    glBindBuffer(GL_ARRAY_BUFFER, this->instance_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(model_matrices.size_bytes()),
        model_matrices.data(),
        GL_STATIC_DRAW
    );
    // A mat4 attribute is four vec4 columns in consecutive locations.
    for (auto column{uint32_t{0}}; column < 4; ++column) {
        const auto location{3 + column}; // 3..6
        glEnableVertexAttribArray(location);
        glVertexAttribPointer(
            location,
            4,
            GL_FLOAT,
            GL_FALSE,
            sizeof(glm::mat4),
            reinterpret_cast<const void*>(column * sizeof(glm::vec4))
        );
        // Advance once per instance instead of once per vertex.
        glVertexAttribDivisor(location, 1);
    }
    this->instance_count = static_cast<int32_t>(model_matrices.size());
}

auto Model::draw() const -> void {
    glBindVertexArray(this->vao);
    glDrawArraysInstanced(
        GL_TRIANGLES, 0, this->vertex_count, this->instance_count
    );
}

} // namespace object::model
