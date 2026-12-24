#include "games101/platform/window.hpp"
#include "games101/renderer/framebuffer.hpp"
#include "games101/renderer/rasterizer.hpp"

#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>

#include <exception>
#include <iostream>

namespace {

// 两个三角形的深度沿相反方向变化，重叠区域内能看到遮挡关系反转。
void draw_scene(games101::Framebuffer& frame) {
    const float cx = frame.width() * 0.5f;
    const float cy = frame.height() * 0.5f;
    const float scale = (std::min)(frame.width() / 1.30f, static_cast<float>(frame.height()));
    const auto vertex = [=](float x, float y, float z, games101::Color color) {
        return games101::ScreenVertex{cx + x * scale, cy + y * scale, z, color};
    };

    frame.clear({13, 19, 37});
    games101::draw_triangle(frame,
        vertex(-0.55f, -0.24f, -0.7f, {255,  59, 110}),
        vertex( 0.36f, -0.34f,  0.6f, {255, 107,  42}),
        vertex(-0.12f,  0.42f,  0.0f, {255, 233, 110}));

    games101::draw_triangle(frame,
        vertex(-0.37f,  0.21f,  0.6f, { 55, 119, 255}),
        vertex( 0.16f, -0.42f, -0.1f, {113,  61, 244}),
        vertex( 0.55f,  0.32f, -0.7f, { 40, 255, 216}));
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
