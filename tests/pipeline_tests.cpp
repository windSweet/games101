#include "games101/renderer/rasterizer.hpp"
#include "games101/math/transform.hpp"

#include <cmath>
#include <iostream>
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
        reject_behind_camera();
        std::cout << "pipeline tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
