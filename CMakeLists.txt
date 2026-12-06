cmake_minimum_required(VERSION 3.20)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies
include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG        7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_GetProperties(lodepng)
if(NOT lodepng_POPULATED)
  FetchContent_MakeAvailable(lodepng)
endif()

add_library(lodepng_lib STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng_lib PUBLIC ${lodepng_SOURCE_DIR})

# stb is header-only: stb_image_write writes JPEG, stb_image reads it back in the tests
FetchContent_Declare(
  stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG        6b5799bae8a1fe3792691ef4b72ae26434c3e799
)
FetchContent_MakeAvailable(stb)

add_library(stb_lib INTERFACE)
target_include_directories(stb_lib SYSTEM INTERFACE ${stb_SOURCE_DIR})

# Main executable
add_executable(raytracer
    src/main.cpp
    src/math/Vector.cpp
    src/geometry/ray.cpp
    src/geometry/sphere.cpp
    src/geometry/plane.cpp
    src/geometry/triangle.cpp
    src/scene/scene.cpp
    src/render/camera.cpp
    src/render/image.cpp
    src/colour/colour.cpp
    src/material/flat_shader.cpp
    src/material/lambert_shader.cpp
    src/light/light.cpp
    src/io/png_saver.cpp
    src/io/jpeg_saver.cpp
)
target_include_directories(raytracer PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(raytracer PRIVATE lodepng_lib stb_lib)

enable_testing()

add_executable(tests
    tests/test_helpers.cpp
    tests/math/test_vector.cpp
    tests/colour/test_colour.cpp
    tests/ray/test_ray.cpp
    tests/geometry/test_sphere.cpp
    tests/geometry/test_plane.cpp
    tests/geometry/test_triangle.cpp
    tests/scene/test_scene.cpp
    tests/render/test_camera.cpp
    tests/render/test_image.cpp
    tests/material/test_flat_shader.cpp
    tests/material/test_lambert_shader.cpp
    tests/io/test_jpeg_saver.cpp
    src/math/Vector.cpp
    src/geometry/ray.cpp
    src/geometry/sphere.cpp
    src/geometry/plane.cpp
    src/geometry/triangle.cpp
    src/scene/scene.cpp
    src/render/camera.cpp
    src/render/image.cpp
    src/colour/colour.cpp
    src/material/flat_shader.cpp
    src/material/lambert_shader.cpp
    src/light/light.cpp
    src/io/png_saver.cpp
    src/io/jpeg_saver.cpp
)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/tests)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain lodepng_lib stb_lib)

include(CTest)
include(Catch)
catch_discover_tests(tests)
