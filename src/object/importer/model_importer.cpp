#include "model_importer.hpp"
#include "../../core/assert.hpp"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <vector>

namespace object::importer {

auto load_model(const std::filesystem::path& path)
    -> std::pair<std::shared_ptr<const model::Model>, material::Material> {
    auto importer{Assimp::Importer{}};
    // PreTransformVertices bakes the node hierarchy into the vertices and
    // merges meshes that share a material. FlipUVs matches stb_image, which
    // stores the top image row first.
    const auto* const scene{importer.ReadFile(
        path.c_str(), aiProcess_FlipUVs | aiProcess_PreTransformVertices
    )};
    core::assert_ne(scene, nullptr);
    // Every model in this project has one textured material, so it becomes
    // one triangle mesh with normals and UVs.
    core::assert_eq(scene->mNumMeshes, 1u);
    const auto& mesh{*scene->mMeshes[0]};
    const auto& source_material{*scene->mMaterials[mesh.mMaterialIndex]};
    core::assert_that(mesh.HasNormals() && mesh.HasTextureCoords(0));

    // Assimp reports the glTF base color and its texture as the diffuse ones.
    auto color{aiColor4D{1.0f, 1.0f, 1.0f, 1.0f}};
    source_material.Get(AI_MATKEY_COLOR_DIFFUSE, color);
    auto file{aiString{}};
    core::assert_eq(
        source_material.GetTexture(aiTextureType_DIFFUSE, 0, &file), AI_SUCCESS
    );

    auto vertices{std::vector<float>{}};
    for (auto face{size_t{0}}; face < mesh.mNumFaces; ++face) {
        core::assert_eq(mesh.mFaces[face].mNumIndices, 3u);
        for (auto corner{size_t{0}}; corner < 3; ++corner) {
            const auto index{mesh.mFaces[face].mIndices[corner]};
            const auto position{mesh.mVertices[index]};
            const auto normal{mesh.mNormals[index]};
            const auto uv{mesh.mTextureCoords[0][index]};
            vertices.insert(
                vertices.end(),
                {position.x,
                 position.y,
                 position.z,
                 normal.x,
                 normal.y,
                 normal.z,
                 uv.x,
                 uv.y}
            );
        }
    }
    return {
        std::make_shared<const model::Model>(
            vertices, model::POSITION_NORMAL_UV
        ),
        material::Material{
            .color = {color.r, color.g, color.b},
            .shininess = 32.0f,
            .specular_strength = 0.2f,
            .texture = material::texture::Texture::load(
                path.parent_path() / file.C_Str()
            )
        }
    };
}

} // namespace object::importer
