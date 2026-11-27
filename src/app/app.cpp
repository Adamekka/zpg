#include "app.hpp"
#include "../core/assert.hpp"
#include "../scene/scenes/scenes.hpp"
#include <array>
#include <format>

namespace app {

App::App() {
    core::assert_eq(glfwInit(), GLFW_TRUE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    // Picking needs an 8-bit stencil buffer.
    glfwWindowHint(GLFW_STENCIL_BITS, 8);
    glfwWindowHint(GLFW_SAMPLES, 4);

    this->window = glfwCreateWindow(1280, 800, "ZPG", nullptr, nullptr);
    core::assert_ne(this->window, nullptr);
    glfwMakeContextCurrent(this->window);
    glfwSwapInterval(1);
    core::assert_ne(gladLoadGL(glfwGetProcAddress), 0);

    glEnable(GL_DEPTH_TEST);

    glfwSetWindowUserPointer(this->window, this);
    glfwSetKeyCallback(
        this->window,
        [](GLFWwindow* const window,
           const int32_t key,
           [[maybe_unused]] const int32_t scancode,
           const int32_t action,
           [[maybe_unused]] const int32_t modifiers) {
            if (action == GLFW_PRESS) {
                static_cast<App*>(glfwGetWindowUserPointer(window))
                    ->on_key(key);
            }
        }
    );
    glfwSetMouseButtonCallback(
        this->window,
        [](GLFWwindow* const window,
           const int32_t button,
           const int32_t action,
           [[maybe_unused]] const int32_t modifiers) {
            if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
                static_cast<App*>(glfwGetWindowUserPointer(window))->on_click();
            }
        }
    );

    // 1
    this->scenes.emplace_back(scene::scenes::triangle());
    // 2
    this->scenes.emplace_back(scene::scenes::lighting());
    // 3
    this->scenes.emplace_back(scene::scenes::solar_system());
    // 4
    this->scenes.emplace_back(scene::scenes::forest());
    // 5
    this->scenes.emplace_back(scene::scenes::classroom());
    // 6
    this->scenes.emplace_back(scene::scenes::bezier());
}

App::~App() {
    // Scenes delete OpenGL objects, so they go before the context.
    this->scenes.clear();
    // Also destroys the window.
    glfwTerminate();
}

auto App::on_key(const int32_t key) -> void {
    auto& scene{this->scenes[this->active_scene]};
    if (key >= GLFW_KEY_1
        && key < GLFW_KEY_1 + static_cast<int32_t>(this->scenes.size())) {
        this->active_scene = static_cast<size_t>(key - GLFW_KEY_1);
        return;
    }
    switch (key) {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(this->window, GLFW_TRUE);
            break;
        case GLFW_KEY_F: scene.flashlight_on = !scene.flashlight_on; break;
        case GLFW_KEY_G:
            scene.flashlight_smooth_edge = !scene.flashlight_smooth_edge;
            break;
        case GLFW_KEY_P: scene.set_mode(scene::Scene::Mode::Select); break;
        case GLFW_KEY_I: scene.set_mode(scene::Scene::Mode::Place); break;
        case GLFW_KEY_M: scene.set_mode(scene::Scene::Mode::Path); break;
        default: break;
    }
}

auto App::on_click() -> void {
    auto& scene{this->scenes[this->active_scene]};
    auto cursor_x{0.0};
    auto cursor_y{0.0};
    auto window_width{int32_t{}};
    auto window_height{int32_t{}};
    auto framebuffer_width{int32_t{}};
    auto framebuffer_height{int32_t{}};
    glfwGetCursorPos(this->window, &cursor_x, &cursor_y);
    glfwGetWindowSize(this->window, &window_width, &window_height);
    glfwGetFramebufferSize(
        this->window, &framebuffer_width, &framebuffer_height
    );
    // GLFW measures the cursor from the top left in window points; OpenGL
    // counts framebuffer pixels from the bottom left. They differ on high-DPI
    // (Retina) screens.
    const auto x{
        static_cast<int32_t>(cursor_x * framebuffer_width / window_width)
    };
    const auto y{
        framebuffer_height - 1
        - static_cast<int32_t>(cursor_y * framebuffer_height / window_height)
    };
    const auto time{static_cast<float>(glfwGetTime())};
    scene.click(x, y, time);
}

auto App::run() -> void {
    auto previous_time{static_cast<float>(glfwGetTime())};
    auto previous_cursor{std::array<double, 2>{}};
    glfwGetCursorPos(this->window, &previous_cursor[0], &previous_cursor[1]);

    while (glfwWindowShouldClose(this->window) == GLFW_FALSE) {
        glfwPollEvents();
        const auto time{static_cast<float>(glfwGetTime())};
        const auto delta{time - previous_time};
        previous_time = time;
        auto& scene{this->scenes[this->active_scene]};

        // Looking around
        auto cursor{std::array<double, 2>{}};
        glfwGetCursorPos(this->window, &cursor[0], &cursor[1]);
        if (glfwGetMouseButton(this->window, GLFW_MOUSE_BUTTON_RIGHT)
            == GLFW_PRESS) {
            constexpr auto SENSITIVITY{0.003f};
            scene.camera.rotate(
                static_cast<float>(cursor[0] - previous_cursor[0])
                    * SENSITIVITY,
                static_cast<float>(previous_cursor[1] - cursor[1]) * SENSITIVITY
            );
        }
        previous_cursor = cursor;

        // Movement
        const auto pressed{[this](const int32_t key) {
            return glfwGetKey(this->window, key) == GLFW_PRESS ? 1.0f : 0.0f;
        }};
        const auto distance{5.0f * delta};
        scene.camera.move(
            (pressed(GLFW_KEY_W) - pressed(GLFW_KEY_S)) * distance,
            (pressed(GLFW_KEY_D) - pressed(GLFW_KEY_A)) * distance
        );

        // The scene is passed in rather than captured, because scenes move
        // (returned by value, stored in a vector) and a capture would dangle.
        scene.on_update(scene, time, delta);

        // Draw
        auto width{int32_t{}};
        auto height{int32_t{}};
        glfwGetFramebufferSize(this->window, &width, &height);
        // A minimized window has no area to draw into.
        if (width > 0 && height > 0) {
            // Follow the window size
            glViewport(0, 0, width, height);
            scene.camera.set_aspect_ratio(
                static_cast<float>(width) / static_cast<float>(height)
            );
            scene.draw(time);
        }
        glfwSetWindowTitle(
            this->window,
            std::format(
                "ZPG | {} {} | {} | WASD + right mouse: move | P select, I "
                "place, M path | F flashlight, G edge",
                this->active_scene + 1,
                scene.name,
                scene.status
            )
                .c_str()
        );
        glfwSwapBuffers(this->window);
    }
}

} // namespace app
