#pragma once

#include "../scene/scene.hpp"
#include <vector>

namespace app {

class App final {
  public:
    App();
    ~App();

    auto run() -> void;

  private:
    GLFWwindow* window;
    std::vector<scene::Scene> scenes;
    size_t active_scene{0};

    auto on_key(int32_t key) -> void;
    auto on_click() -> void;
};

} // namespace app
