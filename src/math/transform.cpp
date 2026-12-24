#include "games101/math/transform.hpp"

#include <cmath>
#include <stdexcept>

namespace games101::math {

Mat4 translation(Vec3 offset) {
    Mat4 result = Mat4::identity();
    result(0, 3) = offset.x;
    result(1, 3) = offset.y;
    result(2, 3) = offset.z;
    return result;
}

Mat4 scaling(Vec3 scale) {
    Mat4 result = Mat4::identity();
    result(0, 0) = scale.x;
    result(1, 1) = scale.y;
    result(2, 2) = scale.z;
    return result;
}

Mat4 rotation_x(float angle_radians) {
    const float c = std::cos(angle_radians);
    const float s = std::sin(angle_radians);
    Mat4 result = Mat4::identity();
    result(1, 1) = c;  result(1, 2) = -s;
    result(2, 1) = s;  result(2, 2) = c;
    return result;
}

Mat4 rotation_y(float angle_radians) {
    const float c = std::cos(angle_radians);
    const float s = std::sin(angle_radians);
    Mat4 result = Mat4::identity();
    result(0, 0) = c;  result(0, 2) = s;
    result(2, 0) = -s; result(2, 2) = c;
    return result;
}

Mat4 rotation_z(float angle_radians) {
    const float c = std::cos(angle_radians);
    const float s = std::sin(angle_radians);
    Mat4 result = Mat4::identity();
    result(0, 0) = c;  result(0, 1) = -s;
    result(1, 0) = s;  result(1, 1) = c;
    return result;
}

Mat4 look_at(Vec3 eye, Vec3 target, Vec3 up) {
    const Vec3 forward = (target - eye).normalized();
    const Vec3 side = cross(forward, up).normalized();
    const Vec3 corrected_up = cross(side, forward);

    Mat4 result = Mat4::identity();
    result(0, 0) = side.x;         result(0, 1) = side.y;         result(0, 2) = side.z;
    result(1, 0) = corrected_up.x; result(1, 1) = corrected_up.y; result(1, 2) = corrected_up.z;
    result(2, 0) = -forward.x;     result(2, 1) = -forward.y;     result(2, 2) = -forward.z;
    result(0, 3) = -dot(side, eye);
    result(1, 3) = -dot(corrected_up, eye);
    result(2, 3) = dot(forward, eye);
    return result;
}

Mat4 perspective(float vertical_fov_radians, float aspect, float near_plane, float far_plane) {
    if (!(vertical_fov_radians > 0.0f && vertical_fov_radians < pi))
        throw std::invalid_argument("perspective: vertical FOV must be between 0 and pi");
    if (!(aspect > 0.0f)) throw std::invalid_argument("perspective: aspect must be positive");
    if (!(near_plane > 0.0f && far_plane > near_plane))
        throw std::invalid_argument("perspective: require 0 < near < far");

    const float inverse_tan = 1.0f / std::tan(vertical_fov_radians * 0.5f);
    Mat4 result;
    result(0, 0) = inverse_tan / aspect;
    result(1, 1) = inverse_tan;
    result(2, 2) = (far_plane + near_plane) / (near_plane - far_plane);
    result(2, 3) = (2.0f * far_plane * near_plane) / (near_plane - far_plane);
    result(3, 2) = -1.0f;
    return result;
}

} // namespace games101::math
