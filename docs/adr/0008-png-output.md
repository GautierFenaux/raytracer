# 8. Save images as PNG with LodePNG

## Context

The raytracer computes an array of colours in memory (`Image`). It must write it to a file that anyone can open without extra tools. The build must work in the dev container without installing system packages by hand. A new tool gets an ADR before it gets code.

Alternatives:
- Write a PPM file by hand: no dependency, a few lines of code, but many image viewers cannot open PPM.
- libpng: the reference PNG library, but a system dependency with a C API that also needs zlib.
- stb_image_write: a single header, simple. A good option too.
- LodePNG: one `.cpp` and one `.h`, no dependency, a C++ API (`lodepng::encode`).

## Decision

We use **LodePNG**, fetched by CMake with `FetchContent`, pinned to a fixed commit, and built as a small static library (`lodepng_lib`).

LodePNG is only used in `PngSaver`. The rest of the code depends on the `ImageSaver` interface, not on LodePNG.

## Status

Proposed

## Consequences

- PNG files open everywhere, and nobody installs anything: CMake downloads the library at the first build.
- The pinned commit gives the same build on every machine.
- Changing the format (JPEG, PPM...) means adding another `ImageSaver`, without touching the renderer.
- Downsides: the first build needs network access, and we depend on a library maintained by one person.
