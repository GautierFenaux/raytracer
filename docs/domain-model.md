# Domain model

State at milestone m2: a scene of shapes, lit by one point light, seen by a pinhole camera, saved as a JPEG file.

```mermaid
classDiagram
    class Camera {
        -Vector position
        -double screenWidth
        +rayThroughPixel(column, row, width, height) Ray
        +trace(Ray, Scene) Colour
        +render(Scene, Image)
    }
    class Scene {
        -Light light
        -vector~unique_ptr~Shape~~ shapes
        +add(unique_ptr~Shape~)
        +nearestHit(Ray) optional~Hit~
        +light() Light
    }
    class Shape {
        <<interface>>
        +hit(Ray) optional~Hit~
    }
    class Sphere {
        -Vector center
        -double radius
    }
    class Plane {
        -Vector point
        -Vector normal
    }
    class Triangle {
        -Vector a
        -Vector b
        -Vector c
        -Plane plane
    }
    class Material {
        <<interface>>
        +shade(Hit, Light) Colour
    }
    class FlatShader {
        -Colour colour
    }
    class LambertShader {
        -Colour colour
    }
    class Hit {
        <<struct>>
        +double t
        +Vector point
        +Vector normal
        +Material* material
    }
    class Light {
        -Vector position
        -Colour colour
    }
    class Image {
        +setPixel(x, y, Colour)
        +pixel(x, y) Colour
    }
    class ImageSaver {
        <<interface>>
        +save(Image, path)
    }

    Camera ..> Scene : renders
    Camera ..> Image : fills
    Scene *-- "0..*" Shape : owns
    Scene *-- "1" Light
    Shape <|-- Sphere
    Shape <|-- Plane
    Shape <|-- Triangle
    Triangle *-- "1" Plane : lies in
    Shape --> "1" Material : has
    Material <|-- FlatShader
    Material <|-- LambertShader
    Shape ..> Hit : returns
    Hit --> Material
    ImageSaver <|-- PngSaver
    ImageSaver <|-- JpegSaver
    ImageSaver ..> Image : saves
```

## How a triangle is hit

A `Triangle` lies in a plane, so it holds a `Plane` and reuses it:

1. Its normal is the cross product of two edges, `(b - a) × (c - a)`. The plane goes through `a` with that normal.
2. The `Plane` finds where the ray reaches it, or returns no hit (parallel ray, plane behind the ray).
3. The triangle keeps that hit only if the point is on the inner side of all three edges. For each edge, the cross product of the edge with the vector to the point must point the same way as the normal.

The order of the corners sets the side the normal points to: seen from that side, `a`, `b`, `c` turn anticlockwise.

## How a pixel gets its colour

1. `Camera::rayThroughPixel` builds a `Ray` from the eye through the pixel.
2. `Scene::nearestHit` asks each `Shape` for its `Hit` and keeps the one with the smallest `t`.
3. The `Material` in that hit computes the colour with the `Light` (Lambert: `colour × light × max(0, N·L)`).
4. No hit: the pixel is black.

## Ownership

- The **scene owns its shapes** (`unique_ptr`): they are deleted with the scene.
- **Shapes do not own their materials** (`Material*`): materials must outlive the scene. See [ADR 9](adr/0009-a-shape-has-a-material.md).

## Decisions

- [1. Develop in a dev container](adr/0001-dev-container.md)
- [2. Build with CMake and run tests with CTest](adr/0002-cmake.md)
- [3. Use Catch2 for unit tests](adr/0003-catch2.md)
- [4. Short commands with a Makefile](adr/0004-makefile-shortcuts.md)
- [5. One folder per concept](adr/0005-folder-per-concept.md)
- [6. Coordinate convention](adr/0006-coordinates.md)
- [7. Colour is its own class, not a Vector](adr/0007-colour-class.md)
- [8. Save images as PNG with LodePNG](adr/0008-png-output.md)
- [9. A shape has a material](adr/0009-a-shape-has-a-material.md)
- [10. Save images as JPEG with stb_image_write](adr/0010-jpeg-output.md)

## Not yet in the model

Shadows, reflections, several lights, meshes made of many triangles.
