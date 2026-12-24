#include "games101/renderer/framebuffer.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

using games101::Color;
using games101::Framebuffer;

namespace {
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

bool same(Color a, Color b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}
}

int main() {
    try {
        constexpr Color blue{25, 51, 89};
        constexpr Color red{255, 0, 0};
        Framebuffer frame(5, 3);
        frame.clear(blue);
        check(frame.set_pixel(2, 1, red), "center write");
        for (int i = 0; i < 15; ++i) {
            check(same(frame.data()[i], i == 7 ? red : blue), "row-major layout");
        }
        check(!frame.set_pixel(-1, 1, red) && !frame.set_pixel(5, 0, red)
              && !frame.set_pixel(0, -1, red) && !frame.set_pixel(0, 3, red),
              "out-of-bounds writes");
        check(same(frame.data()[4], blue) && same(frame.data()[5], blue), "row edges");

        check(frame.set_pixel_if_closer(4, 2, 0.6f, red), "initial depth");
        check(!frame.set_pixel_if_closer(4, 2, 0.8f, blue), "farther depth");
        check(!frame.set_pixel_if_closer(4, 2, 0.6f, blue), "equal depth");
        check(same(frame.data()[14], red), "rejected color");
        check(frame.set_pixel_if_closer(4, 2, -0.2f, blue), "nearer depth");
        check(same(frame.data()[14], blue), "accepted color");
        check(!frame.set_pixel_if_closer(0, 0, std::numeric_limits<float>::quiet_NaN(), red),
              "invalid depth");
        check(!frame.set_pixel_if_closer(5, 0, 0, red), "out-of-bounds depth");
        frame.clear(blue);
        check(frame.set_pixel_if_closer(4, 2, 1.0f, red), "clear resets depth");
        frame.resize(5, 3);
        check(same(frame.data()[14], red), "same size preserves pixels");
        frame.resize(3, 5);
        check(frame.width() == 3 && frame.height() == 5, "resize dimensions");
        check(same(frame.data()[14], {0, 0, 0}), "resize clears color");
        check(frame.set_pixel_if_closer(2, 4, 1.0f, red), "resize resets depth");
        try {
            frame.resize(0, 1);
            check(false, "zero width accepted");
        } catch (const std::invalid_argument&) {
            check(frame.width() == 3 && same(frame.data()[14], red), "invalid resize");
        }
        std::cout << "framebuffer tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
