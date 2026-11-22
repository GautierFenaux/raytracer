# 1. Develop in a dev container

## Context

The project is built in C++ with CMake, a compiler and a few tools. Each developer (and the reviewer) has a different machine: Windows, macOS, Linux, with different compiler versions. "It works on my machine" is a real risk: a build can pass for one person and fail for another.

Alternatives:
- Each developer installs the tools by hand, following the README. Simple, but versions drift and setup takes time.
- A Docker image used from the command line only. Reproducible, but the editor does not see the compiler, so no completion or debugger.

## Decision

We develop inside a dev container, described in `.devcontainer/devcontainer.json`:

- image `mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04` (compiler, CMake, Git);
- VS Code extensions for C++ and CMake;
- the project is configured and built when the container is created.

## Status

Accepted

## Consequences

- Everyone, including the reviewer, builds and tests with the same tools and versions.
- A new developer only needs Docker and VS Code to start.
- Downsides: Docker must be installed and running, the first start downloads a large image, and builds can be slower than on the host (especially on Windows with WSL).
