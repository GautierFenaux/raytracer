# 10. Save images as JPEG with stb_image_write

## Context

The client now wants the image as a JPEG file. The renderer already saves through the `ImageSaver` interface ([ADR 8](0008-png-output.md)), and LodePNG, the library behind `PngSaver`, only writes PNG. We need a library that writes JPEG.

The constraints are the same as for PNG: the build must work in the dev container without installing system packages by hand. There is one more: the JPEG saver must have a test that the file it writes can be read back, so something must also read JPEG.

Alternatives:
- libjpeg-turbo: the reference JPEG library, fast, with the best compression. But it is a system dependency or a large CMake build, with a heavier C API.
- TooJpeg: one small `.cpp` and one `.h`, no dependency. But it only writes: the test would need a second library to read the file back.
- stb_image_write: a single header, no dependency, one function (`stbi_write_jpg`). Already compared in ADR 8. The same repository contains `stb_image`, which reads JPEG.

## Decision

We use **stb_image_write**, fetched by CMake with `FetchContent` and pinned to a fixed commit, the same way as LodePNG.

stb_image_write is only used in `JpegSaver`, a new `ImageSaver` next to `PngSaver`. The tests use `stb_image`, from the same repository, to read the file back.

We keep LodePNG and `PngSaver` as they are.

## Status

Accepted

## Consequences

- Adding JPEG is one new class. The renderer and `PngSaver` do not change, as ADR 8 expected.
- One repository covers both writing and reading back, and nobody installs anything.
- The pinned commit gives the same build on every machine.
- Downsides: the project now has two image libraries, LodePNG for PNG and stb for JPEG. Moving PNG to stb as well would remove one, but would mean rewriting working code that the client did not ask us to change.
- JPEG is lossy: the colours read back are close to the ones written, not equal. The test must compare the size exactly and the colours with a tolerance.
- stb is a C API: it returns an error code, which `JpegSaver` must turn into an exception, as `PngSaver` does.
