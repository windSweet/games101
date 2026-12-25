#pragma once

#include "games101/renderer/mesh.hpp"
#include "games101/math/mat4.hpp"

namespace games101 {

enum class MeshColor { VertexColor, FaceDirection };

void draw_mesh(Framebuffer& frame, const Mesh& mesh, const math::Mat4& mvp,
               MeshColor mode = MeshColor::VertexColor);

} // namespace games101
