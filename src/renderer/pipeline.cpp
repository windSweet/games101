#include "games101/renderer/rasterizer.hpp"

#include <array>
#include <cmath>
#include <vector>

namespace games101 {
namespace {

struct ClipVertex {
    math::Vec4 position;
    VertexColor color;
};

// 每个平面的内侧满足 dot(plane, position) >= 0。
// 例如近平面为 z + w >= 0，远平面为 w - z >= 0。
const std::array<math::Vec4, 6> planes{{
    {0, 0, 1, 1}, {0, 0, -1, 1},
    {1, 0, 0, 1}, {-1, 0, 0, 1},
    {0, 1, 0, 1}, {0, -1, 0, 1}
}};

bool finite(const math::Vec4& p) {
    return std::isfinite(p.x) && std::isfinite(p.y)
        && std::isfinite(p.z) && std::isfinite(p.w);
}

ClipVertex intersection(const ClipVertex& a, const ClipVertex& b, float da, float db) {
    // 在齐次空间沿边求交。位置和未做透视除法的属性共用同一个 t。
    const double t = da / (static_cast<double>(da) - db);
    const auto mix = [t](float u, float v) {
        return static_cast<float>((1.0 - t) * u + t * v);
    };
    const auto& p = a.position;
    const auto& q = b.position;
    return {{mix(p.x, q.x), mix(p.y, q.y), mix(p.z, q.z), mix(p.w, q.w)},
            {mix(a.color.r, b.color.r), mix(a.color.g, b.color.g), mix(a.color.b, b.color.b)}};
}

// Sutherland-Hodgman：沿多边形依次访问每条边，保留交点和内侧的终点。
void clip_against_plane(const std::vector<ClipVertex>& input, const math::Vec4& plane,
                        std::vector<ClipVertex>& output) {
    output.clear();
    ClipVertex previous = input.back();
    float d0 = math::dot(plane, previous.position);
    for (const auto& current : input) {
        const float d1 = math::dot(plane, current.position);
        // 恰好在平面上的点会作为内侧顶点保留，无需再生成交点。
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0)) {
            output.push_back(intersection(previous, current, d0, d1));
        }
        if (d1 >= 0) output.push_back(current);
        previous = current;
        d0 = d1;
    }
}

ScreenVertex to_screen(const ClipVertex& v, int width, int height) {
    const auto& p = v.position;
    const float inverse_w = 1.0f / p.w;
    const float ndc_x = p.x * inverse_w;
    const float ndc_y = p.y * inverse_w;
    const float ndc_z = p.z * inverse_w;
    return {(ndc_x + 1.0f) * 0.5f * width, (ndc_y + 1.0f) * 0.5f * height,
            ndc_z, v.color, inverse_w};
}

} // namespace

bool draw_transformed_triangle(Framebuffer& frame,
                               Vertex a, Vertex b, Vertex c,
                               const math::Mat4& mvp) {
    // 1. 保留 w，允许部分顶点位于相机后方。
    std::vector<ClipVertex> polygon, scratch;
    polygon.reserve(9);
    scratch.reserve(9);
    for (const auto& v : {a, b, c}) {
        const math::Vec4 position = mvp * math::Vec4(v.position, 1.0f);
        if (!finite(position)) return false;
        polygon.push_back({position, v.color});
    }

    // 2. 逐平面裁剪凸多边形。每个平面最多新增一个顶点。
    for (const auto& plane : planes) {
        clip_against_plane(polygon, plane, scratch);
        if (scratch.size() < 3) return false;
        polygon.swap(scratch);
    }

    // 3. 裁剪完成才除以 w。齐次原点没有对应的屏幕坐标。
    for (const auto& v : polygon) {
        if (!finite(v.position) || v.position.w <= 0 || !std::isfinite(1.0f / v.position.w)) {
            return false;
        }
    }

    // 4. 三角扇：四边形 ABCD 拆成 ABC 和 ACD。
    const auto project = [&](const ClipVertex& v) {
        return to_screen(v, frame.width(), frame.height());
    };
    const ScreenVertex first = project(polygon[0]);
    ScreenVertex previous = project(polygon[1]);
    for (std::size_t i = 2; i < polygon.size(); ++i) {
        const ScreenVertex current = project(polygon[i]);
        draw_triangle(frame, first, previous, current);
        previous = current;
    }
    return true;
}

} // namespace games101
