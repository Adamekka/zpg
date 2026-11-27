#pragma once

#include "../../../core/gl.hpp"
#include <filesystem>
#include <memory>

namespace object::material::texture {

class Texture final {
  public:
    explicit Texture(uint32_t type);

    // Materials share textures through shared_ptr, so a texture never moves.
    Texture(const Texture&) = delete;
    Texture(Texture&&) = delete;

    ~Texture();

    auto operator=(const Texture&) -> Texture& = delete;
    auto operator=(Texture&&) -> Texture& = delete;

    [[nodiscard]] static auto load(const std::filesystem::path& path)
        -> std::shared_ptr<const Texture>;

    [[nodiscard]] static auto
    load_cubemap(const std::filesystem::path& directory)
        -> std::shared_ptr<const Texture>;

    // A single white pixel. Untextured materials use it.
    [[nodiscard]] static auto white() -> std::shared_ptr<const Texture>;

    auto bind() const -> void;

  private:
    uint32_t id{};
    // GL_TEXTURE_2D or GL_TEXTURE_CUBE_MAP. glBindTexture needs it.
    uint32_t type;
};

} // namespace object::material::texture
