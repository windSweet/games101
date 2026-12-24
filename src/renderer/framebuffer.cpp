#include "games101/renderer/framebuffer.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace games101 {
namespace {
constexpr float empty_depth = std::numeric_limits<float>::infinity();
}

Framebuffer::Framebuffer(int width, int height) {
    resize(width, height);
}

int Framebuffer::width() const { return width_; }
int Framebuffer::height() const { return height_; }
const Color* Framebuffer::data() const { return colors_.data(); }

void Framebuffer::resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Framebuffer dimensions must be positive");
    }
    if (width == width_ && height == height_) {
        return;
    }

    const auto w = static_cast<std::size_t>(width);
    const auto h = static_cast<std::size_t>(height);
    if (w > std::min(colors_.max_size(), depths_.max_size()) / h) {
        throw std::length_error("Framebuffer dimensions are too large");
    }

    // 两次分配都成功后再替换旧数据，避免颜色和深度的尺寸不一致。
    std::vector<Color> colors(w * h, Color{0, 0, 0});
    std::vector<float> depths(w * h, empty_depth);
    colors_.swap(colors);
    depths_.swap(depths);
    width_ = width;
    height_ = height;
}

void Framebuffer::clear(Color background) {
    std::fill(colors_.begin(), colors_.end(), background);
    std::fill(depths_.begin(), depths_.end(), empty_depth);
}

bool Framebuffer::contains(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

std::size_t Framebuffer::index(int x, int y) const {
    // 先跳过 y 行，再向右走 x 个像素。
    return static_cast<std::size_t>(y) * width_ + x;
}

bool Framebuffer::set_pixel(int x, int y, Color color) {
    if (!contains(x, y)) return false;
    colors_[index(x, y)] = color;
    return true;
}

bool Framebuffer::set_pixel_if_closer(int x, int y, float depth, Color color) {
    if (!contains(x, y) || !std::isfinite(depth)) return false;

    const auto i = index(x, y);
    if (depth >= depths_[i]) return false;
    depths_[i] = depth;
    colors_[i] = color;
    return true;
}

} // namespace games101
