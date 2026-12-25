# GAMES101 mini renderer

> [中文版](#中文版) · [English](#math-conventions)

## 中文版

这是一个从零实现的 GAMES101 CPU 软件渲染器。当前项目包含数学库、GLFW 窗口、CPU 帧缓冲区、三角形光栅化器和 OBJ 网格加载器。OpenGL 只负责把 CPU 生成的像素显示到窗口中，核心渲染算法由项目自己的 C++ 代码完成。

### 数学约定

- 使用 C++17 和 `float` 标量
- 使用右手坐标系，相机朝向 `-Z`
- 使用列向量，变换写作 `M * v`
- 矩阵按列主序存储，访问形式为 `matrix(row, column)`
- 变换从右向左组合，例如 `P * V * M * p` 依次应用模型、视图和投影变换
- 角度使用弧度，角度制可以调用 `radians(degrees)` 转换
- `perspective` 将深度映射到 OpenGL 风格的 NDC 范围 `[-1, 1]`
- 齐次坐标中，点使用 `w = 1`，方向使用 `w = 0`

### 构建、测试和运行

使用 Ninja 时，可执行文件会输出到 `bin/`，编译中间文件会保留在 `build/`。

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\bin\renderer.exe
```

### 窗口

渲染器依赖 GLFW 3 和 OpenGL。运行 `bin/renderer.exe` 会打开一个 800 × 600 的窗口。按 Esc 或点击关闭按钮可以退出。

`games101::Window` 负责 GLFW 的生命周期和 OpenGL 上下文。当前版本要求在主线程中一次创建一个窗口。类的声明位于 `include/games101/platform/window.hpp`，实现位于 `src/platform/window.cpp`。窗口尺寸变化时，`src/main.cpp` 会使用实际帧缓冲区像素尺寸更新视口。

`include/games101/math/` 和 `src/math/` 中的数学库不依赖第三方库。

### OBJ 网格

默认场景是旋转的彩色立方体。CMake 会将 `assets/cube.obj` 复制到可执行文件旁的 `assets/`。用 `--obj` 指定自己的文件时，相对路径以当前工作目录为准。模型在进入渲染循环前加载一次，按包围盒中心平移，再按最远顶点的距离等比缩放。

```powershell
.\bin\renderer.exe --obj .\assets\cube.obj
```

1. `src/renderer/obj_loader.cpp` 读取位置 `v`、二维纹理坐标 `vt`、法线 `vn` 和面 `f`。支持 `v`、`v/vt`、`v//vn`、`v/vt/vn` 四种面顶点写法。正索引从 1 开始，负索引从当前行之前的最后一项倒数。
2. `Mesh` 按位置、UV、法线的索引组合复用顶点。同一个角属于三个面，每个面的法线不同，所以立方体的 8 个位置对应 24 个渲染顶点。每个四边形 ABCD 拆成 ABC 和 ACD，共 12 个三角形。
3. `src/renderer/mesh_renderer.cpp` 的 `draw_mesh` 按索引取出三个顶点，调用 `draw_transformed_triangle`。默认使用顶点颜色。窗口演示选择 `MeshColor::FaceDirection`，用两条边的叉积确定面朝向并分配预览色。

目前只保证凸多边形能正确拆分。加载器会保存 UV 和法线，暂未实现纹理采样、MTL 材质和光照。

### CPU 三角形光栅化

使用 `--triangle` 观察绕 Y 轴旋转的彩色三角形。使用 `--clip-demo` 将近平面距离从 0.1 调到 2.75。相机到模型原点的距离为 3，旋转时较近的角会穿过近平面，剩下的部分仍然可见。

```powershell
.\bin\renderer.exe --triangle
.\bin\renderer.exe --clip-demo
```

`src/main.cpp` 的 `draw_scene` 提供模型空间顶点和 MVP 矩阵。`src/renderer/pipeline.cpp` 先得到带有 w 的 `ClipVertex`，再用 Sutherland–Hodgman 算法依次裁剪六个平面，保留满足 `-w <= x, y, z <= w` 的部分。

以近平面为例，令 `d = z + w`。边的两端位于平面两侧时，用 `t = d0 / (d0 - d1)` 插值得到交点的位置和颜色。裁剪完成后再除以 w，将 NDC 映射到屏幕。若结果是四边形 ABCD，就把 ABC 和 ACD 分别交给 `draw_triangle`。

光栅化过程分为以下几步。

1. 统一顶点绕序，并将三角形包围盒限制在帧缓冲区范围内。
2. 在像素中心 `(x + 0.5, y + 0.5)` 计算三条边的有向边函数。Top-Left Rule 用于处理共享边，避免相邻三角形重复覆盖同一个采样点。
3. 将三个边函数值除以三角形有向面积的两倍，得到屏幕重心坐标。用它们直接插值 `z_ndc`，保持与深度缓冲区相同的坐标约定。
4. 对颜色进行透视校正。分别插值 `color / w` 和 `1 / w`，再将前者除以后者。通过深度测试的像素才会更新颜色和深度。

直接构造二维 `ScreenVertex` 时，`inverse_w` 默认为 1，颜色仍按屏幕坐标线性插值。当前每个像素采样一次，不进行背面剔除。运行下面的命令可单独测试光栅化器和 MVP 管线，无需打开窗口。

```powershell
ctest --test-dir build -R "rasterizer|pipeline" --output-on-failure
```

### CPU 帧缓冲区

`games101::Framebuffer` 为每个像素保存打包的 RGB 字节和独立的浮点深度值。第 0 行位于画面底部，因此数组下标计算方式为 `y * width + x`。

- `clear(color)` 填充颜色，并将深度重置为正无穷
- `set_pixel(x, y, color)` 只写入颜色
- `set_pixel_if_closer(x, y, z, color)` 只有在深度有效且严格小于当前深度时，才同时更新颜色和深度
- 越界写入返回 `false`
- 调整到相同尺寸时保留现有像素

CPU 数学库、帧缓冲区和光栅化器不调用 OpenGL。`src/main.cpp` 中的 `present()` 使用当前 OpenGL 兼容上下文的 `glDrawPixels` 显示 CPU 生成的像素。如果之后切换到 OpenGL Core Profile，需要改用纹理上传等显示方式。

## Math conventions

- C++17 and `float` scalar values
- Right-handed coordinate system, with the camera looking along `-Z`
- Column vectors, so transforms are applied as `M * v`
- Column-major storage, accessed as `matrix(row, column)`
- Transform composition is right-to-left. For example, `P * V * M * p` applies model, then view, then projection
- Angles are in radians. Use `radians(degrees)` for degree values
- `perspective` maps depth to OpenGL-style NDC `[-1, 1]`
- Homogeneous points use `w = 1`, directions use `w = 0`

## Build, test and run

With Ninja, executables go to `bin/` and intermediate files stay in `build/`.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\bin\renderer.exe
```

## Window

The renderer requires GLFW 3 and OpenGL. Run `bin/renderer.exe` to open an
800 × 600 window. Press Esc or use the close button to exit.

`games101::Window` owns the GLFW lifetime and OpenGL context. Create one
window at a time on the main thread. Its declaration is in
`include/games101/platform/window.hpp` and its implementation is in
`src/platform/window.cpp`. The render loop in `src/main.cpp` uses the
framebuffer size in pixels to update the viewport when the window resizes.

The math library in `include/games101/math/` and `src/math/` has no third-party dependencies.

## OBJ meshes

The default scene is a rotating cube. CMake copies `assets/cube.obj` to
`assets/` beside the executable. Pass `--obj` to load another file relative
to the working directory. The viewer loads the mesh once, centers its
bounding box and scales it uniformly using the farthest vertex.

```powershell
.\bin\renderer.exe --obj .\assets\cube.obj
```

1. `src/renderer/obj_loader.cpp` reads positions, 2D UVs, normals and faces.
   Faces can use `v`, `v/vt`, `v//vn` or `v/vt/vn`. Positive indices start
   at 1. Negative indices count back from the last entry before the face.
2. `Mesh` shares vertices with matching position, UV and normal indices.
   Each corner of the cube has three face normals, so 8 positions yield
   24 vertices. A triangle fan splits the 6 quads into 12 triangles.
3. In `src/renderer/mesh_renderer.cpp`, `draw_mesh` sends each indexed
   triangle to `draw_transformed_triangle`. It uses vertex colors by default.
   The viewer chooses `MeshColor::FaceDirection` for preview colors based
   on the cross product of two edges.

Only convex polygons are supported for triangulation. The loader stores UVs
and normals. Texture sampling, MTL materials and lighting are pending.

## CPU triangle rasterization

Run `bin/renderer.exe --triangle` for the rotating triangle. The `--clip-demo`
option moves the near plane from 0.1 to 2.75 units from the camera. The closest
corner is clipped as it rotates toward the camera.

For the triangle demonstrations, `draw_scene` supplies model-space vertices and the MVP matrix. In
`src/renderer/pipeline.cpp`, Sutherland–Hodgman clipping intersects the polygon
with all six homogeneous clip planes before perspective division. Each new
vertex uses the same edge parameter for position and floating-point color.
The pipeline maps the result to the viewport and submits a triangle fan.

1. Normalize winding and intersect the bounding box with the framebuffer.
2. Evaluate three signed edge functions at pixel centers (x + 0.5, y + 0.5).
   The top-left rule assigns samples on a shared edge to one triangle.
3. Divide the three edge values by the signed double area to obtain barycentric
   weights. Interpolate NDC depth directly in screen space.
4. Interpolate color divided by w and reciprocal w separately, then divide
   the first result by the second. Update the pixel only if depth passes.

Direct screen-space vertices default to `inverse_w = 1` for affine color
interpolation. The rasterizer uses one sample per pixel and no back-face culling. Run
`ctest --test-dir build -R "rasterizer|pipeline" --output-on-failure` to check
the rasterizer and MVP pipeline without opening a window.

## CPU framebuffer

`games101::Framebuffer` stores packed RGB bytes and a separate float depth
per pixel. Row zero is at the bottom, so the array index is `y * width + x`.

- `clear(color)` fills the image and resets depth to positive infinity.
- `set_pixel(x, y, color)` writes color only.
- `set_pixel_if_closer(x, y, z, color)` updates both buffers if the depth
  is finite and strictly smaller. The projection maps near to −1 and far to +1.
- Out-of-bounds writes return `false`. Resizing to the same size preserves data.

The CPU library and `framebuffer_tests` use no OpenGL calls. The small
`present()` function in `src/main.cpp` uses `glDrawPixels` with the current
OpenGL compatibility context. A core profile would require another display path.
