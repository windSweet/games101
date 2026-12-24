# GAMES101 mini renderer

> [中文版](#中文版) · [English](#math-conventions)

## 中文版

这是一个从零实现的 GAMES101 CPU 软件渲染器。当前项目已经包含数学库、GLFW 窗口、CPU 帧缓冲区和三角形光栅化器。OpenGL 只负责把 CPU 生成的像素显示到窗口中，核心渲染算法由项目自己的 C++ 代码完成。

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

### CPU 三角形光栅化

窗口中会显示一个由 CPU 光栅化的三维三角形，并绕 Y 轴持续旋转。调整窗口大小，可以看到三角形保持居中并维持比例。

`src/main.cpp` 中的 `draw_scene` 提供屏幕空间顶点。每个 `ScreenVertex` 包含像素坐标、深度和 RGB 颜色。`src/renderer/rasterizer.cpp` 中的 `draw_triangle` 完全运行在 CPU 上。

当前窗口中的三角形已经使用三维顶点。`src/renderer/pipeline.cpp` 将 `Vertex` 乘以 MVP 矩阵，执行透视除法，并把 NDC 坐标映射到帧缓冲区像素坐标。`src/main.cpp` 每帧更新 Y 轴旋转角度，因此可以看到三角形持续旋转。

光栅化过程分为以下几步。

1. 统一顶点绕序，并将三角形包围盒限制在帧缓冲区范围内。
2. 在像素中心 `(x + 0.5, y + 0.5)` 计算三条边的有向边函数。Top-Left Rule 用于处理共享边，避免相邻三角形重复覆盖同一个采样点。
3. 将三个边函数除以三角形的有向面积，得到重心坐标。利用重心坐标插值颜色和深度，再进行深度测试并写入像素。

当前版本使用屏幕空间中的仿射插值，每个像素采样一次，并且不进行背面剔除。近裁剪和完整的三维裁剪还没有加入。若三角形任意顶点位于相机后方，当前实现会跳过整个三角形。可以运行下面的命令单独测试光栅化器和 MVP 变换，不会打开窗口。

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

## CPU triangle rasterization

The window shows one triangle rasterized by the CPU. It rotates around the Y
axis continuously. Resize the window to see the triangle stay centered and
keep its proportions.

`draw_scene` in `src/main.cpp` supplies three-dimensional vertices. The
pipeline transforms them to `ScreenVertex` values, which contain pixel
coordinates, depth and an RGB color. `draw_triangle` in
`src/renderer/rasterizer.cpp` runs on the CPU.

1. Normalize winding and intersect the bounding box with the framebuffer.
2. Evaluate three signed edge functions at pixel centers (x + 0.5, y + 0.5).
   The top-left rule assigns samples on a shared edge to one triangle.
3. Divide the three edge values by the signed double area to obtain barycentric
   weights. Interpolate color and depth, then test depth before writing.

This first stage uses affine interpolation in screen space, one sample per
pixel and no back-face culling. Near clipping and complete 3D clipping are
still separate steps to add. If any vertex is behind the camera, the current
pipeline skips the whole triangle. Run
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
