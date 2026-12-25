#pragma once

#include "games101/renderer/framebuffer.hpp"
#include "games101/math/mat4.hpp"

namespace games101 {

// 裁剪交点的颜色通常有小数，只在写入帧缓冲区时转为 8 位。
struct VertexColor {
    float r, g, b;
    VertexColor() = default;
    VertexColor(float red, float green, float blue);
    VertexColor(Color color);
};

// 屏幕坐标的原点在左下角，x、y 以像素为单位。z 越小越靠近相机。
struct ScreenVertex {
    float x, y, z;
    VertexColor color;
    float inverse_w = 1.0f; // 直接绘制二维三角形时，默认使用仿射插值。
};

// 模型空间中的顶点。颜色暂时作为顶点属性进行插值。
struct Vertex {
    math::Vec3 position;
    Color color;
    math::Vec2 uv{};
    math::Vec3 normal{};
};

// 以像素中心为采样点，支持顺时针和逆时针的顶点顺序。
void draw_triangle(Framebuffer& frame, ScreenVertex a, ScreenVertex b, ScreenVertex c);

// MVP 变换后先裁剪，再进行透视除法和视口变换。
// 返回 true 表示已提交给光栅化器，不保证有像素通过深度测试。
bool draw_transformed_triangle(Framebuffer& frame,
                               Vertex a, Vertex b, Vertex c,
                               const math::Mat4& mvp);

} // namespace games101
