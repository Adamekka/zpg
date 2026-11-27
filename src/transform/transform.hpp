#pragma once

#include "bezier_move.hpp"
#include "leaf.hpp"
#include "line_move.hpp"
#include "rotate.hpp"
#include "scale.hpp"
#include "spin.hpp"
#include "translate.hpp"
#include <memory>
#include <variant>
#include <vector>

namespace transform {

class Transform;

using Node = std::variant<
    Translate,
    Rotate,
    Scale,
    Spin,
    LineMove,
    BezierMove,
    std::shared_ptr<const Transform>>;

class Transform final {
  public:
    // Identity transform
    Transform() = default;

    // The last child is applied to the vertex first.
    explicit Transform(std::vector<Node> children)
        : children{std::move(children)} {}

    // Scales, then rotates, then translates.
    Transform(
        const glm::vec3 position,
        const glm::vec3 rotation,
        const glm::vec3 scale
    )
        : children{Translate{position}, Rotate{rotation}, Scale{scale}} {}

    [[nodiscard]] auto matrix(const float time) const -> glm::mat4 {
        auto result{glm::mat4{1.0f}};
        for (const auto& child : this->children) {
            result *= std::visit(
                [time]<typename T>(const T& node) -> glm::mat4 {
                    if constexpr (
                        std::same_as<T, std::shared_ptr<const Transform>>
                    ) {
                        return node->matrix(time);
                    } else {
                        static_assert(Leaf<T>);
                        return node.matrix(time);
                    }
                },
                child
            );
        }
        return result;
    }

    // a * b applies b first, then a.
    [[nodiscard]] auto operator*(const Transform& other) const -> Transform {
        return Transform{std::vector<Node>{
            std::make_shared<const Transform>(*this),
            std::make_shared<const Transform>(other)
        }};
    }

  private:
    std::vector<Node> children;
};

} // namespace transform
