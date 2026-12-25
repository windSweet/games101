cmake_minimum_required(VERSION 3.16)
project(games101_math LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin")

add_library(math STATIC
    src/math/vec.cpp
    src/math/mat4.cpp
    src/math/transform.cpp
)
target_compile_features(math PUBLIC cxx_std_17)
target_include_directories(math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(math_tests tests/math_tests.cpp)
target_link_libraries(math_tests PRIVATE math)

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

add_library(rasterizer STATIC
    src/renderer/rasterizer.cpp
    src/renderer/pipeline.cpp
)
target_link_libraries(rasterizer PUBLIC framebuffer)
target_link_libraries(rasterizer PUBLIC math)

add_library(mesh STATIC
    src/renderer/obj_loader.cpp
    src/renderer/mesh_renderer.cpp
)
target_link_libraries(mesh PUBLIC rasterizer)
target_compile_features(mesh PUBLIC cxx_std_17)

add_executable(rasterizer_tests tests/rasterizer_tests.cpp)
target_link_libraries(rasterizer_tests PRIVATE rasterizer)
add_test(NAME rasterizer_tests COMMAND rasterizer_tests)

add_executable(pipeline_tests tests/pipeline_tests.cpp)
target_link_libraries(pipeline_tests PRIVATE rasterizer)
add_test(NAME pipeline_tests COMMAND pipeline_tests)

add_executable(obj_loader_tests tests/obj_loader_tests.cpp)
target_link_libraries(obj_loader_tests PRIVATE mesh)
add_test(NAME obj_loader_tests COMMAND obj_loader_tests "$<TARGET_FILE_DIR:renderer>/assets/cube.obj")

find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(renderer
    src/main.cpp
    src/platform/window.cpp
)

target_compile_features(renderer PRIVATE cxx_std_17)
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(renderer PRIVATE mesh glfw OpenGL::GL)

if(CMAKE_CONFIGURATION_TYPES)
    foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
        configure_file(assets/cube.obj "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${config}/assets/cube.obj" COPYONLY)
    endforeach()
else()
    configure_file(assets/cube.obj "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets/cube.obj" COPYONLY)
endif()
