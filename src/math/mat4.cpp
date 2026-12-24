#include "games101/math/mat4.hpp"

namespace games101::math {

float& Mat4::operator()(std::size_t row, std::size_t column) {
    return elements_[column * 4 + row];
}

float Mat4::operator()(std::size_t row, std::size_t column) const {
    return elements_[column * 4 + row];
}

const float* Mat4::data() const { return elements_.data(); }
float* Mat4::data() { return elements_.data(); }

Mat4 Mat4::identity() {
    Mat4 result;
    result(0, 0) = 1.0f;
    result(1, 1) = 1.0f;
    result(2, 2) = 1.0f;
    result(3, 3) = 1.0f;
    return result;
}

Mat4 Mat4::transposed() const {
    Mat4 result;
    for (std::size_t row = 0; row < 4; ++row)
        for (std::size_t column = 0; column < 4; ++column)
            result(row, column) = (*this)(column, row);
    return result;
}

Mat4 operator*(const Mat4& lhs, const Mat4& rhs) {
    Mat4 result;
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            float sum = 0.0f;
            for (std::size_t k = 0; k < 4; ++k) sum += lhs(row, k) * rhs(k, column);
            result(row, column) = sum;
        }
    }
    return result;
}

Vec4 operator*(const Mat4& matrix, Vec4 vector) {
    return {
        matrix(0, 0) * vector.x + matrix(0, 1) * vector.y + matrix(0, 2) * vector.z + matrix(0, 3) * vector.w,
        matrix(1, 0) * vector.x + matrix(1, 1) * vector.y + matrix(1, 2) * vector.z + matrix(1, 3) * vector.w,
        matrix(2, 0) * vector.x + matrix(2, 1) * vector.y + matrix(2, 2) * vector.z + matrix(2, 3) * vector.w,
        matrix(3, 0) * vector.x + matrix(3, 1) * vector.y + matrix(3, 2) * vector.z + matrix(3, 3) * vector.w,
    };
}

} // namespace games101::math
