#pragma once

#include "games101/renderer/rasterizer.hpp"

#include <array>
#include <cstddef>
#include <vector>

namespace games101 {

// 一个 Mesh 将 OBJ 中的顶点属性整理成渲染器可以直接遍历的三角形索引。
struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<std::array<std::size_t, 3>> triangles;

    bool empty() const { return vertices.empty() || triangles.empty(); }
};

} // namespace games101
