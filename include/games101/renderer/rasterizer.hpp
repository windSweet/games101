#pragma once

#include "games101/renderer/framebuffer.hpp"

namespace games101 {

// 屏幕坐标的原点在左下角，x、y 以像素为单位。z 越小越靠近相机。
struct ScreenVertex {
    float x, y, z;
    Color color;
};

// 以像素中心为采样点，支持顺时针和逆时针的顶点顺序。
void draw_triangle(Framebuffer& frame, ScreenVertex a, ScreenVertex b, ScreenVertex c);

} // namespace games101
