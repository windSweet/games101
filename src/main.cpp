#include "games101/platform/window.hpp"
#include "games101/renderer/framebuffer.hpp"
#include "games101/renderer/rasterizer.hpp"
#include "games101/renderer/mesh_renderer.hpp"
#include "games101/renderer/obj_loader.hpp"
#include "games101/math/transform.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include <GL/gl.h>

#include <exception>
#include <iostream>

namespace {

struct Scene {
    games101::Mesh mesh;
    games101::math::Mat4 fit = games101::math::Mat4::identity();
    bool clip_demo = false;
    std::string title = "GAMES101 - Triangle";
};

// 将包围盒中心移到原点，再把最远的顶点缩放到半径 1.2 的球上。
games101::math::Mat4 fit_model(const games101::Mesh& mesh) {
    using namespace games101::math;
    Vec3 lo = mesh.vertices.front().position, hi = lo;
    for (const auto& vertex : mesh.vertices) {
        const Vec3 p = vertex.position;
        lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
        hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }
    const Vec3 center = lo * 0.5f + hi * 0.5f;
    float radius = 0;
    for (const auto& vertex : mesh.vertices) {
        const Vec3 d = vertex.position - center;
        radius = std::max(radius, std::hypot(d.x, d.y, d.z));
    }
    if (radius == 0 || !std::isfinite(radius) || !std::isfinite(1.2f / radius)) {
        throw std::runtime_error("Cannot fit this model to the view");
    }
    const float scale = 1.2f / radius;
    return scaling({scale, scale, scale}) * translation(-center);
}

Scene load_scene(int argc, char** argv) {
    Scene scene;
    const std::string_view option = argc > 1 ? argv[1] : "";
    if (argc == 2 && option == "--triangle") return scene;
    if (argc == 2 && option == "--clip-demo") {
        scene.clip_demo = true;
        scene.title = "GAMES101 - Near clipping";
        return scene;
    }

    std::filesystem::path path;
    if (argc == 1) {
        path = std::filesystem::absolute(argv[0]).parent_path() / "assets" / "cube.obj";
    } else if (argc == 3 && option == "--obj") {
        path = argv[2];
    } else {
        throw std::invalid_argument("Usage: renderer [--obj PATH | --triangle | --clip-demo]");
    }
    scene.mesh = games101::load_obj_file(path.string());
    scene.fit = fit_model(scene.mesh);
    const auto name = path.filename().u8string();
    scene.title = "GAMES101 - " + std::string(name.begin(), name.end()) + " - "
                + std::to_string(scene.mesh.triangles.size()) + " triangles";
    return scene;
}

void draw_scene(games101::Framebuffer& frame, float angle, const Scene& scene) {
    using namespace games101::math;
    const float aspect = static_cast<float>(frame.width()) / frame.height();
    const Mat4 view = look_at({0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
    frame.clear({13, 19, 37});
    if (!scene.mesh.empty()) {
        // 模型到相机的深度在 [1.8, 4.2] 内，收紧裁剪范围能提高深度精度。
        const Mat4 projection = perspective(radians(60.0f), aspect, 1.5f, 4.5f);
        // 竖屏时按较窄的水平方向缩小模型，避免旋转时被左右边界切掉。
        const float s = std::min(1.0f, aspect);
        const Mat4 model = rotation_x(radians(28)) * rotation_y(angle + radians(35))
                         * scaling({s, s, s}) * scene.fit;
        games101::draw_mesh(frame, scene.mesh, projection * view * model,
                            games101::MeshColor::FaceDirection);
        return;
    }

    // 裁剪演示将近平面移到三角形附近，旋转时会切掉靠近相机的一角。
    const float near_plane = scene.clip_demo ? 2.75f : 0.1f;
    const Mat4 projection = perspective(radians(60.0f), aspect, near_plane, 100.0f);
    const Mat4 mvp = projection * view * rotation_y(angle);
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

int main(int argc, char** argv) {
    try {
        const Scene scene = load_scene(argc, argv);
        games101::Window window(800, 600, scene.title.c_str());
        games101::Framebuffer frame(800, 600);
        const auto start = std::chrono::steady_clock::now();

        while (!window.should_close()) {
            window.poll_events();
            const auto [width, height] = window.framebuffer_size();
            if (width == 0 || height == 0) continue;

            frame.resize(width, height);
            const auto elapsed = std::chrono::steady_clock::now() - start;
            const float seconds = std::chrono::duration<float>(elapsed).count();
            draw_scene(frame, seconds * 0.9f, scene);

            present(frame);
            window.swap_buffers();
        }
    } catch (const std::exception& error) {
        std::cerr << "Renderer: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
