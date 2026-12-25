#include "games101/renderer/rasterizer.hpp"
#include "games101/math/transform.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace games101;
using namespace games101::math;

namespace {
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void projection() {
    Framebuffer frame(800, 600);
    const Mat4 mvp = perspective(radians(90.0f), 4.0f / 3.0f, 1.0f, 10.0f);
    frame.clear({0, 0, 0});
    const bool drawn = draw_transformed_triangle(
        frame,
        {{-1.0f, -1.0f, -3.0f}, {255, 0, 0}},
        {{ 1.0f, -1.0f, -3.0f}, {0, 255, 0}},
        {{ 0.0f,  1.0f, -3.0f}, {0, 0, 255}},
        mvp);
    check(drawn, "visible triangle was rejected");
    check(frame.data()[300 * 800 + 400].r > 0, "projected triangle missed the center");
}

void viewport_and_depth() {
    Framebuffer frame(100, 100);
    frame.clear({0, 0, 0});
    draw_transformed_triangle(frame,
        {{-0.5f, -0.5f, 0.5f}, {255, 0, 0}},
        {{ 0.5f, -0.5f, 0.5f}, {255, 0, 0}},
        {{ 0.0f,  0.5f, 0.5f}, {255, 0, 0}}, Mat4::identity());
    const Color center = frame.data()[50 * 100 + 50];
    check(center.r == 255, "NDC to viewport mapping is wrong");
}

void clip_to_quad() {
    // z = -1 的交线位于 y = 0。上半部分被裁掉，下半部分成为梯形。
    Framebuffer frame(8, 8);
    const Vertex a{{-1, -1, 0}, {240, 0, 0}}, b{{1, -1, 0}, {0, 240, 0}};
    const Vertex c{{0, 1, -2}, {0, 0, 240}};
    for (bool reversed : {false, true}) {
        frame.clear({0, 0, 0});
        const bool submitted = draw_transformed_triangle(
            frame, reversed ? b : a, reversed ? a : b, c, Mat4::identity());
        check(submitted, "near clipping lost the polygon");
        for (int y = 0; y < 8; ++y) {
            for (int x = 0; x < 8; ++x) {
                const float px = x + 0.5f, py = y + 0.5f;
                const bool inside = py < 4 && px > py / 2 && px < 8 - py / 2;
                const Color pixel = frame.data()[8 * y + x];
                check((pixel.r + pixel.g + pixel.b > 0) == inside, "clipped quad coverage");
                if (inside) check(pixel.b == py * 30, "clipped color discontinuity");
            }
        }
    }
}

void clip_planes() {
    Framebuffer frame(8, 8);
    const Vertex a{{-0.5f, -0.5f, 0}, {255, 0, 0}};
    const Vertex b{{ 0.5f, -0.5f, 0}, {255, 0, 0}};
    const Vertex c{{ 0, 0.5f, 0}, {255, 0, 0}};
    for (Vec3 offset : {Vec3{-2,0,0}, Vec3{2,0,0}, Vec3{0,-2,0},
                        Vec3{0,2,0}, Vec3{0,0,-2}, Vec3{0,0,2}}) {
        check(!draw_transformed_triangle(frame, a, b, c, translation(offset)),
              "fully outside triangle submitted");
    }
    Vertex invalid = c;
    invalid.position.y = std::numeric_limits<float>::quiet_NaN();
    check(!draw_transformed_triangle(frame, a, b, invalid, Mat4::identity()), "NaN accepted");
    for (int i = 0; i < 64; ++i) check(frame.data()[i].r == 0, "outside pixel written");

    // 三个顶点都在屏幕外，但整个窗口在三角形内。
    check(draw_transformed_triangle(frame, {{-4,-2,0}, {255,0,0}},
        {{4,-2,0}, {255,0,0}}, {{0,4,0}, {255,0,0}}, Mat4::identity()), "large triangle");
    for (int i = 0; i < 64; ++i) check(frame.data()[i].r == 255, "side clipping left a hole");

    frame.clear({0,0,0});
    check(draw_transformed_triangle(frame, {{-1,-1,2}, {255,0,0}},
        {{1,-1,2}, {255,0,0}}, {{0,1,0}, {255,0,0}}, Mat4::identity()), "far clipping");
    check(frame.data()[3].r == 0 && frame.data()[5 * 8 + 3].r == 255, "wrong far region");
}

void crossing_camera() {
    Framebuffer frame(32, 32);
    const Mat4 p = perspective(radians(90), 1, 1, 3);
    check(draw_transformed_triangle(frame, {{-1,-1,-2}, {255,0,0}},
        {{1,-1,-2}, {255,0,0}}, {{0,2,1}, {255,0,0}}, p), "one vertex behind eye");
    check(frame.data()[12 * 32 + 16].r == 255 && frame.data()[19 * 32 + 16].r == 0,
          "wrong visible region across eye plane");
    frame.clear({0,0,0});
    check(draw_transformed_triangle(frame, {{-1,-1,1}, {255,0,0}},
        {{1,-1,1}, {255,0,0}}, {{0,0.8f,-2}, {255,0,0}}, p), "two vertices behind eye");
    check(frame.data()[20 * 32 + 16].r == 255, "visible tip was lost");
}

void perspective_color_and_depth() {
    Framebuffer frame(4, 4);
    // 构造 clip = (x, y, -1, -z)，三个顶点的 w 分别为 1、2、4。
    Mat4 m;
    m(0,0) = m(1,1) = 1;
    m(2,3) = m(3,2) = -1;
    draw_transformed_triangle(frame, {{-1,-1,-1}, {255,0,0}},
        {{2,-2,-2}, {0,255,0}}, {{-4,4,-4}, {0,0,255}}, m);
    // 像素 (0,0) 中心的屏幕权重为 (6,1,1)/8，校正后为 (24,2,1)/27。
    const Color pixel = frame.data()[0];
    check(pixel.r == 227 && pixel.g == 19 && pixel.b == 9, "incorrect 1/w weights");
    // NDC 深度仍是 -27/32，对它再次进行透视校正会导致错误的遮挡。
    check(!frame.set_pixel_if_closer(0, 0, -0.84f, {}), "depth too far");
    check(frame.set_pixel_if_closer(0, 0, -0.85f, {}), "depth too close");
}

void reject_behind_camera() {
    Framebuffer frame(20, 20);
    frame.clear({7, 8, 9});
    const Mat4 projection = perspective(radians(90.0f), 1.0f, 0.1f, 10.0f);
    const bool drawn = draw_transformed_triangle(frame,
        {{-0.5f, -0.5f, 1.0f}, {255, 0, 0}},
        {{ 0.5f, -0.5f, 1.0f}, {255, 0, 0}},
        {{ 0.0f,  0.5f, 1.0f}, {255, 0, 0}}, projection);
    check(!drawn, "triangle behind the camera was accepted");
    check(frame.data()[0].r == 7 && frame.data()[0].g == 8 && frame.data()[0].b == 9,
          "rejected triangle changed the framebuffer");
}
} // namespace

int main() {
    try {
        projection();
        viewport_and_depth();
        clip_to_quad();
        clip_planes();
        crossing_camera();
        perspective_color_and_depth();
        reject_behind_camera();
        std::cout << "pipeline tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
