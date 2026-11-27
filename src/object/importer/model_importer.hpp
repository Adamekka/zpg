#pragma once

#include "../material/material.hpp"
#include "../model/model.hpp"
#include <filesystem>
#include <memory>
#include <utility>

namespace object::importer {

// Loads a textured glTF model with Assimp: one mesh with layout
// {position 3, normal 3, uv 2}, and a material with its base color and base
// color texture.
[[nodiscard]] auto load_model(const std::filesystem::path& path)
    -> std::pair<std::shared_ptr<const model::Model>, material::Material>;

} // namespace object::importer
