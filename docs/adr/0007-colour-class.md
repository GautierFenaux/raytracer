# 7. Colour is its own class, not a Vector

## Context

A colour has three numbers (red, green, blue), like a `Vector` (x, y, z). Reusing `Vector` for colours would save code. But the operations are not the same: colours are multiplied component by component (a red surface under white light), while a dot product or a length means nothing for a colour.

Alternatives:
- Use `Vector` for colours: less code, but `colour.dot(normal)` would compile, and `x()` for red is confusing.
- A shared base class or template for "three numbers": removes duplication, but adds abstraction for very little code.

## Decision

`Colour` is its own class in `src/colour/`, with `r()`, `g()`, `b()` and only the operations colours need:

- multiply by a number (brightness);
- multiply by another colour, component by component (light colour × surface colour).

## Status

Proposed

## Consequences

- The compiler rejects mixing a position and a colour by mistake.
- Code reads in the words of the domain: `material colour × light colour × intensity`.
- Each class can change on its own: clamping or gamma for colours will not touch `Vector`.
- Downsides: some duplication with `Vector` (three doubles, a multiply), and each new colour operation is written separately.
