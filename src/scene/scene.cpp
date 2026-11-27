#include "scene.hpp"
#include "../../models/sphere.hpp"
#include "../core/assert.hpp"
#include <algorithm>
#include <array>
#include <format>
#include <glm/gtc/matrix_transform.hpp>

namespace scene {

Scene::Scene(std::string name, camera::Camera camera)
    : name{std::move(name)}
    , camera{std::move(camera)} {}

auto Scene::shader(
    const std::string& vertex_file, const std::string& fragment_file
) -> const object::shader::ShaderProgram& {
    const auto [entry, inserted]{this->shaders.try_emplace(
        {vertex_file, fragment_file},
        "shaders/" + vertex_file,
        "shaders/" + fragment_file
    )};
    if (inserted) {
        this->camera.attach(entry->second);
        entry->second.notify(this->camera);
    }
    return entry->second;
}

auto Scene::find(const uint32_t id) -> object::DrawableObject& {
    const auto object{
        std::ranges::find(this->objects, id, &object::DrawableObject::id)
    };
    core::assert_that(object != this->objects.end());
    return *object;
}

auto Scene::draw(const float time) -> void {
    glClearColor(
        this->background_color.r,
        this->background_color.g,
        this->background_color.b,
        1.0f
    );
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Lights can move every frame, so they are uploaded every frame.
    auto lights{this->lights};
    if (this->flashlight_on) {
        lights.emplace_back(
            light::Light::spot(
                this->camera.get_position(),
                this->camera.get_direction(),
                {2.0f, 1.9f, 1.7f},
                {1.0f, 0.045f, 0.0075f},
                0.12f,
                0.22f,
                this->flashlight_smooth_edge
            )
        );
    }
    this->light_buffer->upload(this->ambient, lights);

    for (const auto& object : this->objects) {
        object.draw(time);
    }

    if (this->skybox) {
        glDepthFunc(GL_LEQUAL);
        this->skybox->draw(time);
        glDepthFunc(GL_LESS);
    }
}

auto Scene::pick(const int32_t x, const int32_t y, const float time)
    -> std::optional<Hit> {
    // The stencil buffer has 8 bits and 0 means background.
    core::assert_that(this->objects.size() <= 255);
    // Disable MSAA
    glDisable(GL_MULTISAMPLE);
    // Disable color writes
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    // Enable stencil buffer
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glClear(GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    // Draw every object with index + 1 into stencil buffer
    for (auto index{size_t{0}}; index < this->objects.size(); ++index) {
        glStencilFunc(GL_ALWAYS, static_cast<int32_t>(index + 1), 0xFF);
        this->objects[index].draw(time);
    }
    auto stencil{uint8_t{0}};
    auto depth{1.0f};
    // Read object from stencil buffer at cursor location
    glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, &stencil);
    glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glEnable(GL_MULTISAMPLE);

    // Clicked on background
    if (stencil == 0) {
        return std::nullopt;
    }
    auto viewport{std::array<int32_t, 4>{}};
    glGetIntegerv(GL_VIEWPORT, viewport.data());
    // Convert screen coords to world coords
    const auto position{glm::unProject(
        glm::vec3{x, y, depth},
        this->camera.get_view_matrix(),
        this->camera.get_projection_matrix(),
        glm::vec4{viewport[0], viewport[1], viewport[2], viewport[3]}
    )};
    return Hit{
        .object_index = stencil - size_t{1}, .object_position = position
    };
}

auto Scene::set_mode(const Mode mode) -> void {
    this->mode = mode;
    // An unfinished path is dropped; its start sphere stays where it is.
    this->path_start_id.reset();
    switch (mode) {
        case Mode::Select: this->status = "Select: click an object"; break;
        case Mode::Place: this->status = "Place: click a surface"; break;
        case Mode::Path: this->status = "Path: click the start point"; break;
    }
}

auto Scene::click(const int32_t x, const int32_t y, const float time) -> void {
    const auto hit{this->pick(x, y, time)};
    if (this->mode == Mode::Select) {
        if (!hit) {
            this->selected_id.reset();
            this->status = "Select: nothing here";
            return;
        }
        const auto id{this->objects[hit->object_index].id};
        if (this->objects[hit->object_index].moving) {
            this->objects.erase(
                this->objects.begin()
                + static_cast<std::ptrdiff_t>(hit->object_index)
            );
            this->status = std::format("Removed moving sphere #{}", id);
        } else {
            this->selected_id = id;
            this->status = std::format("Selected object #{}", id);
        }
        return;
    }

    if (!hit) {
        this->status = "Click on a surface";
        return;
    }
    // Lift the sphere by its radius so it rests on the surface.
    const auto position{
        hit->object_position + glm::vec3{0.0f, this->placed_sphere_radius, 0.0f}
    };

    if (this->mode == Mode::Place) {
        this->status
            = std::format("Placed sphere #{}", this->place_sphere(position));
        return;
    }

    if (!this->path_start_id) {
        this->path_start_id = this->place_sphere(position);
        this->path_start_position = position;
        this->status = "Path: click the end point";
        return;
    }
    const auto id{*this->path_start_id};
    const auto radius{this->placed_sphere_radius};
    auto& sphere{this->find(id)};
    sphere.moving = true;
    sphere.transform = transform::Transform{
        {transform::LineMove{
             .start = this->path_start_position,
             .end = position,
             .start_time = time
         },
         transform::Scale{{radius, radius, radius}}}
    };
    this->path_start_id.reset();
    this->status
        = std::format("Sphere #{} is moving; select it to remove it", id);
}

auto Scene::place_sphere(const glm::vec3 position) -> uint32_t {
    const auto radius{this->placed_sphere_radius};
    this->objects.emplace_back(
        this->shader("model.vert", "constant.frag"),
        std::make_shared<const object::model::Model>(
            SPHERE, object::model::POSITION_NORMAL
        ),
        object::material::colored({1.0f, 0.35f, 0.08f}, 1.0f, 0.0f),
        transform::Transform{
            position, {0.0f, 0.0f, 0.0f}, {radius, radius, radius}
        }
    );
    return this->objects.back().id;
}

} // namespace scene
