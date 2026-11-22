# 2. Build with CMake and run tests with CTest

## Context

The project has many source files, a test executable and external libraries (Catch2, lodepng). The build must work the same way in the dev container and in the reviewer's environment, and fetch its dependencies by itself.

Alternatives:
- Call `g++` by hand or from a script: fine for one file, unmanageable once there are many files and libraries.
- A hand-written Makefile only: full control, but we would manage dependencies, header changes and library downloads ourselves.
- Other build systems (Meson, Bazel): capable, but less common in C++ tutorials and IDEs.

## Decision

We use CMake (minimum 3.20, C++20) as the build system:

- one `CMakeLists.txt` declares the `raytracer` executable and the `tests` executable;
- dependencies are downloaded with `FetchContent`, pinned to a tag or a commit;
- tests are registered with CTest (`catch_discover_tests`), so `ctest` runs each test case separately.

## Status

Proposed

## Consequences

- One command configures and builds everything, on any machine with CMake.
- IDEs (VS Code CMake Tools) understand the project directly.
- Pinned dependency versions give the same build everywhere.
- Downsides: CMake has its own language to learn, every new `.cpp` file must be added by hand to `CMakeLists.txt` (twice: in the program and in the tests), and the first build needs network access.
