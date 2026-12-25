#include "games101/renderer/rasterizer.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace games101 {

VertexColor::VertexColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
VertexColor::VertexColor(Color color) : r(color.r), g(color.g), b(color.b) {}

namespace {

// 二维叉积 AB × AP：正值表示 P 在有向边 AB 左侧，绝对值是三角形面积的两倍。
double edge(const ScreenVertex& a, const ScreenVertex& b, double x, double y) {
    const double dx = static_cast<double>(b.x) - a.x;
    const double dy = static_cast<double>(b.y) - a.y;
    return dx * (y - a.y) - dy * (x - a.x);
}

// 逆时针三角形、y 轴朝上：只包含左边和顶边，避免共享边被画两次。
bool is_top_left(const ScreenVertex& a, const ScreenVertex& b) {
    return b.y < a.y || (b.y == a.y && b.x < a.x);
}

bool inside(double value, bool include_edge) {
    return value > 0 || (value == 0 && include_edge);
}

bool finite(const ScreenVertex& v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z)
        && std::isfinite(v.inverse_w) && v.inverse_w > 0
        && std::isfinite(v.color.r) && std::isfinite(v.color.g) && std::isfinite(v.color.b);
}

} // namespace

void draw_triangle(Framebuffer& frame, ScreenVertex a, ScreenVertex b, ScreenVertex c) {
    if (!finite(a) || !finite(b) || !finite(c)) return;

    // 1. 统一为逆时针，跳过共线或重合的顶点。
    double area = edge(a, b, c.x, c.y);
    if (area == 0) return;
    if (area < 0) {
        std::swap(b, c);
        area = -area;
    }

    // 2. 只遍历包围盒与画面的交集。先限制范围，再转成整数。
    const auto bound = [](double value, int limit) {
        return static_cast<int>(std::clamp(value, 0.0, static_cast<double>(limit)));
    };
    const int x0 = bound(std::floor(std::min({a.x, b.x, c.x})), frame.width());
    const int x1 = bound(std::ceil(std::max({a.x, b.x, c.x})), frame.width());
    const int y0 = bound(std::floor(std::min({a.y, b.y, c.y})), frame.height());
    const int y1 = bound(std::ceil(std::max({a.y, b.y, c.y})), frame.height());

    const bool include_bc = is_top_left(b, c);
    const bool include_ca = is_top_left(c, a);
    const bool include_ab = is_top_left(a, b);
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            // 3. 像素中心必须位于三条边的内侧。
            const double px = x + 0.5, py = y + 0.5;
            const double wa = edge(b, c, px, py);
            const double wb = edge(c, a, px, py);
            const double wc = edge(a, b, px, py);
            if (!inside(wa, include_bc) || !inside(wb, include_ca) || !inside(wc, include_ab)) {
                continue;
            }

            // 4. 顶点深度已经是 z_clip / w，在屏幕空间直接线性插值。
            const double alpha = wa / area, beta = wb / area, gamma = wc / area;
            const float z = static_cast<float>(alpha * a.z + beta * b.z + gamma * c.z);

            // 5. 颜色需要透视校正：先插值 color / w 和 1 / w，再相除。
            const double qa = alpha * a.inverse_w;
            const double qb = beta * b.inverse_w;
            const double qc = gamma * c.inverse_w;
            const double q = qa + qb + qc;
            const auto channel = [=](double u, double v, double w) {
                const double value = (qa * u + qb * v + qc * w) / q;
                return static_cast<std::uint8_t>(std::clamp(value, 0.0, 255.0) + 0.5);
            };
            const Color color{channel(a.color.r, b.color.r, c.color.r),
                              channel(a.color.g, b.color.g, c.color.g),
                              channel(a.color.b, b.color.b, c.color.b)};
            frame.set_pixel_if_closer(x, y, z, color);
        }
    }
}

} // namespace games101
