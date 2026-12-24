#include "games101/platform/window.hpp"
#include "games101/renderer/framebuffer.hpp"
#include "games101/renderer/rasterizer.hpp"
#include "games101/math/transform.hpp"

#include <algorithm>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>

#include <exception>
#include <iostream>

namespace {

// 一个三维三角形经过 Model、View、Projection 和视口变换后进入光栅化器。
void draw_scene(games101::Framebuffer& frame) {
    using namespace games101::math;
    const float aspect = static_cast<float>(frame.width()) / frame.height();
    const auto now = std::chrono::steady_clock::now();
    static const auto start = now;
    const float seconds = std::chrono::duration<float>(now - start).count();

    const Mat4 model = rotation_y(seconds * 0.9f);
    const Mat4 view = look_at({0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
    const Mat4 projection = perspective(radians(60.0f), aspect, 0.1f, 100.0f);
    const Mat4 mvp = projection * view * model;

    frame.clear({13, 19, 37});
    games101::draw_transformed_triangle(frame,
        {{-0.9f, -0.75f, 0.0f}, {255, 70, 110}},
        {{ 0.9f, -0.75f, 0.0f}, {255, 140, 45}},
        {{ 0.0f,  0.9f, 0.0f}, {255, 235, 110}},
        mvp);
}

// CPU 已经确定每个像素的颜色，OpenGL 只负责把数据送到窗口后缓冲区。
void present(const games101::Framebuffer& frame) {
    static_assert(sizeof(games101::Color) == 3, "Expected packed RGB pixels");
    glViewport(0, 0, frame.width(), frame.height());
    glRasterPos2f(-1.0f, -1.0f);
    // 每个像素占 3 字节，行尾没有额外的 4 字节对齐填充。
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glDrawPixels(frame.width(), frame.height(), GL_RGB, GL_UNSIGNED_BYTE, frame.data());
}

} // namespace

int main() {
    try {
        games101::Window window(800, 600, "GAMES101");
        games101::Framebuffer frame(800, 600);

        while (!window.should_close()) {
            window.poll_events();
            const auto [width, height] = window.framebuffer_size();
            if (width == 0 || height == 0) continue;

            frame.resize(width, height);
            draw_scene(frame);

            present(frame);
            window.swap_buffers();
        }
    } catch (const std::exception& error) {
        std::cerr << "Renderer: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
