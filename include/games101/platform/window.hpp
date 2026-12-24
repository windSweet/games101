#pragma once

struct GLFWwindow;

namespace games101 {

// 在主线程创建和使用。当前渲染器一次只管理一个窗口。
class Window {
public:
    struct FramebufferSize {
        int width;
        int height;
    };

    Window(int width, int height, const char* title);
    ~Window();

    // 两个对象不能同时负责销毁同一个窗口。
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool should_close() const;
    void poll_events();
    void swap_buffers();

    // 返回实际像素数。在高 DPI 屏幕上，它可能与窗口的逻辑尺寸不同。
    FramebufferSize framebuffer_size() const;

private:
    GLFWwindow* handle_ = nullptr;
};

} // namespace games101
