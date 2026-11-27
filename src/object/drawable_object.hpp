#pragma once

#include "../transform/transform.hpp"
#include "material/material.hpp"
#include "model/model.hpp"
#include "shader/shader_program.hpp"
#include <memory>

namespace object {

class DrawableObject final {
  public:
    uint32_t id;
    const shader::ShaderProgram* shader;
    std::shared_ptr<const model::Model> mesh;
    material::Material material;
    transform::Transform transform;
    // A sphere moving between two clicked points; clicking it removes it.
    bool moving{false};

    DrawableObject(
        const shader::ShaderProgram& shader,
        std::shared_ptr<const model::Model> mesh,
        material::Material material,
        transform::Transform transform
    );

    auto draw(float time) const -> void;
};

} // namespace object
