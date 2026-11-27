#include "texture.hpp"
#include "../../../core/assert.hpp"
#include "../../../core/defer.hpp"
#include <array>
#include <stb/stb_image.h>

namespace object::material::texture {

namespace {

auto upload_image(const std::filesystem::path& path, const uint32_t target)
    -> void {
    auto width{int32_t{}};
    auto height{int32_t{}};
    auto* const pixels{
        stbi_load(path.c_str(), &width, &height, nullptr, STBI_rgb_alpha)
    };
    defer({ stbi_image_free(pixels); });
    core::assert_ne(pixels, nullptr);
    glTexImage2D(
        target, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels
    );
}

} // namespace

Texture::Texture(const uint32_t type)
    : type{type} {
    glGenTextures(1, &this->id);
}

Texture::~Texture() {
    glDeleteTextures(1, &this->id);
}

auto Texture::load(const std::filesystem::path& path)
    -> std::shared_ptr<const Texture> {
    auto texture{std::make_shared<Texture>(GL_TEXTURE_2D)};
    texture->bind();
    upload_image(path, GL_TEXTURE_2D);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(
        GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR
    );
    return texture;
}

auto Texture::load_cubemap(const std::filesystem::path& directory)
    -> std::shared_ptr<const Texture> {
    auto texture{std::make_shared<Texture>(GL_TEXTURE_CUBE_MAP)};
    texture->bind();
    // OpenGL numbers the faces +X, -X, +Y, -Y, +Z, -Z.
    constexpr auto FACES{std::array{
        "posx.jpg", "negx.jpg", "posy.jpg", "negy.jpg", "posz.jpg", "negz.jpg"
    }};
    for (auto face{uint32_t{0}}; face < FACES.size(); ++face) {
        upload_image(
            directory / FACES[face], GL_TEXTURE_CUBE_MAP_POSITIVE_X + face
        );
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    return texture;
}

auto Texture::white() -> std::shared_ptr<const Texture> {
    auto texture{std::make_shared<Texture>(GL_TEXTURE_2D)};
    texture->bind();
    constexpr auto PIXEL{std::array<uint8_t, 4>{255, 255, 255, 255}};
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        1,
        1,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        PIXEL.data()
    );
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    return texture;
}

auto Texture::bind() const -> void {
    glBindTexture(this->type, this->id);
}

} // namespace object::material::texture
