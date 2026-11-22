# 5. One folder per concept

## Context

The project grows one class at a time: vector, ray, sphere, camera, image, colour, material, light, scene. With all files in `src/`, it becomes hard to find a class or to see which parts depend on which.

Alternatives:
- Everything in `src/`: simple at first, a long list later.
- Folders by technical kind (`headers/`, `sources/`): separates `.h` and `.cpp` that always change together.
- Folders by layer (`core/`, `app/`): too coarse for this project.

## Decision

One folder per domain concept, the same in `src/` and `tests/`:

- `math/`: Vector
- `colour/`: Colour
- `geometry/`: Ray, Hit, Shape, Sphere, Plane
- `material/`: Material, FlatShader, LambertShader
- `light/`: Light
- `scene/`: Scene
- `render/`: Camera, Image
- `io/`: ImageSaver, PngSaver

Includes start from `src/` (for example `#include "geometry/sphere.h"`). The main chain is: `render/` uses `scene/`, which uses `geometry/`, which uses `math/`.

## Status

Proposed

## Consequences

- A class is easy to find, and its test is in the matching folder in `tests/`.
- A wrong dependency (for example `geometry/` including `render/`) is visible in the includes.
- Downsides: more folders for few files, and each new folder or file must be added to `CMakeLists.txt`. Folders do not stop every cycle: today `geometry/` (Hit) and `material/` (shade) know each other.
