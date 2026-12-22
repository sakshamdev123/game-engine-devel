# ADR-013: Strict separation of host tools and target artifacts

**Status:** Proposed — Phase 0.1 revision  
**Date:** 2026-12-21

## Decision

Host tools (asset/shader compilers, project generator, packager and code generators) are built and run for the host. Target libraries/applications use separate CMake toolchain build trees. Host-generated assets declare target profile and tool revision. A cross-compiled target executable must never be used as a host build tool.

## Consequences

CMake presets and CI jobs explicitly state host and target triples. Dependency manifests classify each dependency as host tool, target runtime, test-only or toolchain component. The superbuild can orchestrate native host tools before target builds.
