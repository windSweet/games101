#include "games101/renderer/rasterizer.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace games101;
constexpr Color black{0, 0, 0}, red{255, 0, 0}, green{0, 255, 0}, blue{0, 0, 255};

bool same(Color a, Color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void interpolation() {
    Framebuffer frame(5, 4);
    const ScreenVertex a{0, 0, 0, red}, b{4, 0, 0, green}, c{0, 4, 0, blue};
    for (bool reverse : {false, true}) {
        frame.clear(black);
        if (reverse) draw_triangle(frame, a, c, b);
        else draw_triangle(frame, a, b, c);
        // (0.5, 0.5) 对应的重心坐标是 (3/4, 1/8, 1/8)。
        check(same(frame.data()[0], {191, 32, 32}), "RGB interpolation or winding");
        check(same(frame.data()[1], {128, 96, 32}), "second sample");
        check(same(frame.data()[3], black), "right edge must be excluded");
        check(same(frame.data()[4], black), "outside triangle");
    }
}

void shared_edge() {
    Framebuffer first(4, 4), second(4, 4);
    const ScreenVertex a{0, 0, 0, red}, b{4, 0, 0, red};
    const ScreenVertex c{4, 4, 0, red}, d{0, 4, 0, red};
    draw_triangle(first, a, b, c);
    draw_triangle(second, a, c, d);
    for (int i = 0; i < 16; ++i) {
        const bool one = same(first.data()[i], red);
        const bool two = same(second.data()[i], red);
        check(one != two, "shared edge must be covered exactly once");
    }
}

void depth() {
    Framebuffer frame(6, 3);
    const auto tilted = [&]() {
        draw_triangle(frame, {0, 0, -1, red}, {6, 0, 1, red}, {0, 3, -1, red});
    };
    const auto flat = [&]() {
        draw_triangle(frame, {0, 0, 0, blue}, {6, 0, 0, blue}, {0, 3, 0, blue});
    };
    for (bool reverse : {false, true}) {
        frame.clear(black);
        if (reverse) { flat(); tilted(); }
        else { tilted(); flat(); }
        check(same(frame.data()[1], red), "left must show the tilted triangle");
        check(same(frame.data()[3], blue), "right must show the flat triangle");
    }
}

void bounds() {
    Framebuffer frame(3, 2);
    draw_triangle(frame, {0, 0, 0, red}, {1, 1, 0, red}, {2, 2, 0, red});
    draw_triangle(frame, {-4, 0, 0, red}, {-1, 0, 0, red}, {-2, 2, 0, red});
    draw_triangle(frame, {0, 0, 0, red}, {3, 0, 0, red},
                  {0, std::numeric_limits<float>::infinity(), 0, red});
    for (int i = 0; i < 6; ++i) check(same(frame.data()[i], black), "invalid triangle");

    draw_triangle(frame, {-1, -1, 0, green}, {4, -1, 0, green}, {-1, 4, 0, green});
    check(same(frame.data()[0], green), "partial triangle");
    check(same(frame.data()[5], black), "outside partial triangle");
}
} // namespace

int main() {
    try {
        interpolation();
        shared_edge();
        depth();
        bounds();
        std::cout << "rasterizer tests passed\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
