#pragma once

#include "games101/renderer/framebuffer.hpp"
#include "games101/math/mat4.hpp"

namespace games101 {

// 屏幕坐标的原点在左下角，x、y 以像素为单位。z 越小越靠近相机。
struct ScreenVertex {
    float x, y, z;
    Color color;
};

// 模型空间中的顶点。颜色暂时作为顶点属性进行插值。
struct Vertex {
    math::Vec3 position;
    Color color;
};

// 以像素中心为采样点，支持顺时针和逆时针的顶点顺序。
void draw_triangle(Framebuffer& frame, ScreenVertex a, ScreenVertex b, ScreenVertex c);

// 使用 MVP 矩阵完成裁剪空间变换、透视除法和视口变换，然后光栅化三角形。
// 当前阶段尚未实现近裁剪。任意顶点 w <= 0 时，整个三角形会被跳过。
bool draw_transformed_triangle(Framebuffer& frame,
                               Vertex a, Vertex b, Vertex c,
                               const math::Mat4& mvp);

} // namespace games101
