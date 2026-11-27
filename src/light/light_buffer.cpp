#include "light_buffer.hpp"
#include "../core/assert.hpp"
#include <array>
#include <cstddef>

namespace light {

namespace {

struct alignas(16) Std140Light final {
    glm::vec3 position;
    int32_t type;
    glm::vec3 direction;
    float inner_cutoff;
    glm::vec3 color;
    float outer_cutoff;
    glm::vec3 attenuation;
    int32_t smooth_edge;
};

static_assert(sizeof(Std140Light) == 64);

struct Block final {
    glm::vec3 ambient;
    int32_t count;
    std::array<Std140Light, Light::MAX_COUNT> lights;
};

static_assert(offsetof(Block, lights) == 16);

} // namespace

LightBuffer::LightBuffer() {
    glGenBuffers(1, &this->id);
}

LightBuffer::~LightBuffer() {
    glDeleteBuffers(1, &this->id);
}

auto LightBuffer::upload(
    const glm::vec3 ambient, const std::span<const Light> lights
) const -> void {
    core::assert_that(lights.size() <= Light::MAX_COUNT);
    auto block{Block{}};
    for (auto index{size_t{0}}; index < lights.size(); ++index) {
        const auto& light{lights[index]};
        block.lights[index] = Std140Light{
            .position = light.position,
            .type = static_cast<int32_t>(light.type),
            .direction = glm::normalize(light.direction),
            .inner_cutoff = light.inner_cutoff,
            .color = light.color,
            .outer_cutoff = light.outer_cutoff,
            .attenuation = light.attenuation,
            .smooth_edge = static_cast<int32_t>(light.smooth_edge)
        };
    }
    block.ambient = ambient;
    block.count = static_cast<int32_t>(lights.size());
    glBindBuffer(GL_UNIFORM_BUFFER, this->id);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(block), &block, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_UNIFORM_BUFFER, BINDING, this->id);
}

} // namespace light
