# 6. Coordinate convention

## Context

The camera, the shapes and the image must agree on what "right", "up" and "forward" mean. Several conventions exist (y up or z up, left-handed or right-handed), and images store pixels from the top left, while maths usually puts y upwards. A mix-up gives a mirrored or upside-down image without any error.

Alternatives:
- z up (common in CAD and some 3D tools).
- Right-handed with z towards the viewer (OpenGL): the camera would look towards negative z.

## Decision

- World: **x to the right, y up, z forward** (away from the viewer, into the scene).
- Camera: the eye is at `(0, 0, -1)` and looks towards positive z. The screen is the plane `z = 0`, centred on the z axis, `screenWidth` units wide.
- Image: pixel `(0, 0)` is at the **top left**. Columns go right, rows go down. `Camera::rayThroughPixel` flips the row so that a higher row on screen has a higher y in the world.
- Each ray goes through the centre of its pixel (`column + 0.5`, `row + 0.5`).

## Status

Proposed

## Consequences

- Scenes are easy to describe: "the ball is 9 in front of us", "the floor is 5 below".
- The image is the right way up, matching how PNG files store pixels.
- The tests of `rayThroughPixel` fix this convention, so a change would make them fail.
- Downsides: the convention is left-handed, the opposite of OpenGL, so formulas copied from OpenGL resources may need a sign change. Moving the eye does not move the screen yet: a free camera will need another decision.
