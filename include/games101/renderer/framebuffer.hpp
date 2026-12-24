#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace games101 {

struct Color {
    std::uint8_t r, g, b;
};

class Framebuffer {
public:
    Framebuffer(int width, int height);

    int width() const;
    int height() const;
    const Color* data() const;

    // 尺寸变化时重新分配并清空两个缓冲区。
    void resize(int width, int height);
    void clear(Color background);

    // 原点在左下角。越界写入返回 false，不修改缓冲区。
    bool set_pixel(int x, int y, Color color);

    // 深度越小越近。只有通过深度测试才同时写入颜色和深度。
    bool set_pixel_if_closer(int x, int y, float depth, Color color);

private:
    bool contains(int x, int y) const;
    std::size_t index(int x, int y) const;

    int width_ = 0;
    int height_ = 0;
    std::vector<Color> colors_;
    std::vector<float> depths_;
};

} // namespace games101
