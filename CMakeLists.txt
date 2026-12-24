cmake_minimum_required(VERSION 3.16)
project(games101_math LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin")

add_executable(math_tests
    tests/math_tests.cpp
    src/math/vec.cpp
    src/math/mat4.cpp
    src/math/transform.cpp
)
target_compile_features(math_tests PRIVATE cxx_std_17)
target_include_directories(math_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(math_tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(math_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME math_tests COMMAND math_tests)

add_library(framebuffer STATIC src/renderer/framebuffer.cpp)
target_compile_features(framebuffer PUBLIC cxx_std_17)
target_include_directories(framebuffer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(framebuffer_tests tests/framebuffer_tests.cpp)
target_link_libraries(framebuffer_tests PRIVATE framebuffer)
add_test(NAME framebuffer_tests COMMAND framebuffer_tests)

add_library(rasterizer STATIC src/renderer/rasterizer.cpp)
target_link_libraries(rasterizer PUBLIC framebuffer)

add_executable(rasterizer_tests tests/rasterizer_tests.cpp)
target_link_libraries(rasterizer_tests PRIVATE rasterizer)
add_test(NAME rasterizer_tests COMMAND rasterizer_tests)

find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(renderer
    src/main.cpp
    src/platform/window.cpp
)

target_compile_features(renderer PRIVATE cxx_std_17)
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(renderer PRIVATE rasterizer glfw OpenGL::GL)
