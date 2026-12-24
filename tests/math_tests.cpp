#include <cassert>
#include <cmath>
#include <iostream>
#include "games101/math/transform.hpp"

using namespace games101::math;

namespace {
bool close(float a, float b, float epsilon = 1e-5f) { return std::fabs(a - b) <= epsilon; }
void check_vec3(Vec3 actual, Vec3 expected) {
    assert(close(actual.x, expected.x));
    assert(close(actual.y, expected.y));
    assert(close(actual.z, expected.z));
}
}

int main() {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{4.0f, -5.0f, 6.0f};
    assert(close(dot(a, b), 12.0f));
    check_vec3(cross({1, 0, 0}, {0, 1, 0}), {0, 0, 1});
    check_vec3(Vec3{0, 3, 4}.normalized(), {0, 0.6f, 0.8f});

    const Mat4 identity = Mat4::identity();
    const Vec4 v{1, 2, 3, 1};
    const Vec4 unchanged = identity * v;
    assert(close(unchanged.x, 1) && close(unchanged.y, 2) && close(unchanged.z, 3) && close(unchanged.w, 1));

    const Vec4 point = translation({10, -2, 5}) * Vec4{{1, 2, 3}, 1};
    assert(close(point.x, 11) && close(point.y, 0) && close(point.z, 8));
    const Vec4 direction = translation({10, -2, 5}) * Vec4{{1, 2, 3}, 0};
    assert(close(direction.x, 1) && close(direction.y, 2) && close(direction.z, 3));

    const Vec4 rotated = rotation_z(radians(90.0f)) * Vec4{{1, 0, 0}, 0};
    assert(close(rotated.x, 0) && close(rotated.y, 1));

    const Mat4 composed = translation({2, 0, 0}) * scaling({2, 2, 2});
    const Vec4 composed_point = composed * Vec4{{1, 0, 0}, 1};
    assert(close(composed_point.x, 4)); // Scale first, then translate.

    const Mat4 view = look_at({0, 0, 3}, {0, 0, 0}, {0, 1, 0});
    const Vec4 origin_in_view = view * Vec4{{0, 0, 0}, 1};
    assert(close(origin_in_view.z, -3));

    const Mat4 projection = perspective(radians(90.0f), 1.0f, 1.0f, 10.0f);
    const Vec4 near_clip = projection * Vec4{{0, 0, -1}, 1};
    const Vec4 far_clip = projection * Vec4{{0, 0, -10}, 1};
    assert(close(near_clip.z / near_clip.w, -1));
    assert(close(far_clip.z / far_clip.w, 1));

    std::cout << "math tests passed\n";
    return 0;
}
