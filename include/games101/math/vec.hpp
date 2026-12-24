#pragma once

namespace games101::math {

struct Vec2 {
    float x{0.0f};
    float y{0.0f};

    Vec2() = default;
    Vec2(float x_value, float y_value);

    Vec2 operator+() const;
    Vec2 operator-() const;
    Vec2& operator+=(Vec2 rhs);
    Vec2& operator-=(Vec2 rhs);
    Vec2& operator*=(float scalar);
    Vec2& operator/=(float scalar);

    float squared_length() const;
    float length() const;
    Vec2 normalized(float epsilon = 1e-8f) const;
};

Vec2 operator+(Vec2 lhs, Vec2 rhs);
Vec2 operator-(Vec2 lhs, Vec2 rhs);
Vec2 operator*(Vec2 value, float scalar);
Vec2 operator*(float scalar, Vec2 value);
Vec2 operator/(Vec2 value, float scalar);
float dot(Vec2 lhs, Vec2 rhs);

struct Vec3 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};

    Vec3() = default;
    Vec3(float x_value, float y_value, float z_value);

    Vec3 operator+() const;
    Vec3 operator-() const;
    Vec3& operator+=(Vec3 rhs);
    Vec3& operator-=(Vec3 rhs);
    Vec3& operator*=(float scalar);
    Vec3& operator/=(float scalar);

    float squared_length() const;
    float length() const;
    Vec3 normalized(float epsilon = 1e-8f) const;
};

Vec3 operator+(Vec3 lhs, Vec3 rhs);
Vec3 operator-(Vec3 lhs, Vec3 rhs);
Vec3 operator*(Vec3 value, float scalar);
Vec3 operator*(float scalar, Vec3 value);
Vec3 operator/(Vec3 value, float scalar);
float dot(Vec3 lhs, Vec3 rhs);
Vec3 cross(Vec3 lhs, Vec3 rhs);

struct Vec4 {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};
    float w{0.0f};

    Vec4() = default;
    Vec4(float x_value, float y_value, float z_value, float w_value);
    Vec4(Vec3 xyz, float w_value);

    Vec3 xyz() const;
    Vec4& operator+=(Vec4 rhs);
    Vec4& operator-=(Vec4 rhs);
    Vec4& operator*=(float scalar);
    Vec4& operator/=(float scalar);
};

Vec4 operator+(Vec4 lhs, Vec4 rhs);
Vec4 operator-(Vec4 lhs, Vec4 rhs);
Vec4 operator*(Vec4 value, float scalar);
Vec4 operator*(float scalar, Vec4 value);
Vec4 operator/(Vec4 value, float scalar);
float dot(Vec4 lhs, Vec4 rhs);

} // namespace games101::math
