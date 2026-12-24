#pragma once

#include <array>
#include <cstddef>
#include "games101/math/vec.hpp"

namespace games101::math {

// Column-vector convention. Elements are stored column-major: data[col * 4 + row].
class Mat4 {
public:
    Mat4() = default; // Zero matrix.

    float& operator()(std::size_t row, std::size_t column);
    float operator()(std::size_t row, std::size_t column) const;
    const float* data() const;
    float* data();

    static Mat4 identity();
    Mat4 transposed() const;

private:
    std::array<float, 16> elements_{};
};

Mat4 operator*(const Mat4& lhs, const Mat4& rhs);
Vec4 operator*(const Mat4& matrix, Vec4 vector);

} // namespace games101::math
