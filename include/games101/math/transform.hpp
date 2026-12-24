#pragma once

#include "games101/math/mat4.hpp"

namespace games101::math {

inline constexpr float pi = 3.14159265358979323846f;
constexpr float radians(float degrees) { return degrees * (pi / 180.0f); }

Mat4 translation(Vec3 offset);
Mat4 scaling(Vec3 scale);
Mat4 rotation_x(float angle_radians);
Mat4 rotation_y(float angle_radians);
Mat4 rotation_z(float angle_radians);

// Right-handed view matrix. The camera looks from eye towards target.
Mat4 look_at(Vec3 eye, Vec3 target, Vec3 up);

// Right-handed perspective projection with OpenGL NDC depth in [-1, 1].
Mat4 perspective(float vertical_fov_radians, float aspect, float near_plane, float far_plane);

} // namespace games101::math
