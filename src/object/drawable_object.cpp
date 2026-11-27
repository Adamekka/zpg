#include "drawable_object.hpp"

namespace object {

namespace {

auto next_id{uint32_t{1}};

} // namespace

DrawableObject::DrawableObject(
    const shader::ShaderProgram& shader,
    std::shared_ptr<const model::Model> mesh,
    material::Material material,
    transform::Transform transform
)
    : id{next_id++}
    , shader{&shader}
    , mesh{std::move(mesh)}
    , material{std::move(material)}
    , transform{std::move(transform)} {}

auto DrawableObject::draw(const float time) const -> void {
    this->shader->use();
    this->shader->set("model_matrix", this->transform.matrix(time));
    this->shader->set("material_color", this->material.color);
    this->shader->set("shininess", this->material.shininess);
    this->shader->set("specular_strength", this->material.specular_strength);
    this->material.texture->bind();
    this->mesh->draw();
}

} // namespace object
