# GAMES101 mini renderer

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

The window shows two intersecting triangles. In the overlap, the warm triangle
is closer on the left and the cool triangle is closer on the right. Resize the
window to see the scene stay centered and keep its proportions.

`draw_scene` in `src/main.cpp` supplies screen-space vertices. Each
`ScreenVertex` contains pixel coordinates, depth and an RGB color.
`draw_triangle` in `src/renderer/rasterizer.cpp` runs on the CPU.

1. Normalize winding and intersect the bounding box with the framebuffer.
2. Evaluate three signed edge functions at pixel centers (x + 0.5, y + 0.5).
   The top-left rule assigns samples on a shared edge to one triangle.
3. Divide the three edge values by the signed double area to obtain barycentric
   weights. Interpolate color and depth, then test depth before writing.

This first stage uses affine interpolation in screen space, one sample per
pixel and no back-face culling. Projection and 3D clipping are still separate
steps to add. Run `ctest --test-dir build -R rasterizer --output-on-failure`
to check the rasterizer without opening a window.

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
