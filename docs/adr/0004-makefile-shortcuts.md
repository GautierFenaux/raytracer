# 4. Short commands with a Makefile

## Context

The CMake commands are long and easy to get wrong: `cmake -S . -B build`, `cmake --build build`, then `cd build && ctest --output-on-failure`. Developers and the reviewer need the same few commands to build, run and test.

Alternatives:
- Document the CMake commands in the README only: nothing to maintain, but long to type and easy to forget a step.
- A shell script (`build.sh`): works, but one script per action, and not standard on Windows.
- CMake presets: modern, but still longer commands and less known.

## Decision

A small top-level `Makefile` wraps the CMake commands. It does not replace CMake, it only calls it:

- `make build`: configure and build;
- `make run`: build, then render `image.png`;
- `make test`: build, then run all the tests;
- `make clean`: delete the `build/` folder.

## Status

Proposed

## Consequences

- Everyone uses the same four commands, and the reviewer runs `make test` and `make run` without reading anything else.
- `make run` and `make test` always rebuild first, so we never test an old binary.
- Downsides: two build files to keep consistent (`Makefile` and `CMakeLists.txt`), and `make` must be installed (it is in the dev container).
