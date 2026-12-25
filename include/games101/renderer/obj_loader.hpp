#pragma once

#include "games101/renderer/mesh.hpp"

#include <iosfwd>
#include <string>

namespace games101 {

// 支持 v、二维 vt、vn 和凸多边形 f。多边形会使用三角扇拆分。
// face 中支持 v、v/vt、v//vn 和 v/vt/vn，也支持 OBJ 的负索引。
Mesh load_obj(std::istream& input, const std::string& source_name = "<stream>");
Mesh load_obj_file(const std::string& path);

} // namespace games101
