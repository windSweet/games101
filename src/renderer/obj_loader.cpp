#include "games101/renderer/obj_loader.hpp"

#include <charconv>
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <unordered_map>

namespace games101 {
namespace {

// OBJ 从 1 开始编号。用 0 表示这个角没有提供 UV 或法线。
struct FaceIndex {
    std::size_t position = 0;
    std::size_t uv = 0;
    std::size_t normal = 0;
};

struct FaceIndexHash {
    std::size_t operator()(const FaceIndex& value) const noexcept {
        return (value.position * 31u + value.uv) * 31u + value.normal;
    }
};

bool operator==(const FaceIndex& lhs, const FaceIndex& rhs) {
    return lhs.position == rhs.position && lhs.uv == rhs.uv && lhs.normal == rhs.normal;
}

[[noreturn]] void fail(const std::string& source, std::size_t line, const std::string& message) {
    throw std::runtime_error(source + ":" + std::to_string(line) + ": " + message);
}

// -1 表示读到当前行时的最后一个元素。先转为绝对编号，再查找共享顶点。
std::size_t resolve_index(std::string_view token, std::size_t count,
                          const std::string& source, std::size_t line) {
    int index = 0;
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, index);
    if (parsed.ec != std::errc{} || parsed.ptr != end || index == 0) {
        fail(source, line, "invalid OBJ index");
    }
    const long long absolute = index > 0 ? index : static_cast<long long>(count) + index + 1;
    if (absolute < 1 || static_cast<std::size_t>(absolute) > count) {
        fail(source, line, "OBJ index is out of range");
    }
    return static_cast<std::size_t>(absolute);
}

FaceIndex parse_face_index(std::string_view token, const FaceIndex& counts,
                           const std::string& source, std::size_t line) {
    FaceIndex result;
    const auto first = token.find('/');
    result.position = resolve_index(token.substr(0, first), counts.position, source, line);
    if (first == std::string_view::npos) return result;

    token.remove_prefix(first + 1);
    const auto second = token.find('/');
    if (second != 0) {
        result.uv = resolve_index(token.substr(0, second), counts.uv, source, line);
    }
    if (second != std::string_view::npos) {
        result.normal = resolve_index(token.substr(second + 1), counts.normal, source, line);
    }
    return result;
}

bool finite(math::Vec3 v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

} // namespace

Mesh load_obj(std::istream& input, const std::string& source_name) {
    std::vector<math::Vec3> positions;
    std::vector<math::Vec2> uvs;
    std::vector<math::Vec3> normals;
    Mesh mesh;
    std::unordered_map<FaceIndex, std::size_t, FaceIndexHash> vertices;
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(input, line)) {
        ++line_number;
        const auto comment = line.find('#');
        if (comment != std::string::npos) line.erase(comment);
        std::istringstream stream(line);
        std::string type;
        stream >> type;
        if (type.empty()) continue;

        if (type == "v") {
            math::Vec3 value{};
            if (!(stream >> value.x >> value.y >> value.z) || !finite(value)) {
                fail(source_name, line_number, "invalid vertex");
            }
            positions.push_back(value);
        } else if (type == "vt") {
            math::Vec2 value{};
            if (!(stream >> value.x >> value.y) || !std::isfinite(value.x) || !std::isfinite(value.y)) {
                fail(source_name, line_number, "invalid texture coordinate");
            }
            uvs.push_back(value);
        } else if (type == "vn") {
            math::Vec3 value{};
            if (!(stream >> value.x >> value.y >> value.z) || !finite(value)) {
                fail(source_name, line_number, "invalid normal");
            }
            normals.push_back(value);
        } else if (type == "f") {
            std::vector<std::size_t> face;
            std::string token;
            const FaceIndex counts{positions.size(), uvs.size(), normals.size()};
            while (stream >> token) {
                const FaceIndex key = parse_face_index(token, counts, source_name, line_number);
                auto [found, inserted] = vertices.emplace(key, mesh.vertices.size());
                if (inserted) {
                    Vertex vertex{};
                    vertex.position = positions[key.position - 1];
                    vertex.color = {255, 255, 255};
                    if (key.uv != 0) vertex.uv = uvs[key.uv - 1];
                    if (key.normal != 0) vertex.normal = normals[key.normal - 1];
                    mesh.vertices.push_back(vertex);
                }
                face.push_back(found->second);
            }
            if (face.size() < 3) fail(source_name, line_number, "a face needs at least three vertices");
            for (std::size_t i = 2; i < face.size(); ++i) {
                mesh.triangles.push_back({face[0], face[i - 1], face[i]});
            }
        }
    }

    if (input.bad() || (!input.eof() && input.fail())) fail(source_name, line_number, "failed while reading OBJ");
    if (mesh.empty()) fail(source_name, line_number, "OBJ contains no triangles");
    return mesh;
}

Mesh load_obj_file(const std::string& path) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot open OBJ file: " + path);
    return load_obj(input, path);
}

} // namespace games101
