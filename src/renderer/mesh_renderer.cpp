#include "games101/renderer/mesh_renderer.hpp"

#include <cmath>

namespace games101 {
namespace {

Color face_color(math::Vec3 normal) {
    // 为六个轴向指定颜色，按法线分量的平方加权，斜面也有连续的颜色变化。
    const math::Vec3 x = normal.x > 0 ? math::Vec3{168, 135, 238} : math::Vec3{48, 170, 205};
    const math::Vec3 y = normal.y > 0 ? math::Vec3{255, 214, 118} : math::Vec3{245, 130, 178};
    const math::Vec3 z = normal.z > 0 ? math::Vec3{248, 114, 75} : math::Vec3{90, 210, 154};
    const auto rgb = x * (normal.x * normal.x) + y * (normal.y * normal.y)
                   + z * (normal.z * normal.z);
    return {static_cast<std::uint8_t>(rgb.x + 0.5f), static_cast<std::uint8_t>(rgb.y + 0.5f),
            static_cast<std::uint8_t>(rgb.z + 0.5f)};
}

} // namespace

void draw_mesh(Framebuffer& frame, const Mesh& mesh, const math::Mat4& mvp, MeshColor mode) {
    for (const auto& triangle : mesh.triangles) {
        Vertex a = mesh.vertices.at(triangle[0]);
        Vertex b = mesh.vertices.at(triangle[1]);
        Vertex c = mesh.vertices.at(triangle[2]);
        if (mode == MeshColor::FaceDirection) {
            const auto n = math::cross(b.position - a.position, c.position - a.position);
            const float length = std::hypot(n.x, n.y, n.z);
            if (length == 0 || !std::isfinite(length)) continue;
            a.color = b.color = c.color = face_color(n / length);
        }
        draw_transformed_triangle(frame, a, b, c, mvp);
    }
}

} // namespace games101
