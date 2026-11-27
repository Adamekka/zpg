#pragma once

#include "light.hpp"
#include <span>

namespace light {

class LightBuffer final {
  public:
    static constexpr auto BINDING{uint32_t{0}};

    LightBuffer();

    // Owns an OpenGL buffer, so it is never copied or moved.
    LightBuffer(const LightBuffer&) = delete;
    LightBuffer(LightBuffer&&) = delete;

    ~LightBuffer();

    auto operator=(const LightBuffer&) -> LightBuffer& = delete;
    auto operator=(LightBuffer&&) -> LightBuffer& = delete;

    auto upload(glm::vec3 ambient, std::span<const Light> lights) const -> void;

  private:
    uint32_t id{};
};

} // namespace light
