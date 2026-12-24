#include "games101/platform/window.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdexcept>

namespace games101 {
namespace {
// glfwTerminate() 会销毁所有 GLFW 窗口，因此只允许一个 Window 管理它。
bool window_alive = false;
}

Window::Window(int width, int height, const char* title) {
    if (window_alive) {
        throw std::logic_error("Only one Window can be open at a time");
    }
    if (width <= 0 || height <= 0 || !title) {
        throw std::invalid_argument("Window requires positive dimensions and a title");
    }
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    handle_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!handle_) {
        // 构造失败时不会调用析构函数，需要在这里释放 GLFW。
        glfwTerminate();
        throw std::runtime_error("Failed to create the GLFW window");
    }

    glfwMakeContextCurrent(handle_);
    glfwSwapInterval(1);
    window_alive = true;
}

Window::~Window() {
    glfwDestroyWindow(handle_);
    glfwTerminate();
    window_alive = false;
}

bool Window::should_close() const {
    return glfwWindowShouldClose(handle_) == GLFW_TRUE;
}

void Window::poll_events() {
    // 最小化期间等待事件，避免空转占用 CPU。
    const auto [width, height] = framebuffer_size();
    if (width == 0 || height == 0 || glfwGetWindowAttrib(handle_, GLFW_ICONIFIED)) {
        glfwWaitEvents();
    } else {
        glfwPollEvents();
    }
    if (glfwGetKey(handle_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(handle_, GLFW_TRUE);
    }
}

void Window::swap_buffers() {
    glfwSwapBuffers(handle_);
}

Window::FramebufferSize Window::framebuffer_size() const {
    FramebufferSize size{};
    glfwGetFramebufferSize(handle_, &size.width, &size.height);
    return size;
}

} // namespace games101
