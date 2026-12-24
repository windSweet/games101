#include "games101/math/vec.hpp"

#include <cmath>
#include <stdexcept>

namespace games101::math {

Vec2::Vec2(float x_value, float y_value) : x(x_value), y(y_value) {}
Vec2 Vec2::operator+() const { return *this; }
Vec2 Vec2::operator-() const { return {-x, -y}; }
Vec2& Vec2::operator+=(Vec2 rhs) { x += rhs.x; y += rhs.y; return *this; }
Vec2& Vec2::operator-=(Vec2 rhs) { x -= rhs.x; y -= rhs.y; return *this; }
Vec2& Vec2::operator*=(float scalar) { x *= scalar; y *= scalar; return *this; }
Vec2& Vec2::operator/=(float scalar) { x /= scalar; y /= scalar; return *this; }
float Vec2::squared_length() const { return x * x + y * y; }
float Vec2::length() const { return std::sqrt(squared_length()); }
Vec2 Vec2::normalized(float epsilon) const {
    const float magnitude = length();
    if (magnitude <= epsilon) throw std::invalid_argument("Cannot normalize a zero-length Vec2");
    return {x / magnitude, y / magnitude};
}

Vec2 operator+(Vec2 lhs, Vec2 rhs) { return lhs += rhs; }
Vec2 operator-(Vec2 lhs, Vec2 rhs) { return lhs -= rhs; }
Vec2 operator*(Vec2 value, float scalar) { return value *= scalar; }
Vec2 operator*(float scalar, Vec2 value) { return value *= scalar; }
Vec2 operator/(Vec2 value, float scalar) { return value /= scalar; }
float dot(Vec2 lhs, Vec2 rhs) { return lhs.x * rhs.x + lhs.y * rhs.y; }

Vec3::Vec3(float x_value, float y_value, float z_value) : x(x_value), y(y_value), z(z_value) {}
Vec3 Vec3::operator+() const { return *this; }
Vec3 Vec3::operator-() const { return {-x, -y, -z}; }
Vec3& Vec3::operator+=(Vec3 rhs) { x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
Vec3& Vec3::operator-=(Vec3 rhs) { x -= rhs.x; y -= rhs.y; z -= rhs.z; return *this; }
Vec3& Vec3::operator*=(float scalar) { x *= scalar; y *= scalar; z *= scalar; return *this; }
Vec3& Vec3::operator/=(float scalar) { x /= scalar; y /= scalar; z /= scalar; return *this; }
float Vec3::squared_length() const { return x * x + y * y + z * z; }
float Vec3::length() const { return std::sqrt(squared_length()); }
Vec3 Vec3::normalized(float epsilon) const {
    const float magnitude = length();
    if (magnitude <= epsilon) throw std::invalid_argument("Cannot normalize a zero-length Vec3");
    return {x / magnitude, y / magnitude, z / magnitude};
}

Vec3 operator+(Vec3 lhs, Vec3 rhs) { return lhs += rhs; }
Vec3 operator-(Vec3 lhs, Vec3 rhs) { return lhs -= rhs; }
Vec3 operator*(Vec3 value, float scalar) { return value *= scalar; }
Vec3 operator*(float scalar, Vec3 value) { return value *= scalar; }
Vec3 operator/(Vec3 value, float scalar) { return value /= scalar; }
float dot(Vec3 lhs, Vec3 rhs) { return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z; }
Vec3 cross(Vec3 lhs, Vec3 rhs) {
    return {lhs.y * rhs.z - lhs.z * rhs.y,
            lhs.z * rhs.x - lhs.x * rhs.z,
            lhs.x * rhs.y - lhs.y * rhs.x};
}

Vec4::Vec4(float x_value, float y_value, float z_value, float w_value)
    : x(x_value), y(y_value), z(z_value), w(w_value) {}
Vec4::Vec4(Vec3 xyz_value, float w_value)
    : x(xyz_value.x), y(xyz_value.y), z(xyz_value.z), w(w_value) {}
Vec3 Vec4::xyz() const { return {x, y, z}; }
Vec4& Vec4::operator+=(Vec4 rhs) { x += rhs.x; y += rhs.y; z += rhs.z; w += rhs.w; return *this; }
Vec4& Vec4::operator-=(Vec4 rhs) { x -= rhs.x; y -= rhs.y; z -= rhs.z; w -= rhs.w; return *this; }
Vec4& Vec4::operator*=(float scalar) { x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; }
Vec4& Vec4::operator/=(float scalar) { x /= scalar; y /= scalar; z /= scalar; w /= scalar; return *this; }

Vec4 operator+(Vec4 lhs, Vec4 rhs) { return lhs += rhs; }
Vec4 operator-(Vec4 lhs, Vec4 rhs) { return lhs -= rhs; }
Vec4 operator*(Vec4 value, float scalar) { return value *= scalar; }
Vec4 operator*(float scalar, Vec4 value) { return value *= scalar; }
Vec4 operator/(Vec4 value, float scalar) { return value /= scalar; }
float dot(Vec4 lhs, Vec4 rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z + lhs.w * rhs.w;
}

} // namespace games101::math
