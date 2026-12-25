#include "games101/renderer/obj_loader.hpp"
#include "games101/renderer/mesh_renderer.hpp"
#include "games101/math/transform.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void test_indices() {
    std::istringstream input(R"OBJ(
v 0 0 0
v 1 0 0
v 0 1 0
f -3 -2 -1 # first triangle
v 0 0 1
f -3 -2 -1
f 1 2 3
)OBJ");
    const auto mesh = games101::load_obj(input);
    check(mesh.vertices.size() == 4, "relative indices depend on the face line");
    check(mesh.triangles[0] == mesh.triangles[2], "positive and negative aliases");
    check(mesh.triangles[1][2] == 3 && mesh.vertices[3].position.z == 1, "new last vertex");

    std::istringstream seams(R"OBJ(
v 0 0 0
v 1 0 0
v 0 1 0
vt 0 0
vt 1 0
vn 0 0 1
vn 0 0 -1
f 1/1/1 2/1/1 3/1/1
f 1/2/1 2/1/2 3/-2/-2
f 1//1 2/1 3/1/1
)OBJ");
    const auto split = games101::load_obj(seams);
    check(split.vertices.size() == 7, "UV, normal and missing attribute seams");
    check(split.vertices.at(3).uv.x == 1 && split.vertices.at(4).normal.z == -1,
          "distinct UV and normal indices");
    check(split.vertices.at(5).normal.z == 1 && split.vertices.at(6).normal.z == 0,
          "v//vn and v/vt");

    for (const std::string token : {"1/", "1//", "1/1/", "1/1/1/1", "0", "-4", "2x", "1/2", "1//2"}) {
        std::istringstream bad("v 0 0 0\nv 1 0 0\nv 0 1 0\nvt 0 0\nvn 0 0 1\nf 1 2 " + token);
        try {
            (void)games101::load_obj(bad, "invalid");
            throw std::logic_error("accepted invalid face token " + token);
        } catch (const std::runtime_error& error) {
            check(std::string(error.what()).find("invalid:6:") == 0, "invalid face line number");
        }
    }
}

void test_cube(const std::string& path) {
    using namespace games101;
    using namespace games101::math;
    Mesh cube = load_obj_file(path);
    check(cube.vertices.size() == 24 && cube.triangles.size() == 12, "cube topology");
    for (const auto& tri : cube.triangles) {
        const auto& a = cube.vertices.at(tri[0]);
        const auto& b = cube.vertices.at(tri[1]);
        const auto& c = cube.vertices.at(tri[2]);
        const auto n = cross(b.position - a.position, c.position - a.position);
        check(dot(n, a.normal) > 0 && dot(n, a.position) > 0, "outward cube winding");
    }

    Framebuffer frame(128, 128);
    const Mat4 mvp = perspective(radians(60), 1, 0.1f, 100)
                   * look_at({0, 0, 4}, {0, 0, 0}, {0, 1, 0});
    for (auto& v : cube.vertices) {
        v.color = v.normal.z > 0 ? Color{255, 0, 0} : Color{0, 0, 255};
    }
    for (int pass = 0; pass < 2; ++pass) {
        frame.clear({0, 0, 0});
        draw_mesh(frame, cube, mvp);
        check(frame.data()[64 * 128 + 64].r == 255, "front surface wins in either draw order");
        check(frame.data()[0].r == 0, "background remains clear");
        std::reverse(cube.triangles.begin(), cube.triangles.end());
    }
    frame.clear({0, 0, 0});
    draw_mesh(frame, cube, mvp * rotation_y(0.6f), MeshColor::FaceDirection);
    const auto left = frame.data()[64 * 128 + 40], right = frame.data()[64 * 128 + 88];
    check(left.r && right.r && left.r != right.r, "rotated cube shows two distinct faces");
}
}

int main(int argc, char** argv) {
    try {
        test_indices();
        check(argc == 2, "expected path to cube.obj");
        test_cube(argv[1]);
        std::istringstream source(R"OBJ(
# quad with UVs and normals
v 0 0 0
v 2 0 0
v 2 2 0
v 0 2 0
vt 0 0
vt 1 0
vt 1 1
vt 0 1
vn 0 0 1
f -4/-4/-1 -3/-3/-1 -2/-2/-1 -1/-1/-1
)OBJ");
        const games101::Mesh mesh = games101::load_obj(source, "quad");
        check(mesh.vertices.size() == 4, "quad vertex deduplication");
        check(mesh.triangles.size() == 2, "quad triangulation");
        check(mesh.vertices[0].position.x == 0 && mesh.vertices[0].uv.y == 0,
              "position or UV parsing");
        check(mesh.vertices[2].normal.z == 1, "normal parsing");
        check(mesh.triangles[0][0] == mesh.triangles[1][0], "triangle fan anchor");

        std::istringstream mixed("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n");
        const games101::Mesh positions_only = games101::load_obj(mixed, "positions-only");
        check(positions_only.triangles.size() == 1, "position-only face");
        check(positions_only.vertices[0].color.r == 255, "default vertex color");

        bool failed = false;
        try {
            std::istringstream bad("v 0 0 0\nf 2 1 1\n");
            (void)games101::load_obj(bad, "bad");
        } catch (const std::runtime_error& error) {
            failed = std::string(error.what()).find("bad:2") != std::string::npos;
        }
        check(failed, "OBJ error location");
        std::cout << "OBJ loader tests passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
