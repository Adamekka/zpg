#pragma once

#include <cmath>
#include <cstdint>

namespace transform {

struct PingPong final {
    // 0 -> length -> 0, then repeat.
    float t;
    // True on the way from 0 to length, false on the way back.
    bool forward;
};

[[nodiscard]] inline auto ping_pong(const float progress, const float length)
    -> PingPong {
    const auto passes{progress / length};
    const auto pass{std::floor(passes)};
    const auto fraction{passes - pass};
    const auto forward{static_cast<int64_t>(pass) % 2 == 0};
    return {
        .t = (forward ? fraction : 1.0f - fraction) * length, .forward = forward
    };
}

} // namespace transform
