#include "games101/renderer/rasterizer.hpp"

#include <cmath>

namespace games101 {
namespace {

bool transform_vertex(const Vertex& input, const math::Mat4& mvp,
                      int width, int height, ScreenVertex& output) {
    const math::Vec4 clip = mvp * math::Vec4(input.position, 1.0f);
    if (!std::isfinite(clip.x) || !std::isfinite(clip.y) ||
        !std::isfinite(clip.z) || !std::isfinite(clip.w) || clip.w <= 1e-6f) {
        return false;
    }

    const float inverse_w = 1.0f / clip.w;
    const float ndc_x = clip.x * inverse_w;
    const float ndc_y = clip.y * inverse_w;
    const float ndc_z = clip.z * inverse_w;
    if (!std::isfinite(ndc_x) || !std::isfinite(ndc_y) || !std::isfinite(ndc_z)) {
        return false;
    }

    // 帧缓冲区原点在左下角，正好与 NDC 的 y 方向一致。
    output.x = (ndc_x + 1.0f) * 0.5f * static_cast<float>(width);
    output.y = (ndc_y + 1.0f) * 0.5f * static_cast<float>(height);
    output.z = ndc_z;
    output.color = input.color;
    return std::isfinite(output.x) && std::isfinite(output.y) && std::isfinite(output.z);
}

} // namespace

bool draw_transformed_triangle(Framebuffer& frame,
                               Vertex a, Vertex b, Vertex c,
                               const math::Mat4& mvp) {
    ScreenVertex screen_a{}, screen_b{}, screen_c{};
    if (!transform_vertex(a, mvp, frame.width(), frame.height(), screen_a) ||
        !transform_vertex(b, mvp, frame.width(), frame.height(), screen_b) ||
        !transform_vertex(c, mvp, frame.width(), frame.height(), screen_c)) {
        return false;
    }
    draw_triangle(frame, screen_a, screen_b, screen_c);
    return true;
}

} // namespace games101
